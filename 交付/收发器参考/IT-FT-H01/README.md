# IT-FT-H01

钢尺照片重建，机身 115 × 122 × 32 mm，外伸件估算。底面中心为原点，+X 导轨卡扣，+Y 天线座，+Z 顶盖。STEP 用 mm，GLB 用 m。

Python 3.12 + cadquery-ocp-novtk，`H01_MESHES` 指向临时目录。Blender 4.5。

```sh
python h01.py
blender -b --factory-startup -P render.py
```
