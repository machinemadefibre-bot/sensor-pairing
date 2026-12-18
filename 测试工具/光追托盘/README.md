# 光追托盘

在仓库根目录打开 PowerShell。先按[构建说明](../../README.md)准备 Zig 0.13.0、Python 3.12 及托盘设计依赖。工具使用仓库里的托盘尺寸和 12B 试用码文。整板 STL 和识别核心需在本地生成。

~~~powershell
New-Item -ItemType Directory -Force Android/assets | Out-Null
python Android/wasm.py
python './交付/托盘/设计源/build.py'
Set-Location './测试工具/光追托盘'
~~~

需要 uv、Node.js 24 和 Blender 4.5。uv 首次执行会安装脚本声明的 Pillow 和 qrcode。Blender 从 BLENDER 环境变量、PATH 或 Windows 默认安装目录查找，也可传 --blender 指定可执行文件。

~~~powershell
# 生成三帧并识别
uv run run.py 试拍01 --seed 42 --frames 3 --samples 4 --height 4000

# 复用已有图集，更新 report.json 和预览
uv run run.py 试拍01 --replay

# 新建默认 9 个视角、3000 × 4000、每像素 8 次采样的图集
uv run run.py 试拍02 --seed 2026
~~~

图集包含本地文件路径和生成图像，仅留在本机。测试工具独立运行，不打入 Android 安装包。

## 取景与真值

使用交付目录中的 12P_V1 整板 STL、layout.json 和 12B 公开样张文本。四角为 V1 格式的 DEMO12 定位码。贴纸黑白区域和白边按毫米尺寸生成。每个多面体随机选面贴码，刚体落稳后检查槽位与正上方可见性。垂直射线检查贴纸 9 × 9 个采样点，另外从板中心正上方近、远机位检查四角和朝向。失败的零件重新投放。每帧同名 JSON 保存槽号、码文、贴面、重投次数 redrops、位姿、贴纸角点和相机参数。检测只涉及几何可见性。掠角时码面可能压缩，斜拍也可能被挡。解码失败不会触发重投。

同一组固定零件，从正上方开始，倾角按平方根增至 30°，方位角每步转约 137.5°。采用 24 mm 全画幅等效焦距，按对角线换算像素焦距 24 × hypot(宽, 高) / hypot(36, 24)。通过移动机位改变大小。fill 取托盘 STL 顶点投影宽度占画幅宽度、投影高度占画幅高度两者中的较大值。正俯视为 95%，随后循环使用 95%、72.5%、50% 三档，末帧为 50%。输出为 3:4 竖幅，预览图仅用于浏览。

## 复测

新图集用新目录，保持旧图集不变。固定回归应保留 config.json、编号 PNG 和同名 JSON。跨 Blender 版本和设备重新渲染可能有差异。回放用 Pillow 将原尺寸 PNG 转成 8 位灰度，调用 Android 当前 domain/scan.js 的 createReader.scanLive 与 assets/pair-simd.wasm，传入真实像素焦距。每帧独立定位，不借用前帧或真值。仅用真值判分。报告记录清单版本、WASM 和灰度图 SHA-256。

每帧计网关和 12 个设备。correct 为本槽正确，miss 为空读（整板定位失败计 13 漏），wrongSlot 为读到其他槽的已知码，wrongCode 为读到真值集外的码，multiple 为多码冲突，单独计数。located 统计 rc 等于 1 的帧。ms 包含单线程识别和定位，包含首帧运行开销，排除渲染、PNG 读取、灰度转换和模块初始化。桌面 Node 耗时仅供同机对照。
