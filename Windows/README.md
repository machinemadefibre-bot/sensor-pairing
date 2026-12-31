# Windows 制码工具 2.1.6

Windows x64 下载单文件 `制码工具.exe` 即可运行。首次启动会在用户临时目录解包运行库。设备清单由用户提供，示例见[双面托盘](../交付/项目制码数据/双面托盘)。

## 按收发器分盘

选择「整盘 → 双面盘」，选当前盘面并导入同名 TSV。Windows 按已有槽序制码，手机导入点表。提手朝下，收发器留在盘外，每次只装一面，清空后再翻面。

| 盘面 | 示例 | 槽序 |
| --- | --- | --- |
| 正面 FRONT16 | 1201，8 点 | A1、B1、C1、N1 至 A4、B4、C4、N4。N/环境 白底深字，N1 至 N4 配白色条 |
| 背面 BACK24 | 1202，7 点 | 竖放柔性标签，不分相。按柜号在柔性记录中首次出现的顺序分组，同柜按点表行序，从 F01 到 F24 |

导入时会先校验整份文件。空文件、缺少设备号的外形行、未知外形或错误规格不会替换现有作业。要生成空盘图，在清单中写入 `-`。自定义模板保存的前三列为槽位、设备ID、安装位置。含贴纸信息时追加外形和规格两列，重新导入可恢复贴纸尺寸。

无标题 UTF-8 TSV 每槽一行，空槽写 `-`。依次用制表符分隔设备原码、外形和可选规格。正面使用螺帽、垫片、L型垫片、卡扣、套环或绝缘塞。前三种可填 M8、M10、M12、M14、M16、M18、M20。外形和规格不改变二维码原文。卡扣侧放，长侧面居中贴 6.56 mm 方贴（码区 5.56 mm，四边各留白 0.50 mm，按模型估算，量产前用实物试贴试扫），其他 14 mm。

`plate` 输出设备贴纸 PDF 或摆盘 PNG。`marks` 只印当前面四角。按左上、右上、右下、左下依次为正面 MFTL、MFTR、MFBR、MFBL，背面 MBTL、MBTR、MBBR、MBBL。角标为 QR V1 H，21 × 21 格，码区 18 mm，四边各留白 4 mm。整套相别、槽号和角标见托盘 04 PDF，按实际大小 100% 打印，避免重复贴角标。

## 程序与构建

- [App.xaml.cs](WinUI/App.xaml.cs) 无参数时启动 [MainWindow](WinUI/MainWindow.xaml.cs)，有参数时调用 [cli.c](src/cli.c) 的 `marks`、`device`、`plate` 或 `print`。
- 界面和命令行共用 `LabelCore.dll`。[job.c](src/job.c) 解析清单，[draw.c](src/draw.c) 排版，[factory.c](src/factory.c) 提交打印任务。盘面尺寸与[托盘布局](../交付/托盘/layout.json)对应。
- [native.ps1](native.ps1) 将 [encoder.c](src/encoder.c) 和 qrcodegen 编译为 `labels.wasm`，嵌入 DLL，由 WASM3 执行。自定义位置文字参与摆盘图绘制，二维码保留设备原文。

在 Windows x64 本目录使用 PowerShell 7、.NET 10 SDK、Windows SDK 26100、Zig 0.13.0 和 MSYS2 UCRT64。将 GCC、ar、windres 加入 PATH，安装静态 zlib。

```powershell
pwsh -File ./build.ps1 -Zig zig
$bin = './build/制码工具.exe'
$data = '../交付/项目制码数据/双面托盘'
& $bin plate FRONT16 "$data/1201-FRONT16.tsv" ./build/1201.pdf | Out-Null
& $bin plate BACK24 "$data/1202-BACK24.tsv" ./build/1202.png | Out-Null
& $bin marks FRONT16 ./build/FRONT16.pdf | Out-Null
& $bin marks BACK24 ./build/BACK24.pdf | Out-Null
```

[verification/check.ps1](verification/check.ps1) 运行 GCC 覆盖率检查、CBMC 验证和图码回读。用 `-Samples` 指定包含打印 PDF 和摆盘 PNG 的制码样张目录。单独制码、打印与其它模板参数见[制码说明](../交付/制码工具/使用说明.txt)和[工厂接口](../交付/制码工具/工厂接口/工厂接口说明.txt)。

### 代码入口与验证范围

命令行从 `label_process_command` 进入。窗口通过 [Core.cs](WinUI/Core.cs) 调用 [label.h](src/label.h)，由 `label_create_payloadJob_bor_elem` 创建任务。返回的错误文本由库保留，读取文件所得缓冲区由调用方通过 `label_free_text` 释放。更改 WebAssembly 接口后，用 Zig 重建模块和主程序，再运行验证。

验证分成原生编码与清单、Windows 桌面程序两组。桌面组先运行命令行，再用内存设备上下文模拟打印队列，最后对同一个清单对象文件回放组件故障。测试只写本地回执，不向实体打印机提交。每组按 gcov 分支方向去重，未命中且未经证明的方向均计入分母。CBMC 分别验证二维码模块索引和版面计算，模型位置覆盖率单独报告。
