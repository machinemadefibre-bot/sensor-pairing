# uni-app x 页面编译

[compile.ps1](compile.ps1) 用 Node.js 调用 HBuilderX 的 uni-app x 编译器。默认读取 [Android/uni-x/src](../Android/uni-x/src)，构建 H5 到本目录的 `dist/`。[Android 构建脚本](../Android/build.ps1) 指定输出到 `Android/uni-x/dist/build/h5/`，供 WebView 离线加载。

在 Windows x64 使用 PowerShell 7 和 Node.js 24。脚本默认从本目录的 `HBuilderX/plugins/` 加载以下插件。

- `uniapp-cli-vite` 和 `uniapp-uts-v1` 来自 HBuilderX 5.39.2026120809，保留各自的 `node_modules`。
- `hbuilderx-language-services/builtin-dts` 来自 `hbuilderx-plugin-hbuilderx-language-services` 1.1.0-2026111917 包内的 ZIP。

在本目录运行 `pwsh -File ./compile.ps1`。`-HBuilderXRoot` 指向包含 `plugins` 的安装目录，`-InputPath` 和 `-OutputPath` 指定源码和产物目录，`-ViteRoot` 默认跟随输入目录。脚本返回编译进程的退出码。
