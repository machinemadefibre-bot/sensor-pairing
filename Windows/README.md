# Windows 制码工具

## 入口与数据流

[App.xaml.cs](WinUI/App.xaml.cs) 无参数启动 [MainWindow](WinUI/MainWindow.xaml.cs)，有参数调用 [cli.c](src/cli.c) 的 `label_process_command`。两条路径共用 `LabelCore.dll`。

- 窗口通过 [Core.cs](WinUI/Core.cs) 绑定 [label.h](src/label.h)，由 [label.c](src/label.c) 管理当前任务和预览。修改导出签名或枚举值时同步 C# 声明。
- 两端都由 [job.c](src/job.c) 解析清单、创建任务，[draw.c](src/draw.c) 排版，[output.c](src/output.c) 写文件。CLI 的 `print` 通过 [factory.c](src/factory.c) 提交打印并写回执。

## 会话与失败恢复

- 单线程运行独立命令，或在 `label_initialize_session` 与 `label_deinitialize_session` 之间维护一个会话。
- `label_create_payloadJob_bor_elem` 就地解析以 NUL 结尾的可写 UTF-8 清单，不保留输入指针。成功返回 NULL，失败返回静态错误文本，不可释放。
- 创建任务前会释放旧任务和预览。打开和拖放都走 `ImportManifest`，先试建，成功后更新界面。试建或自定义清单加载失败时，`Rebuild()` 从原界面重建任务。
- `label_read_manifest_give_byte` 返回的缓冲区用 `label_free_text` 释放。码文和 BGRA 预览由库持有，重建任务或关闭会话后失效。下次请求预览也会替换上次的 BGRA。

## 双面盘

[示例 TSV](../交付/项目制码数据/双面托盘)按槽序逐行输入，空槽写 `-`。外形和规格不入码。`plate` 输出设备贴纸 PDF 或摆盘 PNG，`marks` 单独输出角标。参数和回执见[制码说明](../交付/制码工具/使用说明.txt)与[工厂接口](../交付/制码工具/工厂接口/工厂接口说明.txt)。

改模板时同步 [job.h](src/job.h) 枚举、job.c 槽数、CLI 名称表和窗口的 Pattern 索引（FRONT16 为 9，BACK24 为 10）。盘面坐标按 [layout.json](../交付/托盘/layout.json) 核对，draw.c 和 Android 的 [receiverMold](../Android/uni-x/src/domain/pairing.js) 各自定义坐标。

## 构建与验证

Windows x64、PowerShell 7、.NET 10 SDK、Windows SDK 26100、Zig 0.13.0、MSYS2 UCRT64。安装静态 zlib，将 gcc、ar、windres 加入 PATH。在本目录构建单文件程序并生成示例摆盘图。

```powershell
pwsh -File ./build.ps1 -Zig zig
& ./build/制码工具.exe plate FRONT16 ../交付/项目制码数据/双面托盘/1201-FRONT16.tsv ./build/1201.png | Out-Null
```

[native.ps1](native.ps1) 将 [encoder.c](src/encoder.c) 和 qrcodegen 编成 `build/labels.wasm`，经 [app.rc](src/app.rc) 嵌入 DLL，[engine.c](src/engine.c) 用 WASM3 加载。改编码器或导出接口后完整重建，`-UseBuiltModule` 只复制本地 `module/labels.wasm`，该文件未入库。

构建后执行 `pwsh -File ./verification/check.ps1`。用 `-Samples` 指向交付套件中含 PDF、PNG 和清单的完整样张目录。验证需 gcov、VS 2022 Build Tools、CBMC 和 Python（Pillow、pypdfium2、NumPy、zxing-cpp）。

- 编码与排版改动检查 CBMC 的模块索引和布局断言，以及 PDF、PNG 回读结果。
- 清单和打印改动检查原生核心、桌面 C 两组 gcov 分支方向覆盖率，未命中的方向仍计入分母。打印用模拟队列。
- 窗口改动另测打开、拖放及导入失败后能否导出原任务。
