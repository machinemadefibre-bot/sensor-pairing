using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using Microsoft.Windows.Storage.Pickers;
using Windows.ApplicationModel.DataTransfer;

namespace SensorLabels;

public sealed partial class MainWindow
{
    private const string CustomHeader = "槽位\t设备ID\t安装位置";
    private sealed record SlotRow(string Name, TextBox Id, TextBox? Location);
    private readonly List<SlotRow> rows = [];
    private bool IsCustom => CurrentMode == Mode.Plate && Pattern == 8;
    private bool customActive;
    private (string TrayModel, string Payload, bool? Gateway)? inactiveTray;

    private void SwitchCustomState()
    {
        if (customActive == IsCustom) return;
        customActive = IsCustom;
        var current = (TrayModel.Text, Payload.Text, Gateway.IsChecked);
        if (inactiveTray is { } saved)
        {
            TrayModel.Text = saved.TrayModel;
            Payload.Text = saved.Payload;
            Gateway.IsChecked = saved.Gateway;
        }
        inactiveTray = current;
    }

    private void InitializeCustomRows()
    {
        for (int i = 0; i <= Core.label_slots(8); i++)
        {
            string slot = i == 0 ? "GW" : $"{(char)('A' + (i - 1) % 3)}{1 + (i - 1) / 3}";
            var grid = new Grid { Name = "Row" + slot, ColumnSpacing = 5 };
            grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(30) });
            grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(3, GridUnitType.Star) });
            grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(2, GridUnitType.Star) });
            grid.Children.Add(new TextBlock { Text = slot, VerticalAlignment = VerticalAlignment.Center });
            TextBox Cell(int index, int column)
            {
                var field = new TextBox
                {
                    Name = (column == 1 ? "Id" : "Location") + slot,
                    AcceptsReturn = false, FontSize = 14, MinHeight = 30, MinWidth = 0,
                    Padding = new Thickness(5, 3, 5, 3), VerticalContentAlignment = VerticalAlignment.Center
                };
                AutomationProperties.SetName(field, slot + (column == 1 ? " 设备 ID" : " 安装位置"));
                ScrollViewer.SetHorizontalScrollBarVisibility(field, ScrollBarVisibility.Hidden);
                ScrollViewer.SetVerticalScrollBarVisibility(field, ScrollBarVisibility.Hidden);
                Grid.SetColumn(field, column);
                if (index == 0) Grid.SetColumnSpan(field, 2);
                field.TextChanged += Edited;
                field.Paste += async (_, args) =>
                {
                    args.Handled = true;
                    var data = Clipboard.GetContent();
                    if (data.Contains(StandardDataFormats.Text))
                        await PasteCells(await data.GetTextAsync(), field, index, column);
                };
                grid.Children.Add(field);
                return field;
            }
            rows.Add(new SlotRow(slot, Cell(i, 1), i == 0 ? null : Cell(i, 2)));
            CustomRows.Children.Add(grid);
        }
    }

    private static string EncodeCell(string value) => value.Replace("%", "%25").Replace("\t", "%09");
    private static string DecodeCell(string value) => value.Replace("%09", "\t").Replace("%25", "%");
    private string CustomText()
    {
        var lines = new List<string> { CustomHeader };
        foreach (var row in rows)
            lines.Add(row.Location == null && !IncludeGateway ? "-\t\t" :
                $"{row.Name}\t{EncodeCell(row.Id.Text)}\t{EncodeCell(row.Location?.Text ?? "")}");
        return string.Join("\r\n", lines);
    }

    private void ResetCustom()
    {
        foreach (var row in rows)
        {
            row.Id.Text = "";
            if (row.Location != null) row.Location.Text = "";
        }
        Rebuild();
    }

    private bool LoadCustom(string text, bool saved)
    {
        var lines = text.ReplaceLineEndings("\n").TrimEnd('\n').Split('\n');
        int start = IncludeGateway ? 0 : 1;
        if (saved)
        {
            var cells = lines.Skip(1).Select(line => line.Split('\t')).ToArray();
            if (cells.Length != rows.Count || cells.Any(cell => cell.Length != 3)) return false;
            bool gateway = cells[0][0] == "GW";
            if (cells[0][2] != "" || (!gateway && lines[1] != "-\t\t")) return false;
            for (int i = 1; i < rows.Count; i++)
                if (cells[i][0] != rows[i].Name) return false;
            Modes.SelectedItem = Modes.Items[(int)Mode.Plate];
            PointCounts.SelectedIndex = Array.FindIndex(plans, plan => plan.Choices[0].Pattern == 8);
            Gateway.IsChecked = gateway;
            for (int i = 0; i < rows.Count; i++)
            {
                rows[i].Id.Text = DecodeCell(cells[i][1]);
                if (i > 0) rows[i].Location!.Text = DecodeCell(cells[i][2]);
            }
        }
        else
        {
            if (lines.Length > rows.Count - start) return false;
            ResetCustom();
            for (int i = 0; i < lines.Length; i++) rows[start+i].Id.Text = lines[i];
        }
        return true;
    }

    private async Task PasteCells(string text, TextBox field, int start, int column)
    {
        string value = text.ReplaceLineEndings("\n");
        if (!value.Contains('\n') && !value.Contains('\t'))
        {
            field.SelectedText = value;
            return;
        }
        if (value.StartsWith(CustomHeader + "\n", StringComparison.Ordinal))
        {
            if (!LoadCustom(value, true)) await Warning("请核对槽位顺序和清单列数");
            return;
        }
        var lines = value.TrimEnd('\n').Split('\n').Select(line => line.Split('\t')).ToArray();
        if (start + lines.Length > rows.Count || lines.Any(cells => cells.Length > 3 - column) ||
            (start == 0 && lines[0].Length > 1 && lines[0][1] != ""))
        {
            await Warning("粘贴内容超出可用槽位或列数");
            return;
        }
        foreach (var cells in lines)
        {
            var row = rows[start++];
            if (column == 1) row.Id.Text = cells[0];
            if ((column == 2 || cells.Length == 2) && row.Location != null)
                row.Location.Text = cells[^1];
        }
    }

    private async Task SaveCustomList()
    {
        var picker = new FileSavePicker(AppWindow.Id)
        {
            SuggestedFileName = "自定义清单", DefaultFileExtension = ".tsv",
            FileTypeChoices = { { "TSV", new List<string> { ".tsv" } } }
        };
        var file = await picker.PickSaveFileAsync();
        if (file == null) return;
        if (!file.Path.EndsWith(".tsv", StringComparison.OrdinalIgnoreCase))
            await Warning("请使用 .tsv 文件名");
        else if (Core.label_save_list(file.Path, CustomText()) != 1)
            await Warning("未能保存清单");
    }
}

