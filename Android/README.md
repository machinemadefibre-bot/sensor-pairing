# 传感器配对 Android

Android 端扫描托盘上的传感器二维码，按柜内测点累计读数。核验时可保留缺槽，所需测点全部通过后自动保存离线点表。

- 原生入口 `app/Main.java` 加载 WebView，`app/LiveCamera.java` 采集画面，`engine/` 实现 WASM 识别内核。
- 配对页面和流程改 `uni-x/src/pages/pair/`，台账读写改 `uni-x/src/storage/`，格式见[数据存储](数据存储.md)。

在本目录用 PowerShell 7 执行。准备 Python、Zig、Node.js 24 和[前端工具链](../工具链/README.md)。设置 `JAVA_HOME` 和 `ANDROID_HOME` 为 JDK 和 Android SDK 的绝对路径，安装平台 36 和 Build Tools 35.0.0。

~~~powershell
node validation/storage-check.mjs
pwsh -NoProfile -File ./build.ps1
~~~

首条命令检查台账状态转换。构建脚本重编 H5 和 WASM，签名并验签 `../交付/传感器配对.apk`。仅改 Java 或资源时可加 `-AssetsOnly` 复用已有 H5 和 WASM。

清单指定最低 API 26、目标 API 36。构建时递归编译 app 下的 Java 源文件，D8 从清单读取最低版本。单张照片优先通过系统 ACTION_PICK_IMAGES 选择，不支持时回退到 ACTION_OPEN_DOCUMENT，无需图库读取权限。识别内核由 WebView 加载 WASM，APK 中没有随包分发的 ELF 共享库。打包和验签后对齐检查使用 zipalign 的 `-P 16` 参数，16 KB 页设备上的运行情况仍需实机或模拟器验证。

离线回放前，用制码工具生成 AH01 的摆盘 PNG，将 `PAIR_SAMPLE` 指向该图片，确保同目录有同名 TXT 清单，再运行 `node validation/smoke.cjs`。安装 Playwright、Sharp 和 Chrome 后，默认读取 H5 产物及 assets 目录中的两个识别内核。验证签名包时，解压 APK 并将 `PAIR_WEB` 指向解出的 assets 目录，保留根目录的 pair.wasm、pair-simd.wasm 和 static/sql-wasm.wasm 的相对位置。

密钥库由 `PAIR_KEYSTORE` 指定，默认 `$HOME/.android/thermopair-v1.p12`，缺失时会新建。

槽位映射、设备类型匹配和采样边界已通过 CBMC 有界形式化验证。断言见 [validation/proof.c](validation/proof.c)，运行 `./validation/prove.cmd` 复核，结果写入 `out/proof.txt`。
