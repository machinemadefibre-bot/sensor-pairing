# 光追托盘

[run.py](run.py) 将[盘面布局](../../交付/托盘/layout.json)的槽位与 [FRONT16](../../交付/制码工具/样张/FRONT16.tsv)、[BACK24](../../交付/制码工具/样张/BACK24.tsv) 中对应面的清单逐行配对，生成贴图和 `config.json`。

[scene.py](scene.py) 用 Blender 渲染单面。卡扣侧放向盘心倾斜 13.77°，贴纸边长 6.56 mm。背面柔性标签的码中心沿长边偏移 44 mm。改实物尺寸时同时核对贴图尺寸和场景姿态。

## 生成图集

在仓库根目录使用 PowerShell 7、Python 3.12、Zig 0.13.0、uv、Node.js 24 和 Blender 4.5。可用 `BLENDER` 指定可执行文件。

```powershell
python ./Android/wasm.py
python -m pip install -r ./交付/托盘/设计源/requirements.txt
python ./交付/托盘/设计源/build.py
Set-Location ./测试工具/光追托盘
uv run run.py 试拍01 --face front --seed 42 --frames 3 --samples 4
uv run run.py 试拍02 --face back --seed 42 --frames 3 --samples 4
```

每次渲染指定新目录。盘面结构改变后，先用 `build.py` 重建 `交付/托盘/01 打印件/FRONT16_BACK24.stl`。

## 对比识别结果

[replay.mjs](replay.mjs) 使用 Android 的 [receiverMold](../../Android/uni-x/src/domain/pairing.js) 和 `assets/pair-simd.wasm`。输出 `report.json` 中的 `located` 按帧计数，`totals` 按帧内每个槽位计数。读到同帧其他槽的码记为 `wrongSlot`，读到盘外码记为 `wrongCode`。

备份原报告，重编 WASM 后在本目录执行 `uv run run.py 试拍01 --replay`。回放会覆盖报告。用 `graySha256` 对齐输入帧，`wasmSha256` 区分内核。

[批量测试](启动测试.cmd)交替渲染正背面，成功后将统计归档到 `stats.json` 并清理原图。[统计曲线](统计曲线.cmd)读取归档。要重复回放时用上面的单次命令保留图集。
