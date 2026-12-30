# 双面托盘装盘示例

正面装盘.glb 和背面装盘.glb 共用同一件 460 × 512 × 18 mm 的双面 EVA 模型，分别展示两次独立摆放。GLB 单位为米。提手朝下，换面前取出当前面的传感器，沿竖向中轴翻面。

- FRONT16 正面 4 列 × 4 排。A、B、C、N 依次对应三相和环境点。螺母、直垫片、L 型垫片、卡扣、套环的槽底高 10 mm。L 型垫片的耳部朝盘外。N2、N3 卡扣以外壳大面着底、双钩朝上，钩间通道朝盘心。
- BACK24 背面 8 列 × 3 排。四角短码识别方向，槽位按行独立编号，柔性标签不分相别。F01 到 F24 依次放置 16 × 108 × 1.5 mm 柔性标签，长边竖放，码在下端。槽底高 17 mm，平底每侧预留 0.5 mm。

卡扣用 10 mm 方贴、7 mm 码区，双钩间距按图估计，试制时复核钩距。其他设备用 14 mm 方贴、10 mm 码区。套环内径 42.4 mm，按图片比例估计外径 80 mm。螺母和两款垫片按照片制作代表外形，垫片耳孔取 10 mm。

本目录 FRONT16.tsv 和 BACK24.tsv 为满盘演示。正面保留项目样例 8 件。背面 F01 至 F07 按 1202-BACK24.tsv 顺序放置 AC2026002001 至 AC2026002007，F08 至 F24 为独立演示编号。单体 GLB 与独立近景保留各自的示例牌号。

## 重建

设置 TRAY_CACHE 为可写缓存目录。用安装有 NumPy、PyMuPDF 和 zxing-cpp 的 Python 执行 pack_labels.py，再用 Blender 4.5 依次执行以下命令。FRONT16_CODES、BACK24_CODES 可分别指定制码工具的 TSV 清单，空位填单独一行减号。

    blender -b --factory-startup -P render.py
    blender -b --factory-startup -P render.py -- --back
