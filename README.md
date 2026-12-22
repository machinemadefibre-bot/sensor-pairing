# 传感器配对

在 Windows 上按柜号生成二维码，把设备放入对应托盘槽位，在 Android 上识别并保存配对结果。两端通过角标原文、物理槽位和模板编号对应。制码、识别和本地台账均可离线运行。远端同步与厂商下装的协议见[接口与数据规范](交付/接口与数据规范/接口与数据规范.md)。

| 目录 | 内容 |
| --- | --- |
| [Android](Android/README.md) | Java 相机及本地文件桥、uni-app x 页面、C 识别与配对核心、[SQLite 存储](Android/数据存储.md) |
| [Windows](Windows/README.md) | WinUI 3 界面、命令行、C 制码与排版、打印接口 |
| [工具链](工具链/README.md) | Web 编译入口、HBuilderX 插件下载地址和校验信息 |
| [交付](交付) | 接口模式和示例、工厂脚本、托盘参数与设计源码、试用清单及制码输入 |

[Android 与制码工具使用说明](交付/传感器配对使用说明.md)

Android 1.7.4（31）修复了二维码载荷解析和网格索引检查。解码器会拒绝截断的数据段、无效编码值和未知模式，并在读取网格前检查索引范围。应用包名为 `net.chint.testsensorpairing`。

应用仅使用 SQLite 读写台账，不再从旧版 records.json 导入数据。应用支持三个角标初定位。转动手机时，陀螺仪辅助预测角标和设备码的搜索位置，并短时修正绿点显示。只有当前画面中实际读到并通过核验的码才计入进度。斜拍时，应用以托盘平面上下各 10 毫米的槽体判断设备码归属。整盘扫码时，取景框底部右侧的托盘小图显示本盘累计进度。移动手机分区取景时，每读到一个有效设备码，对应槽位就会亮起绿点。已读设备码可辅助后续定位，整盘读齐并通过核验后自动接收。应用按点位保存记录，同一设备编号可在多个点位复用。Windows 自定义整盘支持[设备 ID 与安装位置两列输入](交付/制码工具/样张/分盘与自定义/CUSTOM.tsv)。安装位置显示在摆盘图中，不写入二维码。

## 从源码构建

下面的命令都从仓库根目录用 Windows x64 和 PowerShell 7 执行。两端均用 Zig 0.13.0，先将 zig 加入 PATH。仓库不带本机工具缓存、签名文件或项目编译产物。

### Windows 制码工具

安装 .NET 10 SDK、Windows SDK 26100 与 MSYS2 UCRT64 的 GCC、binutils、静态 zlib。确保 gcc、ar、windres 可用。首次构建通过 NuGet 还原 Microsoft.WindowsAppSDK 1.8.260317003。

~~~powershell
pwsh -NoProfile -File ./Windows/build.ps1
$bin = './Windows/build/制码工具.exe'
& $bin plate --cabinet AH01 12B+GW './交付/项目制码数据/东厂区/AH01.txt' './Windows/build/AH01.png' | Out-Null
& $bin plate --cabinet AH01 --payload 'factory=East;room=01;serial=20261216-00000001' 12B+GW './交付/项目制码数据/东厂区/AH01.txt' './Windows/build/AH01-long.png' | Out-Null
& $bin plate --cabinet '柜A' --payload '批次01' 12B+GW './交付/项目制码数据/东厂区/AH01.txt' './Windows/build/中文Q.png' Q | Out-Null
Copy-Item './Windows/build/AH01.png' './交付/项目制码数据/东厂区/'
& $bin plate CUSTOM './交付/制码工具/样张/分盘与自定义/CUSTOM.tsv' './Windows/build/CUSTOM.png' M | Out-Null
Copy-Item $bin './交付/制码工具/'
~~~

需要重建全部试用柜的摆盘图和打印页时，使用上面定义的 $bin 并在仓库根目录运行。

~~~powershell
$project = './交付/项目制码数据'
foreach ($row in (Import-Csv "$project/项目索引.csv")) {
    $inputFile = Join-Path $project $row.整盘输入
    $stem = [IO.Path]::ChangeExtension($inputFile,$null)
    & $bin plate --cabinet $row.柜号 12B+GW $inputFile "$stem.png" | Out-Null
    $folder = New-Item -ItemType Directory -Force -Path (Join-Path './交付/出货贴纸' $row.项目)
    $sheet = Join-Path $folder.FullName $row.柜号
    & $bin plate --cabinet $row.柜号 12B+GW $inputFile "$sheet-整盘贴纸.pdf" | Out-Null
    & $bin marks --cabinet $row.柜号 "$sheet-定位码.pdf" | Out-Null
}
~~~

默认由 src/encoder.c 和 vendor/qrcodegen.c 生成 Windows/build/labels.wasm，再嵌入 LabelCore.dll。只重编原生核心时执行 ./Windows/native.ps1。若要使用 -UseBuiltModule，先自行将已生成的 labels.wasm 缓存到 Windows/module/。上面的复制步骤让 [MES.ps1](交付/制码工具/工厂接口/MES.ps1) 能按相对路径找到程序。实际打印参数和回执见[工厂接口说明](交付/制码工具/工厂接口/工厂接口说明.txt)。

### Android

准备 Python 3、Node.js 24、JDK 17、Android SDK Platform 35 和 Build Tools 35.0.0。JAVA_HOME、ANDROID_HOME 指向各自安装根目录的绝对路径。按[工具链说明](工具链/README.md)还原 HBuilderX 5.39.2026120809 的插件到工具链/HBuilderX/plugins，包括类型声明。完整构建会重新编译页面、识别核心和 Java。

~~~powershell
pwsh -NoProfile -File ./Android/build.ps1
Get-FileHash './交付/传感器配对.apk' -Algorithm SHA256
~~~

首次运行默认在当前用户的 .android 目录生成 thermopair-v1.p12 和受 Windows 用户保护的口令文件。已有签名可在运行前用 PAIR_KEYSTORE 指向仓库外的 PKCS#12 文件，按提示输入口令。覆盖安装原版需要原签名。新生成的密钥只能用于自己的构建和后续升级。PAIR_APK 可指定其他 APK 输出路径。

WeChat QRCode 的 SSD 检测与 SR 超分权重已编入 C 头文件。用 Python 运行 [weights.py](Android/models/wechat/weights.py) 可从仓库内的固定版本模型离线重建权重，详见[移植与复核](Android/models/wechat/模型移植与复核.md)和[原始许可](Android/models/wechat/model/LICENSE)。

只重建识别核心可运行 python Android/wasm.py。脚本把 engine 和 vendor/quirc 的 C 文件分别编为 assets/pair.wasm 与 assets/pair-simd.wasm。两者均不入库。SQLite 使用 [sql.js 1.17.0](https://github.com/sql-js/sql.js/tree/v1.17.0) 的固定发行文件，JS、WASM 和 MIT 许可一起放在 Android/uni-x/src/static。quirc、jsmn、qrcodegen 和 wasm3 的许可证或版权声明保存在各端 vendor 目录及上游源文件中。

### 托盘

~~~powershell
python -m pip install -r './交付/托盘/设计源/requirements.txt'
python './交付/托盘/设计源/build.py'
~~~

[layout.json](交付/托盘/layout.json) 为编辑入口。脚本生成打印件、EVA 分层图与实体模型。改变槽位几何后，应同步复核 Android 默认模板和 Windows 排版。详见[打印与装配](交付/托盘/打印与装配.md)。

[整块 EVA 加工](交付/托盘/05 EVA整块加工/加工说明.md) 单独使用 Python 3.12、微软雅黑和 ReportLab。保留原有槽口，13 个槽深 8 mm，底厚 10 mm，整圈内壁以高 8 mm、每侧内收 2 mm 的四分之一椭圆过渡到平底。提手两面孔沿为 R2。以下命令生成单实体 STEP、DXF 和两页 PDF，不改 03 目录的实体模型。

~~~powershell
python -m pip install -r './交付/托盘/设计源/requirements.txt' reportlab==4.4.9
python './交付/托盘/设计源/eva_cnc.py'
~~~

## 角标协议

带柜号的四角码使用 20 mm 有效码区，沿外框裁成 26 × 26 mm 正方形。上方 3 mm 白边印方位，下方 3 mm 白边印柜号。文字占用部分静区，批量制码前需按实际打印尺寸试扫。二维码最低使用版本 3，随内容增长自动升版。同柜且原文一致的角标至少需要三个。旧版无号 `MOLD|12P_V1` 定位码保留 18 mm 有效码区，先选柜后也可用三个不同方位的角标完成初定位。

| 左上角示例 | 解读 |
| --- | --- |
| `V1:TL:AH01` | 柜号 AH01，无附加数据 |
| `V2:TL:4:AH01原文` | 冒号后的 4 表示柜号占 4 个 UTF-8 字节，剩下的“原文”为附加数据 |
| `V2:TL:4:柜A批次01` | 柜号“柜A”共 4 个 UTF-8 字节，附加数据为“批次01” |

四角的方向字段分别为 TL、TR、BR、BL。解析 V2 时按字节长度截取柜号，附加数据可以包含冒号。参见[制码入口](Windows/src/job.c)、[识别核心](Android/engine/vision.c)和[协议集成测试](Android/validation/tray/test.mjs)。

## 开发验证

[光追托盘](测试工具/光追托盘/README.md) 可用 Blender 模拟码面随机姿态和多角度拍摄，再用本仓的 Android 识别核心逐帧检查错槽和漏读。

~~~powershell
node Android/validation/storage-check.mjs
node Android/validation/ports/check.mjs
node Android/validation/ports/measure.mjs
python -m pip install jsonschema openapi-spec-validator
python Android/validation/ports/spec.py
~~~

前两项检查本地存储和接口状态。后两项以生成的示例数据重建接口文件，可通过 PAIR_CONTRACTS 指定已有示例的副本目录。

运行制码工具示例生成 AH01.png、AH01-long.png 与 中文Q.png 后，可测试不同角标遮挡情形。形式化检查使用 CBMC 和 Visual Studio 2022 Build Tools。

~~~powershell
python -m pip install pillow qrcode numpy
Push-Location Android
python wasm.py
python validation/tray/scene.py
node validation/tray/test.mjs assets/pair.wasm
node validation/tray/test.mjs assets/pair-simd.wasm
node validation/tray/station.mjs
python validation/tray/skew.py
node validation/tray/skew.mjs assets/pair-simd.wasm
./validation/tray/prove.cmd
Pop-Location
~~~

Windows 验证还用到以下样张，可用前面构建的程序从试用文本生成。

~~~powershell
$bin = './Windows/build/制码工具.exe'
$d = './交付/制码工具/样张'
foreach ($ext in 'png','pdf') {
    & $bin marks "$d/定位码.$ext" | Out-Null
    & $bin device RAW "$d/12B.txt" "$d/设备码.$ext" | Out-Null
}
& $bin plate 12B+GW "$d/12B.txt" "$d/12B.png" | Out-Null
python -m pip install pillow pypdfium2 numpy zxing-cpp
pwsh -NoProfile -File ./Windows/verification/check.ps1
~~~

测试代码只在开发目录中使用。当前版本的协议、存储与定位检查只用试用数据。历史性能对照和现场回放脚本需要另备基线、参考摘要及授权图像，外部输入放在 test-inputs 下。浏览器回放另需 Playwright、sharp、jszip 和 Chrome。试用编号仅供离线验证。仓库不包含手机导出、现场照片、历史安装包或实测日志。
