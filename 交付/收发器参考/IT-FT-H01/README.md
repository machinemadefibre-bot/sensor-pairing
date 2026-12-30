# IT-FT-H01

带色 STEP 与 GLB 按钢尺照片重建，机身 115 × 122 × 32 mm。外伸件按照片比例估计。以外壳底面中心为原点，X 指向导轨卡扣，Y 指向天线座，Z 指向顶盖。STEP 单位毫米，GLB 单位米。

使用 Python 3.12 和 cadquery-ocp-novtk，设置环境变量 H01_MESHES 为临时目录，运行 python h01.py，再用 Blender 4.5 运行 blender -b --factory-startup -P render.py。
