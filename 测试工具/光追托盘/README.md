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

双击「启动测试.cmd」，在左侧输入随机轮数并开始。每轮独立随机种子，默认三帧、每像素四次采样。界面显示投放进度、渲染画面和当前识别结果。全部轮次结束后自动统计，可从「统计曲线.cmd」重新打开历史批次。

GUI 在「测试结果」下按批次和轮次保存数据。每轮成功后，程序把随机种子、采样方式、相机位置和姿态、焦距、光照、码面世界坐标、真值、逐槽结果、识别耗时和整轮耗时写入 stats.json。核对写入结果后才清理该轮临时图片和过程日志。未完成、失败或核对不通过的轮次保留原始数据。需要保留原图以便回放时可使用下面的独立命令行入口。

## 角度统计

angles.png、angles-gateway.png 和 angles-all.png 分别展示 12 个传感器、采集器和全部设备。angles.csv 和 angles.json 保存分组统计，observations.csv 每行对应一帧的一个期望槽位。用以下命令可单独复算已有批次，参数为具体批次目录。

```powershell
python angle_stats.py .\测试结果\批次目录
```

- 摆放角 pose 为码面外法线和托盘朝上法线的夹角。拍摄角 view 为相机相对托盘中心的天顶角。入射角 incidence 为码面外法线与码中心指向相机的向量之间的夹角，超过 90° 表示相机在码面背侧。
- 每档 5°，左端包含、右端不含，各轴最大值计入最后一档。joint 交叉统计摆放角与拍摄角。无样本的档位留空。识别率 rate 以百分数表示，分子是码文和槽位都正确的次数，分母为该组有完整真值和结果的期望槽位数。unlocated 为定位失败涉及的槽位数，已计入 miss。
- 同一灰度图哈希与槽位只计一次。rounds 按不同种子计数，同轮重复拍摄共享零件姿态。缺失和重复情况见 angles.json 的 issues。sampling 记录采样方式，角度来自实际每帧真值。固定机位下角度和距离可能同时变化，分组结果无法单独归因于角度。只展示观测结果，不设识别率阈值。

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

使用交付目录中的 12P_V1 整板 STL、layout.json 和 12B 公开样张文本。四角为 V1 格式的 DEMO12 定位码。贴纸黑白区域和白边按毫米尺寸生成。零件由两个五棱台共用较宽底面组成，共十二个外表面。每个零件随机选面贴码，刚体落稳后检查槽位与正上方可见性。垂直射线检查贴纸 9 × 9 个采样点，另外从板中心正上方近、远机位检查四角和朝向。失败的零件重新投放。每帧同名 JSON 保存槽号、码文、贴面、重投次数 redrops、位姿、贴纸角点和相机参数。检测只涉及几何可见性。掠角时码面可能压缩，斜拍也可能被挡。解码失败不会触发重投。

光源位置和强度由本轮种子随机生成，同名 JSON 的 light 字段记录 position_mm、energy 和 size_mm。相同种子和相同场景版本可重复取样。

同一组固定零件，从正上方开始，倾角按平方根增至 30°，方位角每步转约 137.5°。采用 24 mm 全画幅等效焦距，按对角线换算像素焦距 24 × hypot(宽, 高) / hypot(36, 24)。通过移动机位改变大小。fill 取托盘 STL 顶点投影宽度占画幅宽度、投影高度占画幅高度两者中的较大值。正俯视为 95%，随后循环使用 95%、72.5%、50% 三档，末帧为 50%。输出为 3:4 竖幅，预览图仅用于浏览。

## 复测

新图集用新目录，保持旧图集不变。固定回归应保留 config.json、编号 PNG 和同名 JSON。跨 Blender 版本和设备重新渲染可能有差异。回放用 Pillow 将原尺寸 PNG 转成 8 位灰度，调用 Android 当前 domain/scan.js 的 createReader.scanLive 与 assets/pair-simd.wasm，传入真实像素焦距。每帧独立定位，不借用前帧或真值。仅用真值判分。报告记录清单版本、WASM 和灰度图 SHA-256。

每帧计网关和 12 个设备。correct 为本槽正确，miss 为空读（整板定位失败计 13 漏），wrongSlot 为读到其他槽的已知码，wrongCode 为读到真值集外的码，multiple 为多码冲突，单独计数。located 统计 rc 等于 1 的帧。ms 包含单线程识别和定位，包含首帧运行开销，排除渲染、PNG 读取、灰度转换和模块初始化。桌面 Node 耗时仅供同机对照。
