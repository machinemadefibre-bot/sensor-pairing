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
    [DllImport(Dll)] internal static extern int label_command();
    [DllImport(Dll)] internal static extern int label_start();
    [DllImport(Dll)] internal static extern void label_end();
    [DllImport(Dll)] internal static extern int label_slots(int pattern);
    [DllImport(Dll)] internal static extern int label_count();
    [DllImport(Dll)] internal static extern int label_dimensions(int anchor, out int margin, out int cut);
    [DllImport(Dll)] internal static extern int label_sticker_count();
    [DllImport(Dll)] internal static extern int label_pages();
    [DllImport(Dll)] internal static extern int label_page_size();
    [DllImport(Dll)] private static extern nint label_text(int index);
    [DllImport(Dll)] private static extern nint label_build_payload(Mode mode, int pattern, int type, int gw, int quality, byte[] data, [MarshalAs(UnmanagedType.LPUTF8Str)] string cabinet, [MarshalAs(UnmanagedType.LPUTF8Str)] string payload);
    [DllImport(Dll)] private static extern nint label_preview(int page, out int width, out int height);
    [DllImport(Dll)] private static extern nint label_stickers(int page, out int width, out int height);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    internal static extern int label_save(string path, Format format, int index);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    private static extern nint label_read(string path);
    [DllImport(Dll, CharSet=CharSet.Unicode, ExactSpelling=true)]
    internal static extern int label_save_list(string path, [MarshalAs(UnmanagedType.LPUTF8Str)] string utf8);
    [DllImport(Dll)] private static extern void label_free(nint text);

    internal static string? Read(string path)
    {
        nint data = label_read(path);
        if (data == 0) return null;
        string text = Marshal.PtrToStringUTF8(data)!;
        label_free(data);
        return text.TrimStart('\uFEFF');
    }

    internal static string Text(int index) => Marshal.PtrToStringUTF8(label_text(index))!;

    internal static string? Build(Mode mode, int pattern, int type, bool gateway, bool quality, string input, string cabinet, string payload)
    {
        byte[] data = Encoding.UTF8.GetBytes(input.ReplaceLineEndings("\n") + '\0');
        return Marshal.PtrToStringUni(label_build_payload(mode, pattern, type, gateway ? 1 : 0, quality ? 1 : 0, data, cabinet, payload));
    }

    internal static unsafe WriteableBitmap? Preview(int page, bool stickers)
    {
        nint data = stickers ? label_stickers(page, out int width, out int height) :
            label_preview(page, out width, out height);
        if (data == 0) return null;
        var bitmap = new WriteableBitmap(width, height);
        using var target = bitmap.PixelBuffer.AsStream();
        target.Write(new ReadOnlySpan<byte>((void*)data, checked(width * height * 4)));
        return bitmap;
    }
}
