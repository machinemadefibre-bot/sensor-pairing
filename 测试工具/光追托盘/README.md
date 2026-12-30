# 光追托盘

用 Blender 渲染带样码的托盘，按槽位比较 Android 识别结果和场景中的原码。

- [run.py](run.py) 读取[盘面尺寸](../../交付/托盘/layout.json)、[模具配置](../../Android/uni-x/src/domain/defaults.json)中的 `t_mold_spec[0]` 和 [12B 清单](../../交付/制码工具/样张/12B-贴纸.tsv)，生成相机视角和场景配置。四角取[项目索引](../../交付/项目制码数据/项目索引.csv)首行柜型，按 V3 编码，模拟 20 mm 码面和每边 3 mm 白边，不含纸面文字。
- [scene.py](scene.py) 加载 `交付/托盘/01 打印件/12P_V1.stl`，12 个传感器按随机角度投影到槽底。按清单上的外形模拟含白边的贴纸，卡扣用 10 mm，其余用 14 mm。用 `BLENDER` 指定 Blender 可执行文件。
- [replay.mjs](replay.mjs) 将灰度帧送入 `Android/assets/pair-simd.wasm`，写入 `report.json`。逐槽分类为正确、漏读、错码、错槽或多码，逐帧记录定位结果和耗时。

## 生成与回放

在仓库根目录用 PowerShell 7、Python 3.12、Zig 0.13.0、uv、Node.js 24 和 Blender 4.5 执行。

```powershell
python ./Android/wasm.py
python -m pip install -r ./交付/托盘/设计源/requirements.txt
python ./交付/托盘/设计源/build.py
Set-Location ./测试工具/光追托盘
uv run run.py 试拍01 --seed 42 --frames 3 --samples 4 --height 4000
```

比较识别算法时先保留本轮 `report.json`，重编 WASM 后运行 `uv run run.py 试拍01 --replay`，按 `graySha256` 对齐输入，用 `wasmSha256` 区分内核。盘面尺寸改变后重建 STL，换目录渲染。

[启动测试.cmd](启动测试.cmd) 批量执行，成功轮次保留 `stats.json` 并清理临时图片。[统计曲线.cmd](统计曲线.cmd) 读取历史统计。
