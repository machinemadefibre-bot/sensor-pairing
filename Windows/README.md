# 传感器配对制码

Windows x64 离线工具。双击「制码工具.exe」打开 WinUI 3 窗口，浅色和深色跟随系统。带参数运行时直接调用原有 C 命令行入口。定位码、设备码和整盘均由 LabelCore.dll 内嵌的 WebAssembly 编码。C 核心用 GDI 排版，PDF 以向量矩形写入黑色码块，SVG 使用毫米尺寸，PNG 含像素密度。

## 构建

使用 Windows x64、PowerShell 7、.NET 10 SDK、Windows SDK 26100、MSYS2 UCRT64 的 GCC、ar、windres 及静态 zlib。项目依赖 Microsoft.WindowsAppSDK 1.8.260317003。重编 WASM 另需 Zig 0.13.0，若自行缓存至 module/labels.wasm 也可以直接嵌入。

```powershell
./build.ps1 -Zig zig
./build.ps1 -UseBuiltModule
```

以上命令分别重编完整工具、复用已有 WASM。已缓存所需 NuGet 包时可追加 -Offline。发布文件是 build/制码工具.exe，包含 .NET、Windows App SDK 和 C 制码核心。首次启动会自动将运行库解压到本机临时目录。WinUI 的通用资源索引名为 resources.pri，文件改名后仍能加载 XAML。原生核心在 src 下，图形界面在 WinUI 下，验证代码独立放在 verification 下。

## WinUI 窗口和模板

在「整盘」页先选点数，再选右侧配置。初始值为 12 点、12B、勾选采集器、基础纠错。可以直接导入 [AH01 清单](../交付/项目制码数据/东厂区/AH01.txt) 核对首行 GW 与余下 12 个测点。示例文件用于试用。

| 点数 | 可选配置 | 对应命令行模板 |
|---|---|---|
| 3 点 | 电缆头、母排 | `3`、`3B` |
| 6 点、9 点 | 上下触头，9 点再加电缆头 | `6`、`9` |
| 12 点 | 12A 动静触头、12B 触头及电缆头和母排 | `12A`、`12B` |
| 15 点、18 点 | 第一盘 12B，第二盘分别用 3 或 6 个槽 | 首盘 `12B`，次盘 `15-2` 或 `18-2` |
| 自定义 | 逐槽填写设备 ID 和安装位置，允许留空 | `CUSTOM` |

[MainWindow.xaml](WinUI/MainWindow.xaml) 负责布局，[MainWindow.xaml.cs](WinUI/MainWindow.xaml.cs) 的 `plans` 将点数列表和配置列表映射至原生模板编号。每组分别保留当前选择。自定义只保留一个固定配置。选择第二盘会隐藏采集器复选框，返回第一盘时保留原勾选状态。纠错开关关闭为基础 M，打开为增强 Q。在相同码面尺寸下，较长的数据切到 Q 后可能需要更多模块，打印前应核对实际可读性。

摆盘 PNG 以 3000 × 4000 像素输出，托盘居中，外形与 260 × 340 mm、四角 R20 的实体盘对应。盘外透明，圆角采用抗锯齿过渡。按原标定位置读取四角码和各槽码，印刷仍用贴纸 PDF。

## 自定义槽位与清单

在「整盘」页选「自定义」，从 A1 到 C4 分别填写设备 ID 和安装位置。可以先写位置，之后再补设备码。勾选「采集器」后另有一行 GW，只填写设备 ID。「保存」导出自定义 TSV 清单，「导入」读回槽位、设备 ID、安装位置和采集器勾选状态。柜号、角标扩展数据及纠错级别由当前制码任务设置。

同一个设备 ID 可填写在同一柜或不同柜的多个槽内。每个槽位分别保留原码与位置，生成贴纸和摆盘图时按槽输出。自定义表格的读写逻辑见 [CustomTray.cs](WinUI/CustomTray.cs)。从电子表格复制多行时，可从某行设备 ID 栏开始粘贴两列，也可以仅在安装位置栏粘贴一列。

[CUSTOM.tsv](../交付/制码工具/样张/分盘与自定义/CUSTOM.tsv) 沿用 [旧 TXT](../交付/制码工具/样张/分盘与自定义/CUSTOM.txt) 的 8 枚设备原码。B2 放置温湿度传感器，位置为仪表室内壁。A1 和 A4 至 C4 仅预留安装位置。用下方命令生成的摆盘图 显示各槽文字。位置不写入二维码，也不改变贴纸或手机点表。手机需要相同配置时，在手机的自定义点位中设置。

TSV 使用 UTF-8，每行三列，由两个制表符分隔，保留空字段和行末制表符。首行字段依次为 `槽位`、`设备ID`、`安装位置`。第 2 行启用采集器时首列为 `GW`，第二列填写原码，末列为空。关闭时首列为 `-`，余列为空。第 3 至 14 行依次为 A1、B1、C1 至 A4、B4、C4。ID 和安装位置中的百分号与制表符分别编码为 `%25`、`%09`，读取时只解码一次。

命令行按清单中的采集器状态选 `CUSTOM` 或 `CUSTOM+GW`。原有 UTF-8 TXT 仍按槽位读取设备原码，减号表示空槽。下列示例在 Windows 工程目录执行，只输出摆盘 PNG。

```powershell
$list='../交付/制码工具/样张/分盘与自定义/CUSTOM.tsv'
& './build/制码工具.exe' plate CUSTOM $list './build/CUSTOM.png' M | Out-Null
```

## 命令行

```powershell
$bin='./build/制码工具.exe'
$list='../交付/制码工具/样张/12B.txt'
& $bin marks --cabinet AH01 build/marks.pdf | Out-Null
& $bin plate --cabinet AH01 12B+GW '../交付/项目制码数据/东厂区/AH01.txt' build/AH01.png | Out-Null
& $bin marks TL build/TL.svg | Out-Null
& $bin device RAW $list build/labels.pdf | Out-Null
& $bin plate 12B+GW $list build/stickers.pdf | Out-Null
& $bin plate 12B+GW $list build/tray.png | Out-Null
& $bin device S1 $list build/labels-Q.pdf Q | Out-Null
```

- 末尾 M 或 Q 可选，默认 M。输入文件为 UTF-8，每行一个 ID 或原文码。模板名支持 3（电缆头）、3B（母排）、6、9、12A、12B 和 CUSTOM（逐槽原文）。末尾附加 +GW 自动将首行分配给采集器。
- 与「传感器配对.apk」共用 12+1 物理盘。15 和 18 点第一盘使用 12B，第二盘分别选 15-2、18-2，第二盘跳过 GW，前一或两排映射至逻辑第 5、6 排。自定义用完整原文，停用槽使用减号。样例见交付目录下「样张/分盘与自定义」。
- device 使用触头型(S1)、表带型(S2)、母排型(S3)、温湿度型(S4)、采集器(GW) 对应的括号内代码，或 RAW。带竖线的完整原文、URL 和 JSON 可用 RAW。包含竖线、左花括号、冒号或斜杠的行自动按原文处理。
- SVG 保存单个设备或指定 TL、TR、BL、BR 中的一个定位码。PDF 可跨页。命令行 PNG 接受一页数据，多页请用 PDF 或在界面中逐页导出 PNG。输出路径存在时命令行会替换目标，图形界面会先显示保存确认。
- 退出码 0 为成功，2 为参数错误，3 为输入文件读取失败，4 为内容或输出范围不符，5 为写入失败，11–16 为内嵌模块初始化失败。图形子系统在 PowerShell 中用管道等待结束并读取 $LASTEXITCODE。

## 柜号与角标

整盘和定位码共用四角制码逻辑。图形界面导入整盘清单时，文件主名与同目录的「柜门码.txt」某行一致即带入柜号，否则清空。粘贴时可手动填写。独立定位页进入时带入整盘柜号，修改不会影响原整盘。命令行和 MES 在 plate 或 marks 后传入 `--cabinet AH01`。柜号留空或省略参数沿用旧版通用角标，设备清单顺序不变。

`label_build_cabinet` 在原 `label_build` 末尾追加只读 UTF-8 柜号，调用结束后可释放。需要额外数据时使用 `label_build_payload`，再追加只读 UTF-8 载荷。CLI 示例为 `marks --cabinet AH01 --payload "room=01" build/marks.pdf`。图形界面换柜或重新导入整盘会清空扩展数据。角码编码集中在 src/job.c 的 markers 函数。当前把 12P_V1 的 TL、TR、BR、BL 和柜号写成 `V1:TL:AH01` 等，第二个冒号之后完整保留。柜号不要求全局唯一。调整编码需同步更新手机端解析。每柜打印一套四角，同柜分盘复用，换柜整套替换。

有扩展数据时使用 `V2:TL:4:AH01room=01`。4 是柜号的 UTF-8 字节数，随后读取完整柜号，剩下的内容都是扩展数据。文字只显示角位和柜号。带柜号定位码的 QR 版本从 3 开始，M / Q 纠错可分别容纳 42 / 32 字节。以上示例除去扩展数据占 12 字节，保持 29 × 29 模块时仍有 30 / 20 字节可用。更长时自动升版，最大版本 40，M / Q 编码总容量分别为 2331 / 1663 字节。此处为编码容量，实际可扫长度还取决于纸张、打印机和手机。

带柜号的定位贴纸沿灰色方形轮廓裁成 26 × 26 mm，码面 20 × 20 mm 居中。上方 3 mm 白边印方位，下方 3 mm 白边印柜号。文字占用了部分静区，请用实际纸张和手机试扫。带字版不具备四边连续的四模块静区。参考 [DENSO WAVE 版本与容量](https://www.qrcode.com/en/about/version.html) 和 [四模块静区](https://www.qrcode.com/en/howto/code.html)。

## 纸张、摆盘及出货接口

整盘模式的「贴纸 PDF」为一张 A4，含设备、槽号、四角定位、相别及排号。设备码模式每页 35 个，旁边标输入行号和设备 ID。定位模式独立制作完整托盘标贴。打印选实际大小，核对 50 mm 标尺。「摆盘 PNG」用于屏幕核对和手机相册识别。整盘 PNG 和 PDF 的用途、尺寸与画面各自独立。

src/job.h 的 label_size 和 cut_size 统一定义纸面毫米规格。设备有效码 10 × 10，四侧各 2，成品 14 × 14。旧版通用定位码 18 × 18，四侧各 4，成品 26 × 26。带柜号的 SVG 同样在上、下边距内印字。WinUI 预览、PDF、工厂 GDI 和 PNG 共享 src/draw.c 的码块几何。

工厂入口为 `print "打印机" "出货单号" "结果.json" plate --cabinet AH01 12B+GW 清单.txt M`。可将最后一段换成 `device RAW 清单.txt Q` 或 `marks`。每次使用独立回执路径，核对退出码与回执中的 jobId、status 和 submitted。作业提交成功只表示 Windows 队列接收。详见配套「工厂接口/工厂接口说明.txt」及 MES.ps1。

## WASM 接口

模块没有导入，导出 memory、input()、encode(length,quality)。把一段 UTF-8 字节写入 input() 返回的偏移，调用 encode，quality 的最低位为 0 表示 M，1 表示 Q。值 2 和 3 分别表示版本 3 起的 M 和 Q。单实例拥有一个输入工作区，各次编码完成后重新写入输入。工作区大小由 qrcodegen_BUFFER_LEN_MAX 给出，3918 字节。实际容量由纠错级别和 QR Code 最大版本决定。返回 0 为失败，成功时返回结果偏移。第一个字节为矩阵宽度 n，接下来是逐行低位在前的 1 位黑色像素。结果保留至下一次调用为止。

## 开源组成

- [Nayuki QR Code generator v1.8.0](https://github.com/nayuki/QR-Code-generator/tree/v1.8.0/c) · MIT。C 源码 SHA-256 为 300EFF07EE25BAAA7578F20284411638154716379437391E7E689C0E6CE81403，头文件 E82DF4BFF37D18B5863B9E7486FE6BDA1B6CDA8C3B9ECEBFEC473907265CB589。
- [wasm3 v0.5.0](https://github.com/wasm3/wasm3/tree/v0.5.0/source) · MIT。只解析内嵌模块，未开放运行任意 WASM。上游 zip 的 SHA-256 为 BB8C636AC2DDB1AACF853D5C5D46B883CC44B91CD0C0F1BD655EC9EC162CFC61。
- [zlib](https://zlib.net/) · 通过系统 UCRT64 开发包静态链接，在交付目录附许可文本。
