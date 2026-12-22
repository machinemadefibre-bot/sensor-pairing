# Windows 制码工具

按托盘模板和设备清单（TXT 或自定义 TSV）离线生成定位码、设备码和整盘贴纸。PDF 按实际大小打印，核对 50 mm 标尺。摆盘 PNG 供 Android 相册识别和人工核对。

`WinUI/App.xaml.cs` 按参数分流。无参数打开 `WinUI/MainWindow.xaml.cs`，带参数执行 `src/cli.c` 的 `marks`、`device` 或 `plate`。两者共用 LabelCore.dll，由 `src/job.c` 处理清单，内嵌 WASM 执行 `src/encoder.c` 的编码逻辑。

改盘面时对照 `../交付/托盘/layout.json` 核查 `src/draw.c`、`src/job.h` 的 260 × 340 mm 尺寸。改编码器后重编 WASM。

在本目录用 PowerShell 7 构建。依赖 Windows x64、.NET 10 SDK、Windows SDK 26100、MSYS2 UCRT64（GCC、ar、windres、静态 zlib）和 Zig 0.13.0。

```powershell
./build.ps1 -Zig zig
$bin = './build/制码工具.exe'
$list = '../交付/制码工具/样张/12B.txt'
& $bin plate 12B+GW $list build/stickers.pdf | Out-Null
& $bin plate 12B+GW $list build/tray.png | Out-Null
```

构建后运行 `./verification/check.ps1` 检查覆盖率、CBMC 模型和样张回读。运行时用 `-Samples` 指向完整样张目录，目录中需包含 `12B.txt`、`12B.png` 以及定位码和设备码的 PDF、PNG 文件。
