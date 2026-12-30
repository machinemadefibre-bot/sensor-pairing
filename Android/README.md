# Android 配对端

Android 2.1.4（73），包名 `net.chint.testsensorpairing`，最低 API 26，目标 API 36。应用在本地识别设备码，每盘确认后原位逐件安装，本盘处理完才可换盘，最后一盘结束后按收发器保存 SQLite 台账。安装引导通过 [InstallPhoto.java](app/InstallPhoto.java) 为系统相机提供临时写入地址，按测点留存安装照片。

正面按相别摆放。背面柔性标签无相别，按柜分组，从左到右、从上到下连续使用 F01 至 F24。剩余槽位不足时整柜另开一盘，单柜超过 24 个标签才独立拆盘。

双面托盘的角标从左上角顺时针排列，正面用 `MFTL MFTR MFBR MFBL`，背面用 `MBTL MBTR MBBR MBBL`。角标采用 QR Version 1、H 级纠错，21 × 21 格，墨区 18 mm，四边各留白 4 mm。初次定位需要当前面至少三个不同角标。切面时清空跟踪，混入另一面的角标会拒绝本帧。

## 代码入口

| 环节 | 文件与职责 |
| --- | --- |
| 宿主 | [Main.java](app/Main.java) 加载 WebView 并提供文件接口。`LiveCamera.java` 采集画面，`CodeTrack.java` 逐帧匹配已读码的位置，`DatabaseFile.java` 写台账。 |
| 页面 | [station.uts](uni-x/src/pages/pair/station.uts) 调度配对流程。[defaults.json](uni-x/src/domain/defaults.json) 定义模具、槽位、模板和码制。 |
| 扫码 | [scan.worker.js](uni-x/src/platform/scan.worker.js) 接收灰度帧或照片，[scan.js](uni-x/src/domain/scan.js) 调用 `engine/vision.c`。[slots.js](uni-x/src/platform/slots.js) 在定位复核期间并行读取槽位，复核通过后才采用结果。`registration.c` 拟合轨迹，`live.c` 判断跟踪和跨帧冲突。 |
| 配对 | [pairing.js](uni-x/src/domain/pairing.js) 绑定内核，`engine/pairing.c` 校验柜号、跨盘、重试、点位和地址。[placement.js](uni-x/src/domain/placement.js) 按柜分盘，正面按相别，背面柔性标签依次放入 F01–F24，[receiver.js](uni-x/src/domain/receiver.js) 汇总逐点读数与冲突。 |
| 台账 | [storage/index.js](uni-x/src/storage/index.js) 管理 SQL 事务与恢复。`engine/storage.c` 判断提交和回执，编码差量页与 CRC。详见[存储格式](数据存储.md)。 |
| 导出 | [export.js](uni-x/src/platform/export.js) 整理字段并序列化 JSON。`engine/workbook.c` 输出文件名、CSV 和 OOXML 工作表。 |

[wasm.py](wasm.py) 编译 `engine/*.c` 与 `vendor/quirc/*.c`，合并脚本中的导出项和 `engine/*.exports`，生成 `assets/pair.wasm` 与 `assets/pair-simd.wasm`。微信加载入口 [createWechatReader](uni-x/src/platform/wechat.js) 默认优先加载 SIMD 版，加载、编译或实例化失败时回退到标量版。路径配置与宿主服务注入见[扫码接入](扫码接入.md)。

## 构建与回放

在本目录使用 PowerShell 7、Python、Zig、Node.js 24 和[页面工具链](../工具链/README.md)。将 `JAVA_HOME`、`ANDROID_HOME` 设为 JDK 和 Android SDK 的绝对路径，安装 SDK Platform 36 和 Build Tools 35.0.0。`ZIG` 可指定 Zig 可执行文件。

```powershell
pwsh -NoProfile -File ./build.ps1
node validation/storage-check.mjs
node validation/data-check.mjs
```

[build.ps1](build.ps1) 编译 H5，再由 [build.py](build.py) 编译 WASM 和 Java，打包、签名、验签并检查对齐。默认输出 `../交付/传感器配对.apk`，可用 `PAIR_APK` 改路径。`PAIR_KEYSTORE` 指定签名库，默认 `$HOME/.android/thermopair-v1.p12`，缺失时自动创建。`-AssetsOnly` 复用已编译的 H5 和 WASM。

旧版 AH01 回放使用历史配置，安装 Playwright、Sharp 和 Chrome 后运行 `node validation/smoke.cjs`。`PAIR_SAMPLE` 可指定带同名 TXT 清单的 PNG，`PAIR_WEB` 可指向解压 APK 的 `assets` 目录，`RECOVERY=1` 启用失败照片恢复回放。

CBMC 检查入口包括[槽位映射](validation/proof.c)、[跨帧状态转换](validation/tray/live-proof.c)和[台账提交与差量偏移](validation/data-proof.py)。
