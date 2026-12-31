using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using Microsoft.UI.Windowing;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Media;
using Microsoft.Windows.Storage.Pickers;
using Windows.ApplicationModel.DataTransfer;
using Windows.Graphics;

namespace SensorLabels;

public sealed partial class MainWindow : Window
{
    private readonly DispatcherTimer edits = new() { Interval = TimeSpan.FromMilliseconds(220) };
    private sealed class Plan(string points, int selected, params (string Name, int Pattern)[] choices)
    {
        internal string Points { get; } = points;
        internal int Selected { get; set; } = selected;
        internal (string Name, int Pattern)[] Choices { get; } = choices;
    }

    private readonly Plan[] plans =
    [
        new("双面盘", 0, ("正面 · 16 槽", 9), ("背面 · 24 槽", 10)),
        new("3 点", 0, ("电缆头", 0), ("母排", 1)),
        new("6 点", 0, ("上触头、下触头", 2)),
        new("9 点", 0, ("上触头、下触头、电缆头", 3)),
        new("12 点", 1, ("12A · 动静触头", 4), ("12B · 触头、电缆头、母排", 5)),
        new("15 点", 0, ("第一盘 · 12B", 5), ("第二盘 · 电缆头 Ⅱ", 6)),
        new("18 点", 0, ("第一盘 · 12B", 5), ("第二盘 · 电缆头 Ⅱ、Ⅲ", 7)),
        new("自定义", 0, ("自定义", 8))
    ];
    private Plan SelectedPlan => plans[PointCounts.SelectedIndex];
    private int Pattern => SelectedPlan.Choices[SelectedPlan.Selected].Pattern;
    private bool Dual => Pattern is 9 or 10;
    private bool IncludeGateway => !Dual && Gateway.IsChecked == true && Core.label_get_slotCount_elem(Pattern) > 0;
    private int page;
    private string plateTrayModel = "", platePayload = "";
    private Mode previousMode = Mode.Plate;
    private Mode CurrentMode => (Mode)Modes.Items.IndexOf(Modes.SelectedItem);
    private FrameworkElement InputPanel => IsCustom ? CustomEditor : Editor;
    private TextBox Editor => CurrentMode == Mode.Plate ? TrayIds : DeviceIds;

    public MainWindow()
    {
        InitializeComponent();
        Title = Caption.Title;
        ExtendsContentIntoTitleBar = true;
        SetTitleBar(Caption);
        AppWindow.TitleBar.PreferredHeightOption = TitleBarHeightOption.Tall;
        SizeWindow();
        Closed += (_, _) => { edits.Stop(); Core.label_deinitialize_session(); };
        Environment.ExitCode = Core.label_initialize_session();
        if (Environment.ExitCode != 0)
        {
            Tools.Visibility = Visibility.Collapsed;
            Modes.IsEnabled = false;
            Message.Text = "制码引擎无法启动";
            return;
        }

        InitializeCustomRows();
        SaveList.Click += async (_, _) => await SaveCustomList();
        PointCounts.ItemsSource = Array.ConvertAll(plans, plan => plan.Points);
        PointCounts.SelectedIndex = 0;
        Modes.SelectionChanged += (_, _) => SwitchMode();
        Views.SelectionChanged += (_, _) => Rebuild();
        PointCounts.SelectionChanged += (_, _) => SelectPoints();
        Gateway.Checked += (_, _) => ChangeTemplate();
        Gateway.Unchecked += (_, _) => ChangeTemplate();
        DeviceTypes.SelectionChanged += (_, _) => Rebuild();
        Quality.Toggled += (_, _) => Rebuild();
        TrayModel.TextChanging += (_, _) => Payload.Text = "";
        TrayModel.TextChanged += Edited;
        Payload.TextChanged += Edited;
        TrayIds.TextChanged += Edited;
        DeviceIds.TextChanged += Edited;
        edits.Tick += (_, _) => Rebuild();
        TrayIds.Loaded += AttachGutter;
        Open.Click += async (_, _) => await OpenFile();
        Clear.Click += (_, _) =>
        {
            InputPanel.Tag = null;
            if (CurrentMode == Mode.Plate) TrayModel.Text = Payload.Text = "";
            if (IsCustom) ResetCustom();
            else ReplaceText("");
        };
        Root.AddHandler(UIElement.DragEnterEvent, new DragEventHandler(DragOver), true);
        Root.AddHandler(UIElement.DragOverEvent, new DragEventHandler(DragOver), true);
        Root.AddHandler(UIElement.DragLeaveEvent, new DragEventHandler(DragLeave), true);
        Root.AddHandler(UIElement.DropEvent, new DragEventHandler(Drop), true);
        Activated += (_, args) =>
        {
            if (args.WindowActivationState == WindowActivationState.Deactivated)
                DropHint.Visibility = Visibility.Collapsed;
        };
        Previous.Click += (_, _) => TurnPage(-1);
        Next.Click += (_, _) => TurnPage(1);
        Pdf.Click += async (_, _) => await ExportFile(Format.PDF);
        Png.Click += async (_, _) => await ExportFile(Format.PNG);
        Svg.Click += async (_, _) => await ExportFile(Format.SVG);
        SelectPoints();
    }

    private void SelectPoints()
    {
        var plan = SelectedPlan;
        SwitchCustomState();
        Templates.SelectionChanged -= SelectConfiguration;
        Templates.ItemsSource = Array.ConvertAll(plan.Choices, choice => choice.Name);
        Templates.SelectedIndex = plan.Selected;
        Templates.IsEnabled = plan.Choices[0].Pattern != 8;
        Templates.SelectionChanged += SelectConfiguration;
        ChangeTemplate();
    }

    private void SelectConfiguration(object sender, SelectionChangedEventArgs args)
    {
        SelectedPlan.Selected = Templates.SelectedIndex;
        ChangeTemplate();
    }

    [DllImport("user32.dll")]
    private static extern uint GetDpiForWindow(nint hwnd);

    private void SizeWindow()
    {
        double scale = GetDpiForWindow(WinRT.Interop.WindowNative.GetWindowHandle(this)) / 96.0;
        var area = DisplayArea.GetFromWindowId(AppWindow.Id, DisplayAreaFallback.Nearest).WorkArea;
        int width = Math.Min(area.Width, (int)(scale * 980));
        int height = Math.Min(area.Height, (int)(scale * 760));
        AppWindow.MoveAndResize(new RectInt32(area.X + (area.Width - width) / 2,
            area.Y + (area.Height - height) / 2, width, height));
        var presenter = (OverlappedPresenter)AppWindow.Presenter;
        presenter.PreferredMinimumWidth = Math.Min(width, (int)(scale * 730));
        presenter.PreferredMinimumHeight = Math.Min(height, (int)(scale * 520));
    }

    private static Visibility Show(bool visible) => visible ? Visibility.Visible : Visibility.Collapsed;

    private void SwitchMode()
    {
        var mode = CurrentMode;
        page = 0;
        Views.Visibility = Show(mode == Mode.Plate);
        TemplateFields.Visibility = Show(mode != Mode.Device);
        Png.Content = mode == Mode.Plate ? "摆盘 PNG" : "PNG";
        DeviceTypes.Visibility = DeviceIds.Visibility = Show(mode == Mode.Device);
        Marks.Visibility = Show(mode == Mode.Marks);

        if (previousMode == Mode.Plate) (plateTrayModel, platePayload) = (TrayModel.Text, Payload.Text);
        TrayModel.Text = plateTrayModel;
        Payload.Text = platePayload;
        previousMode = mode;
        Inputs.Visibility = Show(mode != Mode.Marks);
        Svg.Visibility = Show(mode != Mode.Plate);
        ChangeTemplate();
    }

    private void ChangeTemplate()
    {
        CustomEditor.Visibility = SaveList.Visibility = Show(IsCustom);
        DeviceHeading.Visibility = Show(!IsCustom);
        TrayInput.Visibility = Show(CurrentMode == Mode.Plate && !IsCustom);
        CustomRows.Children[0].Visibility = Show(IncludeGateway);
        int count = Core.label_get_slotCount_elem(Pattern);
        Gateway.Visibility = Show(CurrentMode == Mode.Plate && !Dual && count > 0);
        TrayModelFields.Visibility = Show(CurrentMode != Mode.Device && !Dual);
        var slots = new List<string>();
        if (IncludeGateway) slots.Add("GW");
        for (int i = 0; i < Math.Abs(count); i++)
            slots.Add(Pattern == 10 ? $"F{i+1:00}" : Pattern == 9 ? $"{"ABCN"[i % 4]}{1+i/4}" : $"{(char)('A' + i % 3)}{1 + i / 3}");
        Slots.Text = string.Join('\n', slots);
        Rebuild();
    }

    private void AttachGutter(object sender, RoutedEventArgs args)
    {
        var template = (FrameworkElement)VisualTreeHelper.GetChild(TrayIds, 0);
        var viewport = (ScrollViewer)template.FindName("ContentElement");
        double top = TrayIds.Padding.Top + TrayIds.BorderThickness.Top;
        void Align()
        {
            Canvas.SetTop(Slots, top - viewport.VerticalOffset);
            Gutter.Clip = new RectangleGeometry { Rect = new Windows.Foundation.Rect(0, 0, Gutter.ActualWidth, Gutter.ActualHeight) };
        }
        Align();
        viewport.ViewChanged += (_, _) => Canvas.SetTop(Slots, top - viewport.VerticalOffset);
        Gutter.SizeChanged += (_, _) => Align();
        TrayIds.Loaded -= AttachGutter;
    }

    private void Edited(object sender, TextChangedEventArgs args)
    {
        edits.Stop();
        edits.Start();
    }

    private void Rebuild()
    {
        edits.Stop();
        string input = CurrentMode == Mode.Marks ? "" : IsCustom ? CustomText() : Editor.Text;
        string trayModel = CurrentMode == Mode.Device || Dual ? "" : TrayModel.Text.Trim();
        if (CurrentMode == Mode.Marks)
        {
            Core.label_get_symbolWidth_mm(trayModel.Length > 0 ? 2 : 1, out _, out int cut);
            MarkSize.Text = $"{cut} × {cut} mm";
        }
        var error = Core.Build(CurrentMode, CurrentMode == Mode.Device ? 0 : Pattern, DeviceTypes.SelectedIndex,
            IncludeGateway, Quality.IsOn, input, trayModel, CurrentMode == Mode.Device || Dual ? "" : Payload.Text,
            CurrentMode != Mode.Marks && InputPanel.Tag is true);
        page = Math.Max(0, Math.Min(page, Core.label_get_pageCount_page() - 1));
        Render(error);
    }

    private void TurnPage(int delta)
    {
        if (edits.IsEnabled) Rebuild();
        int next = page + delta;
        if (next < 0 || next >= Core.label_get_pageCount_page()) return;
        page = next;
        Render(null);
    }

    private void Render(string? error)
    {
        bool sheet = CurrentMode == Mode.Plate && Views.SelectedItem == Views.Items[0];
        bool hasStickers = Core.label_get_stickerCount_elem() > 0;
        bool empty = error == null && sheet && !hasStickers;
        Preview.Source = error == null && !empty ? Core.Preview(page, sheet) : null;
        bool valid = Preview.Source != null || empty;
        Message.Text = valid ? "" : error ?? "预览失败";
        Png.IsEnabled = valid;
        Pdf.IsEnabled = Svg.IsEnabled = valid && hasStickers;
        int pages = Core.label_get_pageCount_page();
        Pager.Visibility = Show(valid && pages > 1);
        Previous.IsEnabled = page > 0;
        Next.IsEnabled = page + 1 < pages;
        PageNumber.Text = $"{page + 1} / {pages}";
    }

    private void ReplaceText(string text)
    {
        Editor.Text = text;
        Rebuild();
        Editor.Focus(FocusState.Programmatic);
    }

    private async Task OpenFile()
    {
        var picker = new FileOpenPicker(AppWindow.Id) { FileTypeFilter = { ".txt", ".tsv", "*" } };
        var file = await picker.PickSingleFileAsync();
        if (file != null) await Import(file.Path);
    }

    private async Task Import(string path)
    {
        var text = Core.Read(path);
        if (text == null)
        {
            await Warning("无法打开 UTF-8 文本");
            return;
        }
        await ImportManifest(text, path);
    }

    private async Task ImportManifest(string text, string? path = null)
    {
        if (string.IsNullOrWhiteSpace(text))
        {
            await Warning("清单为空");
            return;
        }
        var header = text.Split(new[] { '\r', '\n' }, 2)[0];
        bool saved = header is CustomHeader or StickerHeader;
        bool isTabular = !saved && path?.EndsWith(".tsv", StringComparison.OrdinalIgnoreCase) == true;
        var mode = saved ? Mode.Plate : CurrentMode == Mode.Marks ? Mode.Device : CurrentMode;
        int pattern = saved ? 8 : mode == Mode.Device ? 0 : Pattern;
        string model = path == null ? TrayModel.Text.Trim()
            : mode == Mode.Plate && pattern is not (9 or 10) ? Core.ModelFor(path) : "";
        string payload = path == null ? Payload.Text : "";
        bool gateway = saved ? text.ReplaceLineEndings("\n").StartsWith(header + "\nGW\t", StringComparison.Ordinal)
            : IsCustom ? IncludeGateway : mode == Mode.Plate && !Dual && text.StartsWith("YT|GW|", StringComparison.Ordinal);

        if (IsCustom && !saved)
        {
            var ids = text.ReplaceLineEndings("\n").TrimEnd('\n').Split('\n');
            int start = gateway ? 0 : 1;
            if (ids.Length > rows.Count - start)
            {
                await Warning("请核对槽位顺序和清单列数");
                return;
            }
            text = CustomText(ids, isTabular);
        }

        // The native builder replaces its current job even on failure.
        var error = Core.Build(mode, pattern, DeviceTypes.SelectedIndex, gateway, Quality.IsOn, text, model, payload, isTabular);
        if (error != null || (mode == Mode.Plate && pattern == 8 && !LoadCustom(text)))
        {
            Rebuild();
            await Warning(error ?? "请核对槽位顺序和清单列数");
            return;
        }
        if (CurrentMode == Mode.Marks) Modes.SelectedItem = Modes.Items[(int)Mode.Device];
        InputPanel.Tag = isTabular;
        if (CurrentMode == Mode.Plate && path != null)
        {
            Payload.Text = "";
            TrayModel.Text = model;
            if (!IsCustom && !Dual) Gateway.IsChecked = gateway;
        }
        if (IsCustom) Rebuild();
        else ReplaceText(text);
    }

    private void DragOver(object sender, DragEventArgs args)
    {
        if (!args.DataView.Contains(StandardDataFormats.StorageItems)) return;
        args.Handled = true;
        args.AcceptedOperation = DataPackageOperation.Copy;
        var point = args.GetPosition(Tools);
        DropHint.Visibility = Show(point.X >= 0 && point.X < Tools.ActualWidth &&
                                   point.Y >= 0 && point.Y < Tools.ActualHeight);
    }

    private void DragLeave(object sender, DragEventArgs args) => DropHint.Visibility = Visibility.Collapsed;

    private async void Drop(object sender, DragEventArgs args)
    {
        DropHint.Visibility = Visibility.Collapsed;
        if (!args.DataView.Contains(StandardDataFormats.StorageItems)) return;
        args.Handled = true;
        args.AcceptedOperation = DataPackageOperation.Copy;
        var deferral = args.GetDeferral();
        string? path = null;
        int count = 0;
        try
        {
            var files = await args.DataView.GetStorageItemsAsync();
            count = files.Count;
            foreach (var item in files)
            {
                if (item is Windows.Storage.StorageFile file && !string.IsNullOrEmpty(file.Path))
                {
                    path = file.Path;
                    break;
                }
            }
        }
        catch (Exception)
        {
            // The drag source can disappear or revoke access before the transfer finishes.
            args.AcceptedOperation = DataPackageOperation.None;
        }
        finally
        {
            deferral.Complete();
        }
        if (path == null)
        {
            await Warning("无法打开 UTF-8 文本");
            return;
        }
        if (count > 1)
        {
            var choice = new ContentDialog
            {
                XamlRoot = Root.XamlRoot,
                Content = $"已选 {count} 项，导入「{System.IO.Path.GetFileName(path)}」？",
                PrimaryButtonText = "导入",
                CloseButtonText = "取消"
            };
            if (await choice.ShowAsync() != ContentDialogResult.Primary) return;
        }
        await Import(path);
    }

    private async Task ExportFile(Format format)
    {
        if (edits.IsEnabled) Rebuild();
        if (format == Format.PDF ? !Pdf.IsEnabled : !Png.IsEnabled) return;
        if (format != Format.SVG)
        {
            await Save(format, page);
            return;
        }
        int size = Core.label_get_pageCapacity_elem();
        int first = page * size;
        int count = Math.Min(size, Core.label_get_codeCount_elem() - first);
        if (count == 1)
        {
            await Save(format, first);
            return;
        }
        var choices = new MenuFlyout();
        for (int i = 0; i < count; i++)
        {
            int index = first + i;
            var item = new MenuFlyoutItem { Text = Core.Text(index) };
            item.Click += async (_, _) => await Save(format, index);
            choices.Items.Add(item);
        }
        choices.ShowAt(Svg);
    }

    private async Task Save(Format format, int index)
    {
        string extension = "." + format.ToString().ToLowerInvariant();
        var picker = new FileSavePicker(AppWindow.Id)
        {
            SuggestedFileName = format == Format.PDF ? $"{Modes.SelectedItem.Text}-贴纸" :
                CurrentMode == Mode.Plate ? "摆盘预览" : $"{Modes.SelectedItem.Text}-{index + 1}",
            FileTypeChoices = { { format.ToString(), new List<string> { extension } } },
            DefaultFileExtension = extension
        };
        var file = await picker.PickSaveFileAsync();
        if (file == null) return;
        int result = Core.label_write_image(file.Path, format, index);
        if (result != 1) await Warning(result < 0 ? "请核对文件后缀" : "未能写入文件");
    }

    private async Task Warning(string message)
    {
        var dialog = new ContentDialog { XamlRoot = Root.XamlRoot, Content = message, CloseButtonText = "确定" };
        await dialog.ShowAsync();
    }
}
