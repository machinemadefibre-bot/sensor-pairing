# Windows 制码工具

双面托盘 · 按收发器分组

一次只装一面。提手朝下，先核对当前面四角，再按槽位摆放。完成这一面后先取下所有传感器，再左右翻面。收发器放在盘外。正面和背面分别拍摄，正面放螺帽、垫片、L型垫片、卡扣、套环或绝缘塞，背面只放竖置的柔性标签。

配对点表示例.xlsx 对应「双面托盘」目录内的两组独立样例。安卓端导入点表后，选示例项目、一号配电室和相应收发器。1201 选 1201-FRONT16.png，核对 01、02 两柜共 8 点。1202 选 1202-BACK24.png，核对 03、04 两柜共 7 点。槽位核对.csv 只供核对。样例编号不用于正式出货。

电脑端选「整盘 → 双面盘」，按当前面选择正面 16 槽或背面 24 槽，导入同名 TSV。每行一个槽，按行从左到右，从上到下。第一列是完整设备码，第二列是外形，第三列可填规格，用制表符分隔。空槽写一个减号。正面从 A1、B1、C1、N1 到 A4、B4、C4、N4，正面 N 列也用于环境温度。背面柔性标签不分相别，按柜号在柔性标签记录中首次出现的顺序分组，同柜按点表行序排列，每盘按 F01 至 F24 的顺序装盘。设备原码和外形独立，卡扣贴纸为 10 mm，其他贴纸为 14 mm。Windows 按已经排好的槽位制码，点表由手机导入。

螺帽、垫片和 L型垫片的规格为 M8、M10、M12、M14、M16、M18、M20。旧清单中的「螺母」和「直垫片」仍可使用。卡扣、套环、绝缘塞和柔性标签的规格留空。外形和规格均不写入二维码。卡扣成品为 10 mm 方贴，其他为 14 mm 方贴。正面保留四角、相别和槽号。背面只保留四角和 F01 至 F24 槽号，柔性标签按柜号首次出现的顺序分组，同柜按点表行序摆放。

每面只贴对应的一组四角。正面依次使用 MFTL、MFTR、MFBR、MFBL，背面依次使用 MBTL、MBTR、MBBR、MBBL。顺序为左上、右上、右下、左下。双面角标固定为 QR Version 1、H 级纠错、21 × 21 格，每格约 0.857 mm。四角成品 26 mm，码区 18 mm，四边各留白 4 mm。两面的贴纸 PDF 分开打印，按实际大小 100% 输出。

~~~powershell
& '.\build\制码工具.exe' marks FRONT16 '.\正面角标.pdf' | Out-Null
& '.\build\制码工具.exe' marks BACK24 '.\背面角标.pdf' | Out-Null
& '.\build\制码工具.exe' plate FRONT16 '..\交付\项目制码数据\双面托盘\1201-FRONT16.tsv' '.\1201-FRONT16.pdf' | Out-Null
& '.\build\制码工具.exe' plate BACK24 '..\交付\项目制码数据\双面托盘\1202-BACK24.tsv' '.\1202-BACK24.pdf' | Out-Null

~~~

## 旧版单面托盘与构建


读取 UTF-8 设备清单或[自定义 TSV](../交付/制码工具/样张/分盘与自定义/CUSTOM.tsv)，按托盘模板生成打印贴纸和摆盘图。

整盘和设备码均可用无标题 TSV。第一列设备 ID 或码文，第二列外形，第三列可填规格。卡扣按 7 mm 码区、每侧 1.5 mm 留白、10 mm 成品制码。螺帽、垫片、L型垫片、套环、绝缘塞和柔性标签按 10 mm 码区、每侧 2 mm 留白、14 mm 成品制码。单列纯码默认 14 mm。外形不改变业务型号和二维码原文。采集器单独打印，不占 12 个槽位。

按柜型共用托盘。marks --model KYN28 为该柜型打印一次托盘配件。plate --model KYN28 按每柜清单导出设备贴纸 PDF，摆盘 PNG 保留四角。角码格式为 V3:TL:5:KYN28，数字为柜型 UTF-8 字节数，其后可追加同柜型共用的扩展数据。窗口按项目索引的整盘输入列查找柜型，也可手填。

- [App.xaml.cs](WinUI/App.xaml.cs) 无参数时启动 [MainWindow](WinUI/MainWindow.xaml.cs)，有参数时调用 [cli.c](src/cli.c) 的 `marks`、`device`、`plate` 或 `print`。
- 界面和命令行共用 `LabelCore.dll`。[job.c](src/job.c) 解析清单，[draw.c](src/draw.c) 排版，[factory.c](src/factory.c) 提交打印任务。盘面尺寸与[托盘布局](../交付/托盘/layout.json)对应。
- [native.ps1](native.ps1) 将 [encoder.c](src/encoder.c) 和 qrcodegen 编译为 `labels.wasm`，嵌入 DLL，由 WASM3 执行。自定义位置文字参与摆盘图绘制，二维码保留设备原文。

## 构建与制码

在 Windows x64 本目录使用 PowerShell 7、.NET 10 SDK、Windows SDK 26100、Zig 0.13.0 和 MSYS2 UCRT64。将 GCC、ar、windres 加入 PATH，安装静态 zlib。

```powershell
pwsh -File ./build.ps1 -Zig zig
$bin = './build/制码工具.exe'
$list = '../交付/项目制码数据/东厂区/AH01-贴纸.tsv'
& $bin marks --model KYN28 ./build/KYN28.pdf | Out-Null
& $bin plate --model KYN28 12B $list ./build/AH01.pdf | Out-Null
& $bin plate --model KYN28 12B $list ./build/AH01.png | Out-Null
```

`12B` 清单按 A1、B1、C1 至 A4、B4、C4 排列。参数和打印回执见[制码说明](../交付/制码工具/使用说明.txt)和[工厂接口](../交付/制码工具/工厂接口/工厂接口说明.txt)。

[verification/check.ps1](verification/check.ps1) 执行 GCC 覆盖率检查、CBMC 验证和图码回读。`-Samples` 指向包含 `12B.txt`、`12B-贴纸.tsv`、`12B.png` 及定位码和设备码 PDF、PNG 的样张目录。
