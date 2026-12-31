# Android 配对端

Android 2.1.5（74），包名 `net.chint.testsensorpairing`，最低 API 26，目标 API 36。应用在本地识别设备码，每盘确认后原位逐件安装，本盘处理完才可换盘，最后一盘结束后按收发器保存 SQLite 台账。安装引导通过 [InstallPhoto.java](app/InstallPhoto.java) 为系统相机提供临时写入地址，按测点留存安装照片。

[点表导入](uni-x/src/contracts/cabinets.js)按项目、配电室、收发器编号分组。两面都有测点时默认显示「⇌ 正面」，开始前点标题开头的「⇌」可切至「⇌ 背面（仅柔性标签）」。正面 A/B/C/N 的圆点依次为黄、绿、红、白，N 列共用环境温度测点。背面 3 行 8 列，按柜分组顺排 F01–F24，格子只显示勾号或空白。盘面和角标由 [receiverMold](uni-x/src/domain/pairing.js) 定义，首次定位至少需要当前面的三个不同角标。

## 代码入口

| 环节 | 文件与职责 |
| --- | --- |
| 宿主 | [Main.java](app/Main.java) 加载 WebView 并提供文件接口。`LiveCamera.java` 采集画面，`CodeTrack.java` 逐帧匹配已读码的位置，`DatabaseFile.java` 写台账。 |
| 页面 | [station.uts](uni-x/src/pages/pair/station.uts) 调度配对流程。[defaults.json](uni-x/src/domain/defaults.json) 定义模具、槽位、模板和码制。 |
| 扫码 | [scan.worker.js](uni-x/src/platform/scan.worker.js) 接收灰度帧或照片，[scan.js](uni-x/src/domain/scan.js) 调用 `engine/vision.c`。[slots.js](uni-x/src/platform/slots.js) 在定位复核期间并行读取槽位，复核通过后才采用结果。`registration.c` 拟合轨迹，`live.c` 判断跟踪和跨帧冲突。 |
| 配对 | [pairing.js](uni-x/src/domain/pairing.js) 绑定内核，`engine/pairing.c` 校验柜号、跨盘、重试、点位和地址。[placement.js](uni-x/src/domain/placement.js) 按柜分盘，正面按相别，背面柔性标签依次放入 F01–F24，[receiver.js](uni-x/src/domain/receiver.js) 汇总逐点读数与冲突。 |
| 台账 | [storage/index.js](uni-x/src/storage/index.js) 管理 SQL 事务与恢复。`engine/storage.c` 判断提交和回执，编码差量页与 CRC。详见[存储格式](数据存储.md)。 |
| 上传网关 | [ports.js](uni-x/src/contracts/ports.js) 按当前项目合并勾选的收发器。[gateway.c](engine/gateway.c) 为整批 UTF-8 JSON 追加 CRC-16/MODBUS，低字节在前。宿主分片传送，整批校验和写入后只确认一次。见[网关协议](../交付/接口与数据规范/接口与数据规范.md#上传网关)。 |
| 导出 | [export.js](uni-x/src/platform/export.js) 整理字段并序列化 JSON。`engine/workbook.c` 输出文件名、CSV 和 OOXML 工作表。 |

[wasm.py](wasm.py) 编译 `engine/*.c` 与 `vendor/quirc/*.c`，根据 `engine/*.exports` 汇总导出项，生成 `assets/pair.wasm` 与 `assets/pair-simd.wasm`。微信加载入口 [createWechatReader](uni-x/src/platform/wechat.js) 默认优先加载 SIMD 版，加载、编译或实例化失败时回退到标量版。路径配置与宿主服务注入见[扫码接入](扫码接入.md)。

## 构建与回放

在本目录使用 PowerShell 7、Python、Zig、Node.js 24 和[页面工具链](../工具链/README.md)。将 `JAVA_HOME`、`ANDROID_HOME` 设为 JDK 和 Android SDK 的绝对路径，安装 SDK Platform 36 和 Build Tools 35.0.0。`ZIG` 可指定 Zig 可执行文件。

```powershell
pwsh -NoProfile -File ./build.ps1
node validation/storage-check.mjs
node validation/data-check.mjs
```

[build.ps1](build.ps1) 编译 H5，再由 [build.py](build.py) 编译 WASM 和 Java，打包、签名、验签并检查对齐。默认输出 `../交付/传感器配对.apk`，可用 `PAIR_APK` 改路径。`PAIR_KEYSTORE` 指定签名库，默认 `$HOME/.android/thermopair-v1.p12`，缺失时自动创建。`-AssetsOnly` 复用已编译的 H5 和 WASM。

从本目录读取[内置点表](uni-x/src/domain/projects.json)，调用实际分盘函数，核对 1201 的 A1、B1、C1、N1、A2、B2、C2、N2 和 1202 的 F01 至 F07。

```powershell
node --input-type=module -e "import plans from './uni-x/src/domain/projects.json' with {type:'json'}; import {placeReceiver} from './uni-x/src/domain/placement.js'; for(const {receiver,layout} of plans) for(const t of placeReceiver(layout)) console.log(receiver,t.face,t.cells.filter(c=>c.i).map(c=>c.physical).join(' '))"
```

CBMC 入口为[角标定位](validation/tray/prove.py)、[跨帧状态转换](validation/tray/live-proof.c)和[台账提交与差量偏移](validation/data-proof.py)。在已加载 Visual Studio C++ 构建环境的 PowerShell 中执行。

```powershell
python validation/tray/prove.py
cbmc validation/tray/live-proof.c --function proofLiveTray_validate_transition --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --unwinding-assertions
python validation/data-proof.py
```
