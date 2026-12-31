# 光追托盘

[run.py](run.py) 读取[双面布局](../../交付/托盘/layout.json)和 [FRONT16](../../交付/制码工具/样张/FRONT16.tsv)、[BACK24](../../交付/制码工具/样张/BACK24.tsv) 设备码。每次只渲染一面。四角分别使用 MF、MB 加方位的四字符码，QR Version 1，H 级纠错，墨区 18 mm，四边各留白 4 mm。

[scene.py](scene.py) 加载双面实体。正面 16 个槽中，卡扣按侧放模型向盘心倾斜约 13.77°，长侧面朝上，贴纸边长 6.56 mm，码区 5.56 mm，每侧留白 0.5 mm。其余正面物体随机投放，背面 24 枚柔性标签的码中心沿长边偏移 44 mm，朝向随机。[replay.mjs](replay.mjs) 读取 Android 盘面定义和正式 SIMD 内核，将定位与逐槽结果写入 `report.json`。光追结果用于仿真比较。

在仓库根目录使用 PowerShell 7、Python 3.12、Zig 0.13.0、uv、Node.js 24 和 Blender 4.5，可用 `BLENDER` 指定路径。

```powershell
python ./Android/wasm.py
python -m pip install -r ./交付/托盘/设计源/requirements.txt
python ./交付/托盘/设计源/build.py
Set-Location ./测试工具/光追托盘
uv run run.py 试拍01 --face front --seed 42 --frames 3 --samples 4 --height 4000
uv run run.py 试拍02 --face back --seed 42 --frames 3 --samples 4 --height 4000
```

比较识别算法时先保留本轮 `report.json`，重编 WASM 后运行 `uv run run.py 试拍01 --replay`，按 `graySha256` 对齐输入，用 `wasmSha256` 区分内核。盘面尺寸改变后重建 STL，换目录渲染。

[启动测试.cmd](启动测试.cmd) 批量执行，成功轮次保留 `stats.json` 并清理临时图片。[统计曲线.cmd](统计曲线.cmd) 读取历史统计。
