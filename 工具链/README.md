# uni-app x 页面编译

[compile.ps1](compile.ps1) 用 Node.js 调用 HBuilderX 的 Vite 插件，编译 [Android 页面源码](../Android/uni-x/src)，返回编译进程退出码。

## 环境

Windows x64、PowerShell 7、Node.js 24。将以下插件放入本目录的 `HBuilderX/plugins/`，或用 `-HBuilderXRoot` 指向含 `plugins` 的安装目录。

- [HBuilderX 5.39.2026120809](https://download1.dcloud.net.cn/download/HBuilderX.5.39.2026120809.zip) 的 `uniapp-cli-vite`、`uniapp-uts-v1`，保留各自的 `node_modules`。
- [语言服务 1.1.0-2026111917](https://registry.npmjs.org/hbuilderx-plugin-hbuilderx-language-services/-/hbuilderx-plugin-hbuilderx-language-services-1.1.0-2026111917.tgz) 内 ZIP 的 `builtin-dts`，放到 `hbuilderx-language-services/builtin-dts`。

## 构建路径

- 单独验证页面时，在本目录执行 `pwsh -File ./compile.ps1`，默认输出到 `dist/`。`-InputPath` 和 `-OutputPath` 可改输入、输出目录，`-ViteRoot` 默认跟随输入。
- 更新 APK 时运行 [Android/build.ps1](../Android/build.ps1)，它将页面编译到 `Android/uni-x/dist/build/h5/`，由 [build.py](../Android/build.py) 打包进 APK 的 `assets/`。`-AssetsOnly` 会复用已有页面和 WASM。
