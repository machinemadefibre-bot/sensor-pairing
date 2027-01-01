# Android 配对端

[AndroidManifest.xml](AndroidManifest.xml) 定义包名、版本、SDK 级别和相机权限。[Main.java](app/Main.java) 加载离线 WebView，提供相机和文件桥。[web.js](uni-x/src/platform/web.js) 绑定 WASM、台账和宿主接口，[station.uts](uni-x/src/pages/pair/station.uts) 调度配对与安装。

## 代码入口

**点表与分盘。** [cabinets.js](uni-x/src/contracts/cabinets.js) 按项目、配电室、收发器分组。[placement.js](uni-x/src/domain/placement.js) 按柜号首次出现的顺序分盘，默认正面优先。正面按相别放置，环境温度共用 N 列，背面仅放柔性标签，依次用 F01–F24。

[defaults.json](uni-x/src/domain/defaults.json) 提供初始模具、点位模板和码制。改盘面时对照 [receiverMold](uni-x/src/domain/pairing.js) 和[托盘布局](../交付/托盘/layout.json)，核对槽位坐标、面别与角标。

**扫码与跟踪。**

1. [LiveCamera.java](app/LiveCamera.java) 采集画面，[CodeTrack.java](app/CodeTrack.java) 在预览帧间匹配已读码的位置。
2. [scan.worker.js](uni-x/src/platform/scan.worker.js) 接收灰度帧或照片，经 [scan.js](uni-x/src/domain/scan.js) 调用 [vision.c](engine/vision.c)。首次定位至少需要当前面三个不同角标。[slots.js](uni-x/src/platform/slots.js) 与定位复核并行读槽，复核通过才采用读数。
3. [registration.c](engine/registration.c) 根据观测点和相机运动估计盘面变换。[tray.js](uni-x/src/domain/tray.js) 保存帧间状态，调用 [live.c](engine/live.c) 判断跟踪是否有效、同槽读数是否冲突。另见[扫码接入](扫码接入.md)和[模型复建](models/wechat/模型移植与复核.md)。

**核验与提交。** [pairing.c](engine/pairing.c) 校验柜号、盘次、重试、点位和地址。[receiver.js](uni-x/src/domain/receiver.js) 汇总读数，跨盘、已锁草稿和已配记录查重。更正时排除原记录。逐盘安装后按收发器[提交台账](数据存储.md)。

**导出与网关。** [export.js](uni-x/src/platform/export.js) 整理字段、序列化 JSON，[workbook.c](engine/workbook.c) 生成文件名、CSV 和工作表。[ports.js](uni-x/src/contracts/ports.js) 在当前项目内合并勾选的收发器，[gateway.c](engine/gateway.c) 在整批 UTF-8 JSON 后追加低字节在前的 CRC-16/MODBUS。分片传输后只确认整批，见[网关协议](../交付/接口与数据规范/接口与数据规范.md#上传网关)。

## 构建与回放

在 `Android/` 运行。使用 PowerShell 7、Python、Zig（可设 `ZIG`）、Node.js 24 和[页面工具链](../工具链/README.md)。`JAVA_HOME`、`ANDROID_HOME` 指向 JDK 和 Android SDK 的绝对路径，安装 Platform 36、Build Tools 35.0.0。

```powershell
pwsh -NoProfile -File ./build.ps1
```

[build.ps1](build.ps1) 先编译 H5，再调用 [build.py](build.py) 编译 WASM 和 Java、打包、对齐、签名，最后验签并复查对齐。`-AssetsOnly` 复用已有 H5 和 WASM。

- [wasm.py](wasm.py) 编译 `engine/*.c` 和 `vendor/quirc/*.c`，生成 `assets/pair.wasm`、`assets/pair-simd.wasm`。改 C 导出接口时同步更新 `engine/*.exports`。
- `PAIR_APK` 默认 `../交付/传感器配对.apk`。`PAIR_KEYSTORE` 默认 `$HOME/.android/thermopair-v1.p12`，缺失会新建。覆盖安装需沿用原签名库。

核对内置分盘，1201 正面 A1 至 N2，1202 背面 F01 至 F07。

```powershell
node -e "const {placeReceiver}=require('./uni-x/src/domain/placement.js');for(const {receiver,layout} of require('./uni-x/src/domain/projects.json'))for(const t of placeReceiver(layout))console.log(receiver,t.face,t.cells.filter(c=>c.i).map(c=>c.physical).join(' '))"
```

CBMC 检查角标、跨帧状态和台账。加载 Visual Studio C++ 环境，台账另需 GCC/gcov。

```powershell
python validation/tray/prove.py
cbmc validation/tray/live-proof.c --function proofLiveTray_validate_transition --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --unwinding-assertions
python validation/data-proof.py
```
