# 光追托盘

在仓库根目录打开 PowerShell。先按[构建说明](../../README.md)准备 Zig 0.13.0、Python 3.12 及托盘设计依赖。工具使用仓库里的托盘尺寸和 12B 试用码文。整板 STL 和识别核心需在本地生成。

~~~powershell
New-Item -ItemType Directory -Force Android/assets | Out-Null
python Android/wasm.py
python './交付/托盘/设计源/build.py'
Set-Location './测试工具/光追托盘'
~~~

需要 uv、Node.js 24 和 Blender 4.5。uv 首次执行会安装脚本声明的 Pillow 和 qrcode。Blender 从 BLENDER 环境变量、PATH 或 Windows 默认安装目录查找，也可传 --blender 指定可执行文件。

Windows 图形界面还需可从 PATH 启动的 pythonw.exe 和 Tkinter。结果目录包含本机路径，不随源码提交。

## Windows 批量测试

界面默认使用分层随机机位。每轮拍摄三帧，第 1、2 轮互补，第 3、4 轮互补，依此类推。每对完整轮次在 0° 至 30° 的六个 5° 区间内各随机拍摄一帧。奇数轮批次末尾的单轮只覆盖其中三个区间。方位角与取景比例另行抽样，拍摄距离按实际机位统计。已有批次继续按其原始机位统计。

双击「启动测试.cmd」，在左侧输入随机轮数并开始。批次最多同时运行 10 路，按轮次错开启动，每隔约 0.85 秒启动一路。有空位时按顺序补入下一轮，失败轮次保留日志。每轮独立随机种子，默认三帧、每像素四次采样。界面显示几何生成进度、渲染画面和当前识别结果。全部轮次结束后自动统计，可从「统计曲线.cmd」重新打开历史批次。

GUI 在「测试结果」下按批次和轮次保存数据。每轮成功后，程序把随机种子、采样方式、相机位置和姿态、焦距、光照、码面世界坐标、真值、逐槽结果、识别耗时和整轮耗时写入 stats.json。核对写入结果后才清理该轮临时图片和过程日志。未完成、失败或核对不通过的轮次保留原始数据。需要保留原图以便回放时可使用下面的独立命令行入口。

## 统计曲线与角度热图

curves.png、curves-gateway.png 和 curves-all.png 为统计曲线，对应的 angles.png、angles-gateway.png 和 angles-all.png 为角度热图。三组分别展示 12 个传感器、采集器和全部设备。angles.csv 和 angles.json 保存分组统计，observations.csv 每行对应一帧的一个期望槽位。用以下命令可单独复算已有批次，参数为具体批次目录。

```powershell
python angle_stats.py .\测试结果\批次目录
```

- 摆放角 pose 为码面外法线和托盘朝上法线的夹角。拍摄角 view 为相机相对托盘中心的天顶角。入射角 incidence 为码面外法线与码中心指向相机的向量之间的夹角，超过 90° 表示相机在码面背侧。
- 角度每档 5°，左端包含、右端不含，各轴最大值计入最后一档。joint 交叉统计摆放角与拍摄角。无样本的档位留空。识别率 rate 以百分数表示，分子是码文和槽位都正确的次数，分母为该组有完整真值和结果的期望槽位数。unlocated 为定位失败涉及的槽位数，已计入 miss。
- 同一灰度图哈希与槽位只计一次。rounds 按不同种子计数，同轮重复拍摄共享零件姿态。缺失和重复情况见 angles.json 的 issues。sampling 记录采样方式，角度来自实际每帧真值。固定机位下角度和距离可能同时变化，分组结果无法单独归因于角度。只展示观测结果，不设识别率阈值。
- distance 是相机光心到托盘上表面中心的距离，按 50 mm 分组。height 是码面四角相对槽底高度的均值，等于平面码中心离槽底的高度，按 5 mm 分组。缺少槽底高度的历史记录不参与高度统计，各指标缺失数见 missingByAxis。
- energy 是 Blender 面光源能量，按倍增区间分组。lightX、lightY、lightZ 为光源中心的世界坐标，单位 mm。lightAngle 是码面法线与码中心指向光源中心的向量夹角。相对直射强度估计 irradiance 为 (energy / 4800) × (400 / lightDistance)² × max(0, cos(lightAngle))，距离单位 mm。该近似量只用于比较，未计面积分布、遮挡、环境光和反射，不能换算为现场照度 lux。

## GPU 渲染与 CPU 识别

Blender Cycles 使用 RTX 5060，优先 OptiX，其次 CUDA。每帧 PNG 和真值 JSON 完成写入后，Node 在 CPU 上用 WASM 识别该帧，同时 GPU 开始下一帧。每轮只有一个识别进程，等待识别的帧保留在磁盘。--threads 控制 Blender 的 CPU 线程数。--replay 只运行 CPU 识别。

运行期间的 events.jsonl 按时间记录状态。time 是单调时钟的秒数。gpu 是设备及后端，renderFrame 和 scanFrame 分别表示正在渲染和处理的帧号，0 表示空闲。rendered 和 scanned 是各阶段已完成帧数。done 事件在全部帧处理完并写好报告后发出。

### 实时画面

渲染画面先显示当前视角的低分辨率光追预览，再更新为正式渲染的缩略图。扫码画面来自送入 WASM 的同一张灰度图。两边各自标注帧号，流水处理时常相差一帧。每次单槽读出非空、无多码冲突且有定位坐标时，立即把绿点画在识别器给出的码中心。绿点只代表读到码，错码和错槽以最终报告为准。

events.jsonl 中 renderPreviewFrame 和 scanPreviewFrame 从 1 开始，分别对应 renderPreview 和 scanPreview 文件。scanHits 是该帧绿点数，scanPoints 保留原图像素坐标。live 目录按每次运行分开保存扫码预览，重新回放不会覆盖旧的绿点图。

## 命令行

~~~powershell
# 生成三帧并识别
uv run run.py 试拍01 --seed 42 --frames 3 --samples 4 --height 4000

# 复用已有图集，更新 report.json 和预览
uv run run.py 试拍01 --replay

# 新建默认 9 个视角、3000 × 4000、每像素 8 次采样的图集
uv run run.py 试拍02 --seed 2026
~~~

## 取景与真值

使用交付目录中的 12P_V1 整板 STL、layout.json 和 12B 公开样张文本。四角为 V1 格式的 DEMO12 定位码。新版每个设备码面含白边为 17 mm 正方形，黑区与单侧白边沿用 10:2 比例。码面法线在朝上的半球随机取样。码面四角均在槽底上方 0 至 20 mm 之间，向下投影落在圆角槽内，以垂直侧面连接槽底。几何可见性与解码结果分别记录，不因漏读重抽姿态。

每轮随机取光源位置，灯能量从 240 至 24000 对数均匀采样，环境亮度随灯能量同比变化。每帧真值保存光源、机位、码面四角和槽底坐标。

命令行默认使用 --sampling stratified。每组连续六帧覆盖全部六个 5° 区间，每半组三帧在 0° 至 10°、10° 至 20°、20° 至 30° 各取一帧，组内顺序随机。方位角和取景比例独立抽取。两轮联测时，传入同一批次种子、相同帧数和从零开始的连续轮号。例如以下两轮共拍六帧。

```powershell
uv run run.py 联测01 --seed 101 --frames 3 --batch-seed 280 --round-index 0
uv run run.py 联测02 --seed 102 --frames 3 --batch-seed 280 --round-index 1
```

复现界面机位时，从 stats.json 的 metadata 中读取每帧记录的 seed、batch_seed、round_index 和 sampling，并使用原帧数。旧版固定机位使用 --sampling fixed，从正上方开始，倾角按平方根增至 30°，方位角每步转约 137.5°。固定模式拍三帧时，天顶角分别约为 0°、21.2°、30°。
两种模式均采用 24 mm 全画幅等效焦距，按对角线换算像素焦距 24 × hypot(宽, 高) / hypot(36, 24)。通过移动机位改变大小。fill 取托盘 STL 顶点投影宽度占画幅宽度、投影高度占画幅高度两者中的较大值。固定模式正俯视为 95%，随后循环使用 95%、72.5%、50% 三档，末帧为 50%。输出为 3:4 竖幅，预览图仅用于浏览。

## 复测

命令行新图集用新目录，保持旧图集不变。固定回归应保留 config.json、编号 PNG 和同名 JSON。跨 Blender 版本和设备重新渲染可能有差异。回放用 Pillow 将原尺寸 PNG 转成 8 位灰度，调用 Android 当前 domain/scan.js 的 createReader.scanLive 与 assets/pair-simd.wasm，传入真实像素焦距。每帧独立定位，不借用前帧或真值。仅用真值判分。报告记录清单版本、WASM 和灰度图 SHA-256。

每帧计网关和 12 个设备。correct 为本槽正确，miss 为空读（整板定位失败计 13 漏），wrongSlot 为读到其他槽的已知码，wrongCode 为读到真值集外的码，multiple 为多码冲突，单独计数。located 统计 rc 等于 1 的帧。ms 包含单线程识别和定位，包含首帧运行开销，排除渲染、PNG 读取、灰度转换和模块初始化。桌面 Node 耗时仅供同机对照。
