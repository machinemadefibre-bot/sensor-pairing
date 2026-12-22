# 传感器配对 Android

Android 端扫描托盘上的传感器二维码，按柜内测点累计读数。核验时可保留缺槽，所需测点全部通过后自动保存离线点表。

- 原生入口 `app/Main.java` 加载 WebView，`app/LiveCamera.java` 采集画面，`engine/` 实现 WASM 识别内核。
- 配对页面和流程改 `uni-x/src/pages/pair/`，台账读写改 `uni-x/src/storage/`，格式见[数据存储](数据存储.md)。

在本目录用 PowerShell 7 执行。准备 Python、Zig、Node.js 24 和[前端工具链](../工具链/README.md)。设置 `JAVA_HOME` 和 `ANDROID_HOME` 为 JDK 和 Android SDK 的绝对路径，安装平台 35 和 Build Tools 35.0.0。

~~~powershell
node validation/storage-check.mjs
pwsh -NoProfile -File ./build.ps1
~~~

首条命令检查台账状态转换。构建脚本重编 H5 和 WASM，签名并验签 `../交付/传感器配对.apk`。仅改 Java 或资源时可加 `-AssetsOnly` 复用已有 H5 和 WASM。

密钥库由 `PAIR_KEYSTORE` 指定，默认 `$HOME/.android/thermopair-v1.p12`，缺失时会新建。

槽位映射、设备类型匹配和采样边界已通过 CBMC 有界形式化验证。断言见 [validation/proof.c](validation/proof.c)，运行 `./validation/prove.cmd` 复核，结果写入 `out/proof.txt`。
