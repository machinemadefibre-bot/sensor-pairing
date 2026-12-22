# 光追托盘

用合成图像评估 Android 整盘识别。入口 `run.py` 按托盘布局和样码生成场景，调用 `scene.py` 渲染，再由 `replay.mjs` 运行识别内核，将逐槽结果和耗时写入 `report.json`。

从工程根目录生成识别模块和整板模型。使用 Zig 0.13.0、Python 3.12、uv、Node.js 24 和 Blender 4.5（可用 `BLENDER` 指定路径）。

```powershell
New-Item -ItemType Directory -Force Android/assets | Out-Null
python Android/wasm.py
python -m pip install -r ./交付/托盘/设计源/requirements.txt
python ./交付/托盘/设计源/build.py
Set-Location ./测试工具/光追托盘
uv run run.py 试拍01 --seed 42 --frames 3 --samples 4 --height 4000
uv run run.py 试拍01 --replay
```

- `run.py` 读取 `交付/托盘/layout.json`、`Android/uni-x/src/domain/defaults.json` 的 `t_mold_spec[0]` 和 `交付/制码工具/样张/12B.txt`。尺寸变更后重建 `交付/托盘/01 打印件/12P_V1.stl`，用新目录重新渲染。
- 比较算法时保留原 `report.json`，重编 `Android/assets/pair-simd.wasm`后回放同一图集，核对帧哈希、模块哈希、逐槽结果和耗时。
- 批量运行用 `启动测试.cmd`，查看历史用 `统计曲线.cmd`。成功轮次保存 `stats.json` 后清理临时图片。需保留原图时用上面的命令行。
