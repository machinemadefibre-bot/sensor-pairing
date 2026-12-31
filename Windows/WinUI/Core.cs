using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.WindowsRuntime;
using System.Text;
using Microsoft.UI.Xaml.Media.Imaging;

namespace SensorLabels;

internal enum Mode { Plate, Device, Marks }
internal enum Format { PDF, PNG, SVG }

internal static class Core
{
    private const string Dll = "LabelCore.dll";
    [DllImport(Dll)] internal static extern int label_process_command();
    [DllImport(Dll)] internal static extern int label_initialize_session();
    [DllImport(Dll)] internal static extern void label_deinitialize_session();
    [DllImport(Dll)] internal static extern int label_get_slotCount_elem(int pattern);
    [DllImport(Dll)] internal static extern int label_get_codeCount_elem();
    [DllImport(Dll)] internal static extern int label_get_symbolWidth_mm(int anchor, out int margin, out int cut);
    [DllImport(Dll)] internal static extern int label_get_stickerCount_elem();
    [DllImport(Dll)] internal static extern int label_get_pageCount_page();
    [DllImport(Dll)] internal static extern int label_get_pageCapacity_elem();
    [DllImport(Dll)] private static extern nint label_get_codeText_bor_byte(int index);
    [DllImport(Dll)] private static extern nint label_create_payloadJob_bor_elem(Mode mode, int pattern, int type, int gw, int quality, byte[] data, [MarshalAs(UnmanagedType.LPUTF8Str)] string trayModel, [MarshalAs(UnmanagedType.LPUTF8Str)] string payload, int isTabular);
    [DllImport(Dll)] private static extern nint label_get_preview_bor_byte(int page, out int width, out int height);
    [DllImport(Dll)] private static extern nint label_get_stickerPreview_bor_byte(int page, out int width, out int height);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    internal static extern int label_write_image(string path, Format format, int index);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    private static extern nint label_read_manifest_give_byte(string path);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    internal static extern int label_write_manifest(string path, [MarshalAs(UnmanagedType.LPUTF8Str)] string utf8);
    [DllImport(Dll)] private static extern void label_free_text(nint text);

    internal static string? Read(string path)
    {
        nint data = label_read_manifest_give_byte(path);
        if (data == 0) return null;
        string text = Marshal.PtrToStringUTF8(data)!;
        label_free_text(data);
        return text.TrimStart('\uFEFF');
    }

    internal static string ModelFor(string path)
    {
        var root = Path.GetDirectoryName(Path.GetDirectoryName(path));
        if (string.IsNullOrEmpty(root)) return "";
        var index = Read(Path.Join(root, "项目索引.csv"));
        if (index == null) return "";
        var input = Path.GetRelativePath(root, path).Replace('\\', '/');
        using var csv = new Microsoft.VisualBasic.FileIO.TextFieldParser(new StringReader(index));
        csv.SetDelimiters(",");
        try
        {
            var headers = csv.ReadFields();
            if (headers == null) return "";
            int file = Array.IndexOf(headers, "整盘输入"), print = Array.IndexOf(headers, "制码输入"), model = Array.IndexOf(headers, "柜型");
            if (file < 0 || model < 0) return "";
            string? value = null;
            while (csv.ReadFields() is { } row)
            {
                if (row.Length <= Math.Max(file, model) ||
                    !(print >= 0 && print < row.Length && row[print].Replace('\\', '/').Equals(input, StringComparison.OrdinalIgnoreCase)) &&
                    !row[file].Replace('\\', '/').Equals(input, StringComparison.OrdinalIgnoreCase)) continue;
                if (value != null && value != row[model]) return "";
                value = row[model];
            }
            return value ?? "";
        }
        catch (Microsoft.VisualBasic.FileIO.MalformedLineException) { return ""; }
    }

    internal static string Text(int index) => Marshal.PtrToStringUTF8(label_get_codeText_bor_byte(index))!;

    internal static string? Build(Mode mode, int pattern, int type, bool gateway, bool quality, string input, string trayModel, string payload, bool isTabular)
    {
        if (input.Contains('\0')) return "请核对清单内容";
        byte[] data = Encoding.UTF8.GetBytes(input.ReplaceLineEndings("\n") + '\0');
        return Marshal.PtrToStringUni(label_create_payloadJob_bor_elem(mode, pattern, type, gateway ? 1 : 0, quality ? 1 : 0, data, trayModel, payload, isTabular ? 1 : 0));
    }

    internal static unsafe WriteableBitmap? Preview(int page, bool stickers)
    {
        nint data = stickers ? label_get_stickerPreview_bor_byte(page, out int width, out int height) :
            label_get_preview_bor_byte(page, out width, out height);
        if (data == 0) return null;
        var bitmap = new WriteableBitmap(width, height);
        using var target = bitmap.PixelBuffer.AsStream();
        target.Write(new ReadOnlySpan<byte>((void*)data, checked(width * height * 4)));
        return bitmap;
    }
}
