# Android 页面编译工具链

[compile.ps1](compile.ps1) 通过 Node.js 调用 HBuilderX 的 uni-app x 编译器，把 [页面源码](../Android/uni-x/src) 转为 Android WebView 离线加载的 HTML、脚本和静态资源。

[Android/build.ps1](../Android/build.ps1) 调用此脚本，将产物写入 `Android/uni-x/dist/build/h5` 后打包 APK。单独编译页面时在本目录运行 `pwsh -File ./compile.ps1`，默认输出到 `dist/`，可用 `-OutputPath` 改目录。

使用 Windows x64 和 Node.js（已验证 24.19.0）。脚本默认读取本目录下的 `HBuilderX/plugins`，单独编译时可用 `-HBuilderXRoot` 指定安装目录。

缺少插件时，按以下来源恢复到 `HBuilderX/plugins`。

- 从 [HBuilderX 5.39.2026120809](https://download1.dcloud.net.cn/download/HBuilderX.5.39.2026120809.zip) 提取 `uniapp-cli-vite` 和 `uniapp-uts-v1`，保留各自的 `node_modules`。
- 从 [语言服务 1.1.0-2026111917](https://registry.npmjs.org/hbuilderx-plugin-hbuilderx-language-services/-/hbuilderx-plugin-hbuilderx-language-services-1.1.0-2026111917.tgz) 内的 ZIP 提取 `builtin-dts`，放到 `hbuilderx-language-services/builtin-dts`。
