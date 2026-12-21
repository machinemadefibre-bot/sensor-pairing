# 传感器配对 · Android 工程

**1.7.3（30）**　包名 `net.chint.testsensorpairing`，最低 API 31，目标 API 35。入口为 [Main.java](app/Main.java)。选择点数模板，点 **实时扫码**。先按角标定位，然后移动手机分区读取设备。右下角的托盘小图显示本盘累计进度。全部所需测点通过核验后自动保存。点 **核验** 可保留当前结果，稍后补扫。

[构建及验证说明](../README.md) · [操作说明](../交付/传感器配对使用说明.md)

从 1.7.3 起，[AndroidManifest.xml](AndroidManifest.xml) 的 `.Main` 对应 `net.chint.testsensorpairing.Main`。开发调试时可用 `adb shell am start -n net.chint.testsensorpairing/.Main` 启动。安卓为新包分配独立的私有目录，旧版可与新版共存。旧台账和照片不会自动迁移。

## 模块与数据流

```text
Android 相机、相册、系统文件选择器
             ↓
uni-app x Web 页面  →  station.uts  →  domain/catalog.js
                       ↓    ↑               ↑
      platform/web.js（本地宿主）       离线配置表
          ↓                ↓                 ↑
  Web Worker 或页面线程    storage/index.js → SQLite WASM
          ↓                ↓                 ↓
  domain/scan.js          私有文件桥      contracts/ports.js
          ↓                ↓                 ↓
  C11 识别核心（两种构建） pairing.sqlite    XLSX / CSV / JSON
```

| 职责 | 修改入口 |
|---|---|
| 页面和状态 | [index.uvue](uni-x/src/pages/pair/index.uvue)、[station.uts](uni-x/src/pages/pair/station.uts)。首页按项目、配电室和柜号联动选柜，下方选择点数。HBuilderX 5.39 使用 uni-app x Web 目标编译，Android WebView 在本地加载。 |
| 识别 | [scan.js](uni-x/src/domain/scan.js) 将取景灰度平面直接传给 WASM，相册路径每批送入至多 128 行 RGBA。[pixels.h](engine/pixels.h) 处理灰度、滤波和双线性采样，[grid.h](engine/grid.h) 补读模糊二维码的码元，[vision.c](engine/vision.c) 编排角标、多尺度分槽和单码复核。[model.c](engine/model.c) 解析原码并核验设备类型，[binding.c](engine/binding.c) 决定分盘映射、冲突及接受条件。 |
| 配置 | [默认值](uni-x/src/domain/defaults.json) 提供标准 12 槽几何和首次建库配置。[catalog.js](uni-x/src/domain/catalog.js) 将点位与码制规则编译为当前可用的模板。活动草稿首次接收整盘结果后固定修订号。 |
| 台账 | [数据存储](数据存储.md) 记录方案六表和日志、建库、差量页校验与恢复。台账只从 `pairing.sqlite` 读取，首次建库使用初始状态和内置配置。JS 状态用于本次编辑。照片仍保留私有文件引用。 |
| 导入导出 | [contracts/catalog.js](uni-x/src/contracts/catalog.js) 验证结构，[contracts/ports.js](uni-x/src/contracts/ports.js) 投影已锁定记录并预留适配器，[sheets.js](uni-x/src/contracts/sheets.js) 生成工作表，[export.js](uni-x/src/platform/export.js) 调用宿主保存。 |
| Android 宿主 | [Main.java](app/Main.java)、[LiveCamera.java](app/LiveCamera.java)、[CodeTrack.java](app/CodeTrack.java)、[DatabaseFile.java](app/DatabaseFile.java) 与 [DatabaseImage.java](app/DatabaseImage.java)。仅使用相机权限。页面从本地资源读取，运行时没有服务器依赖。 |

识别复用了 [quirc](https://github.com/dlbeer/quirc) 和 [jsmn](https://github.com/zserge/jsmn)，许可见 [licenses.txt](assets/licenses.txt)。存储采用 [sql.js](https://github.com/sql-js/sql.js) 1.17.0，JS 加载器、WASM 与 [MIT 许可](uni-x/src/static/sql-LICENSE.txt) 随包提供。验证驱动、基准数据与签名文件均不在 APK 中。

## 选柜与取景

[projects.json](uni-x/src/domain/projects.json) 为首页提供东厂区和西厂区共 8 面柜的只读备选项。新库仅把首个项目、配电室和电压等级填入空白草稿。已有 SQLite 台账启动时沿用已保存位置。相同项目、配电室、柜号下已有的草稿、台账和清单优先。待配清单从 [东厂区](../交付/项目清单/东厂区.csv) 或 [西厂区](../交付/项目清单/西厂区.csv) 导入对应项目，原清单项保持不变。

[LiveCamera.java](app/LiveCamera.java) 在原生视图中打开相机并以 `SurfaceView` 显示预览。优先选择后摄，根据整盘或单码的目标比例选择可用预览尺寸，将 NV21 缓冲交给相机线程。WebView 的本地资源桥只公开当前帧的亮度平面。相册导入仍通过系统文件选择器读取。

1. [station.uts](uni-x/src/pages/pair/station.uts) 中的 `shoot` 记录项目、配电室、柜号、模板、目标与盘次，再用 `Host.capture(one, tag, slots)` 请求取景。`one` 标识单码模式，`slots` 按本盘物理槽位标记启用位置。实时扫码只在当前取景会话有效时处理结果。
2. [Main.java](app/Main.java) 通知页面 `liveFrame(tag, id, width, height, matches, focal, motion)`。[web.js](uni-x/src/platform/web.js) 从本机路径 `/live/<id>` 获取灰度数据。`focal` 为 Camera1 水平视场角和原始预览宽度换算的像素焦距，未知时传 0。`matches` 中的每个 `[slot, x, y]` 均来自 [CodeTrack.java](app/CodeTrack.java) 对本帧实际图案的连续匹配。角标 TL、TR、BR、BL 用 −1 至 −4，设备用逻辑点位索引，GW 为 0。`motion` 单独携带帧间旋转信息，缺失时为 `null`。
3. 带号角标和旧版无号标准角标初定位都至少实读三个不同方位。旧版无号角标需要先选柜。定位成功后，[tray.js](uni-x/src/domain/tray.js) 中的 `liveTray` 按本次取景、柜体、盘次和点位累积有效原码，用盘面毫米坐标保存实测位置。暂时看不见的点仍可随画面投影显示。同槽出现多码，或已读点随后读到不同原码，均保留为冲突，交由核验处理。
4. 仍有缺槽时，`ready` 允许点 **核验**。当本盘所需点位都有效且已确认盘次，`done` 直接采纳当前累计快照。手动核验和单码补扫仍检查新的预览帧，单码还须连续两次得到相同目标与原码。宿主按令牌与帧号返回接收的 JPEG，页面取出同一编号的累计结果。仅保存这一帧，取景期间所有画面不会拼成合成图。
5. `advance` 检查完整性、柜号和寄存器地址。首盘通过后自动进入第二盘取景。相册导入可继续选择第二张图。多盘共用物理槽，第二盘按逻辑位置 A5 至 C6 接续，GW 只取第一盘。全部通过即写入点表。更正时在副本上处理，完整结果提交前保留上一次的记录。

切换、退出、重扫和失败原图的处理由 [recovery.js](uni-x/src/domain/recovery.js) 配合宿主令牌与点位快照完成。已配对柜在台账中独立保留。扫码结果和装柜进度各自存储，新配对不自动增加安装进度。

实时结果通过 `Host.liveResult(tag, id, JSON.stringify(points), action, caption, scanned)` 返回原生相机。`caption` 显示已判定的柜号或当前异常，`scanned` 更新托盘小图。定位结果的 `cabinet_id()` 返回去除角位前缀的完整身份，`cabinet_version()` 返回角标协议版本。角标位掩码的低四位依次为 TL、TR、BR、BL。

### 陀螺仪辅助识别和绿点随动

[Gyro.java](app/Gyro.java) 按相机预览回调到达的时间对齐三轴角速度。连续采样覆盖前后两帧时，结合相机朝向和像素焦距，将相对旋转转换为原始图像坐标的 3×3 矩阵。[LiveCamera.java](app/LiveCamera.java) 传入 `{from, matrix}`。页面仅在 `from` 与上一有效分析帧编号相符时使用这个矩阵。缺少传感器或焦距、采样中断或画面失去跟踪时，继续按图像识别。

[motion.h](engine/motion.h) 结合前帧托盘投影和这次旋转，估计角标及已知唯一设备码在当前帧的搜索区域。[assist.h](engine/assist.h) 也据此调整整盘和单码的局部补读位置。识别器仍需在当前图像中读取标签并核验。预测坐标不会成为实测匹配点，也不会直接点亮进度或写入台账。陀螺仪不能单独测出手机平移。

取景绿点在两次视觉更新之间最多外推 100 毫秒，到期保持最后显示位置，直至新视觉帧纠偏或清空。只要角速度采样连续，识别用的两帧间隔可以超过这个显示时限。

### 取景进度小图

整盘取景时，[LiveCamera.java](app/LiveCamera.java) 在底部黑边右侧绘制四角、采集器和三列四排的托盘小图。单码取景不绘制。`slots` 和 `scanned` 的第 0 位对应 GW，第 1 至 12 位按 A1、B1、C1 至 A4、B4、C4 排列。第二盘按实际摆放的第一排或前两排显示。`scanned` 的第 13 至 16 位依次对应 TL、TR、BR、BL。传入 −1 表示不更新。

初次定位前，角标方块只反映当前画面。定位后按本盘累计有效读数上色。绿色代表已读，浅色轮廓代表待扫，深灰代表未启用。画面失去跟踪时，实时绿点可以暂时消失，小图仍保留累计进度。发生同槽冲突时移除该槽的绿色。小图只显示进度，不参与槽位判定，也不生成定位点。

## 角标离开画面后如何续扫

每次初定位通过后，[scan.js](uni-x/src/domain/scan.js) 将先前有效设备中可唯一确定的原码传给 `slot_hint`，用 `slot_match` 获取当前帧重新解出的中心。相同原码出现在多个槽时，不能仅凭码文定位，仍可使用原生层连续核对过的图案。历史投影可辅助显示和搜索，只有实测位置参与新点匹配。

角标不足时，`continueTray` 以当前重新读到的码和原生匹配点估计画面平移、旋转与缩放，保留已有透视关系。至少三个分布足够分散的非共线点、过半数匹配一致、可见角标一致且无同分歧义后，才尝试 `slot_resume`。只有通过几何复核才继续读槽。相同布局和相同设备出现在另一块盘时，若画面中没有可辨别的柜号，无法单靠设备码区分实物。

短暂遮挡时，`track` 暂停新增读数。只要连续匹配还能跟上，已亮的点随托盘移动。完全失去跟踪时撤下定位提示，等待角标重新入镜。取景取消后清除本次临时结果，保留已接受的草稿和原记录。相册仍按单张图片处理。

## 同号设备与换盘

从 1.5.1 起，同一设备编号可出现在同柜的多个点位、不同柜及不同项目。网关编号也可复用。业务规则按当前逻辑点核验设备码，点表按柜和点位保存，不按设备编号合并。单槽出现多个标签、设备类型不符、柜号或角标不一致等情况仍需处理。

15 点和 18 点的实时第二盘将每个有效物理槽与第一盘同位置的原码比较。任一可比位置的完整原码变化，就清除换盘前的候选读数，按第二盘重新累计。例如相同编号从 S1 换到 S2 时原码已变。漏读和同槽多码不作为换盘证据。没有可确认的变化时，`liveTray` 返回 `swap`，原生相机显示「已换盘」。实际换好盘后点一次，画面仍须通过位置复核。相册主动选择第二盘及单槽补扫不需要此步骤。

## 柜号与角标协议

- [协议解析](uni-x/src/domain/catalog.js) 将 `V1:TL:AH01` 拆为角位和柜号。需要附加原文时使用 `V2:TL:4:AH01room=01`。4 是柜号的 UTF-8 字节数，剩余字节组成扩展原文。V1、V2 表示载荷格式，与二维码的符号版本无关。
- 在 `connect` 的第四参数传入 `adapters.readCabinet` 即可替换[默认解析器](uni-x/src/contracts/catalog.js)。V1 调用 `readCabinet("AH01")`，V2 调用 `readCabinet("room=01", {version:2, cabinet:"AH01"})`。同步返回 `{cabinet, project, room}`，其中项目和配电室可选。V2 的返回柜号须与编码的短柜号相同。默认不解析扩展原文中的项目或配电室。
- 柜号为空时按完整目录匹配。按项目、配电室和柜号去重后，唯一候选可直接选中，重名时由用户指定。选柜不会替用户选择点数模板。用 AH01 样图 试读时选 12B。独立的裸柜门码仍可在当前配电室录入新柜号。
- 单扫带号角标后，应用保留角标版本和完整身份。另一角、第一盘、第二盘和重扫均需匹配，包含扩展原文。未接收整盘时可明确重选柜体或扫描裸柜号以解除原绑定。详见[离线台账](数据存储.md)。

## 角标与多码复核

[volume.h](engine/volume.h) 以角标平面为基准，把每个槽的矩形沿法线向上下各延伸 10 毫米。通过码中心的相机视线必须在同一高度同时落入槽的横向与纵向范围，且不能同时穿过另一槽。这个模型判断码中心可能属于哪个槽，不测量设备高度。相册或取景缺少有效焦距时，利用投影矩阵中两根坐标轴的等长与正交关系估算焦距。无法建立空间模型时沿用平面判断。

`slot_volume()` 返回 55 个双精度数的起始地址。前 3 个是原图宽、高、像素焦距，后面是采集器和 12 个槽各自的中心横纵坐标及宽高，单位为毫米。整盘和各分槽 Worker 使用同一份几何参数。扩大搜索窗口和复核弱码会增加单线程耗时，当前策略优先保证槽位准确。

[vision.c](engine/vision.c) 在小画面中读到的角标少于三个时，若采样缓冲区允许，按两倍宽高补读并将结果映回原图。全帧扫描中，同一分辨率、同一滤镜对相同原始像素只处理一次。每张设备码按自身四个顶点计算投影中心，供整盘匹配和槽内复核使用。码面可以各自倾斜。严重遮挡、反光或码元过小时，仍可能需要换角度或单槽补扫。

[tray.h](engine/tray.h) 按实际解出的角位和码面顶点校正。四角均正向贴合，任意三个或四个不同角位通过身份、方向和几何校验后可定位。低像素画面可利用已解码标签的寻像框方向寻找其他角位，在原图上重新采样并解码。初定位只读到两个角时不能用预测坐标补足。旧通用 `MOLD|12P_V1|TL` 一组从 1.6.0 起也支持三角初定位。混柜、异版、身份不一致或几何冲突时不采纳整盘。

1.5.3 统一了[候选恢复](engine/recover.h)和[解码](engine/vision.c)使用的三个寻像框顺序。先由已识别角位的中心确定托盘朝向，只有三个角时用仿射变换初始化，再结合各贴纸的局部转角拟合透视变换。位置、尺寸和镜像检查保留。手机倒转 180° 时，托盘角位和逻辑槽号仍由盘面决定。角标定位通过后，各槽的设备码仍需单独解码并核验。

定位在原图重叠分区和整图进行多尺度检测。两档整图阈值共享一次取样和 3 × 3 二项低通滤波，各自重新检测。若原始二维码网格无法解码，先用同一码的三个寻像框中心重新校正。仍不能解码时，从灰度图逐码元取样，用附近码元的亮度范围判别深浅，局部明暗不足时参考当前整枚二维码。[recover.h](engine/recover.h) 还能根据寻像图形、时序图形及校正图形进一步估计网格，在码元尺度上重新采样。恢复结果仍须经 quirc 解码。角标须经过完整解码、唯一性和几何校验。同一轮出现重复角标，或不同轮的同名角标位置冲突时，都停止定位。

每个启用槽均使用 8、16、12 像素/毫米的原图校正采样，配合局部阈值和两档反锐化。角标、分槽与补扫还会使用不带固定偏置的局部均值，再查同一画面上对比度很低的二维码。读出单码后继续查找同槽其他标签，出现冲突即阻断。识别效果、实际耗时与验证范围见[开发验证](../README.md#开发验证)。

1.5.2 在分槽时保留原始读数。小码随取景方向改变后，校正采样点可能落在不同位置。未读到码时，[vision.c](engine/vision.c) 先从原图四邻域增强边缘，再尝试沿两轴平移半个采样间距。归属判定会把偏移换算回原坐标。[slots.h](engine/slots.h) 为分槽裁图额外保留一圈源像素。检测到额外寻像图形时，即使已有读数，12 像素/毫米一档仍会复查细节，防止遗漏同槽冲突。

## 小码、反色和跨帧补读

[hybrid.h](engine/hybrid.h) 参考 ZXing HybridBinarizer 的分块阈值算法。识别核心对亮底深码和深底亮码分别尝试解码，并复核同一位置是否出现不同标签。[candidate.h](engine/candidate.h) 和 [enhance.h](engine/enhance.h) 管理候选区域和增强处理。微信官方 WeChat QRCode 的 SSD 检测和 SR 超分模型采用原始权重，由 [wechat_detector.h](engine/wechat_detector.h) 和 [wechat_sr.h](engine/wechat_sr.h) 以纯 C 执行。SSD 提供位置，SR 提供增强像素，二维码原文须由解码器读出并通过业务校验。

实时取景借鉴 ML Kit 提供潜在条码位置的做法。若当前帧既没有解出原文，也未发现冲突，[assist.h](engine/assist.h) 的 `potential()` 可返回未解码候选的中心与半径。整盘由 [tray.js](uni-x/src/domain/tray.js) 把候选转换到盘面毫米坐标，单扫由 [web.js](uni-x/src/platform/web.js) 保留像素位置。下一帧仍先完整扫描。只有未读出且没有冲突时，`retry_region()` 才能用这次提示对当前帧局部补读。候选不点亮进度、不参与定位、不写入配对记录。取消取景、失去定位或换盘时不沿用旧提示。

APK 不包含微信 SDK、OpenCV 运行库、ZXing SDK 或 Google ML Kit SDK。两个识别内核各自内嵌所需权重，许可及修改说明统一收录在 [licenses.txt](assets/licenses.txt)。从 [原模型重建权重](models/wechat/模型移植与复核.md) 时，在 `Android/models/wechat` 运行 `python weights.py` 即可。原始 Caffe 文件、转换脚本和复核工具均不会打入 APK。

## 线程调度与回退

[scan.worker.js](uni-x/src/platform/scan.worker.js) 对每张相册图片或每帧实时输入独立定位。[slots.js](uni-x/src/platform/slots.js) 在读图期间预热辅助线程。识别线程总数取 8、启用槽位数和 WebView 报告的逻辑处理器数三者的最小值，包含原扫描 Worker。未报告处理器数时按 2 估算。单码补扫和柜门码沿用单个扫描 Worker。

定位成功后，较大的槽优先分配，空闲线程继续接手等待中的槽。每个槽的多轮检测由同一线程完成。辅助线程只接收 [slots.h](engine/slots.h) 算出的灰度矩形、原投影矩阵及槽位参数，在[独立 WASM 实例](uni-x/src/platform/slots.worker.js)中读取。范围无法安全确定或需传整图时由原扫描 Worker 负责。结果按输入顺序合并，全部收齐后再校验扫码任务和更新草稿。

辅助线程启动失败、消息传输失败或回包无效时，原扫描 Worker 接手未完成的槽。整批异常时回到原图顺序读取。缺少离屏画布时，页面按请求传递至多 128 行像素给后台识别。无法启动 Worker 时，页面在像素分批、定位轮次、单码轮次和完整槽之间让出事件循环。单次 C 调用期间仍可能出现短暂停顿。

## 内核构建与替换

[wasm.py](wasm.py) 将同一套 C11 代码编译为两个 WASI reactor。标量版 `pair.wasm` 保留原文件名，`pair-simd.wasm` 启用 SIMD128。两版均关闭快速浮点和乘加融合，共用导出函数及 WASI 的 `random_get`。[web.js](uni-x/src/platform/web.js) 启动时先编译本地 SIMD 模块，加载或编译失败就加载标量模块，成功后将同一个编译结果交给页面和 [Worker](uni-x/src/platform/scan.worker.js)。扫码失败走业务复核，不触发换内核重扫。

灰度批量处理 16 像素，滤波用 16 位列和与 32 位窗口和，透视采样用双精度的两路坐标。余下像素走标量。位运算改动还包括用 64 位字检查连续同色像素，以及直接从比较掩码取二值像素。[quirc 的本地修改](vendor/quirc/identify.c)保留灰度入口，已二值化的图调用 `quirc_end_binary`，省去重复计算全局阈值。工程参考 [ZXing](https://github.com/zxing/zxing) 的局部门限思路，使用本地 C 实现，APK 未引入 Java 或 C++ 版 ZXing。

1.3.1 的定位缩放复用源列和插值权重，透视校正复用每列物理坐标。Otsu 的四路灰度计数合并后沿用原阈值计算。对单个网格试探，当前损失已无法严格改善最佳值时就停止该次评分。每个实例为线性内存栈预留 1 MiB，栈帧复核见[开发验证](../README.md#开发验证)。

替换像素算法通常只改 `pixels.h` 和 `vision.c` 的循环。整套解码库替换还涉及 `resample_grid` 对 quirc 内部网格和寻像框布局的访问、`scan_markers` 与 `read_area` 的检测入口以及编译源清单。每个 WASM 实例使用一套当前照片状态。更改 ABI 时同时核对 `wasm.py` 导出表、`scan.js`、`slots.js`、`slots.worker.js` 和 `station.uts` 调用点。

## 取消与失败重试

实时取景时点“取消”可结束当前会话，丢弃未采纳的预览帧。相册识别期间点“停止识别”或使用系统返回时，[web.js](uni-x/src/platform/web.js) 中止读图或终止扫描 Worker。页面回退路径在下一次让出时检查取消状态。未完成的批次不会写入点表，已保存的原图保留在“未识别照片”中，可另存或重新识别。若系统未派发成功或失败消息，用户仍可用同样的操作终止等待。

[recovery.js](uni-x/src/domain/recovery.js) 对角标结果、扫码上下文和照片引用做集中处理。接收整盘照片时，先把任务和私有文件名写入 SQLite 的 local_session。识别成功时，移除未识别项并在同一事务更新草稿。持久化成功后再释放无引用的临时图片。旧版已锁定的照片、点表和历史修订无须转换。未识别照片可通过系统选择器逐张原样另存。应用不会主动将现场照片写入图库。

当前版本会校验原扫码任务、项目、配电室、柜号、模板修订、盘次、原图及目标槽位状态。补扫重试只比较该槽位和对应配置。台账回写失败时，在本地 WebView 暂存私有文件名和任务令牌，下一次成功写入 SQLite 后删除暂存项。设备若无可用空间，当前页面仍可另存原图。

**从 1.2.2 升级**时，首次整盘失败、当前草稿没有成功照片和读码结果，回到同一项目、配电室、柜号、模板及盘次可直接重试。旧版补扫和已存在结果的重拍缺少目标快照，只允许查看、另存和清除。若要重用，先另存，再选择正确的柜和点位，从相册明确选取原图。

## 本机重建

在本目录打开 PowerShell 7。请先安装 Android SDK、Zig 并按说明准备相邻的 [uni-app x 编译工具](../工具链/README.md)。准备 Python 3、Node.js 及 JDK 17，令 `JAVA_HOME` 指向 JDK 根目录。

```powershell
pwsh -NoProfile -File .\build.ps1
Get-FileHash -Algorithm SHA256 ..\交付\传感器配对.apk
```

脚本顺序编译 uni-app x、两套 C/WASM、Java 与 Android 资源，执行 D8、对齐、签名、签名核验和清单检查。默认覆盖同名 APK。可预先设置 `$env:PAIR_APK = "out/rebuilt.apk"` 留存候选。只改核心时可以运行 `python wasm.py`，只改页面时可以单独使用下列命令。

```powershell
pwsh -NoProfile -File ..\工具链\compile.ps1 -InputPath .\uni-x\src -ViteRoot .\uni-x\src -OutputPath .\uni-x\dist\build\h5
```

迁移到其他电脑时，将 `ANDROID_HOME` 设为包含 `platforms/android-35/android.jar` 的 SDK 绝对路径，安装 Build Tools 35.0.0，或用 `BUILD_TOOLS` 指向含 aapt2、D8 和 apksigner 的工具目录。安装 Zig 0.13.0 并加入 PATH，或在 `ZIG` 变量中指定可执行文件。HBuilderX 插件复原方法见上方编译工具说明。

默认签名文件位于当前用户的 `.android/thermopair-v1.p12`，同目录的 `.dpapi` 文件绑定当前 Windows 用户。两个文件均未随交付打包。缺少签名文件时构建脚本会生成一把新密钥。为保证后续覆盖安装，保管好原密钥和口令，重建时沿用该密钥。可用 `PAIR_KEYSTORE` 指定现有 PKCS#12 文件并通过交互提示输入口令。版本升级时同时更新两个 manifest。不同时间重建的资源时间戳可能不同。

## 扩展步骤

1. **添加码制或模板。** 复制[默认配置](../交付/接口与数据规范/catalog-default.example.json)中的所需行，保留 `schema_version` 为字符串 `1.0`。从台账导入，核对数量并确认。相同模板和规则主键替换整行。在独立项目试扫，配对完成后导出核对原文、相别、类型和地址。可先用[一条码制规则](../交付/接口与数据规范/catalog-patch.example.json)演练。
2. **核对物理映射。** 所有点数共用 [12P_V1](../交付/托盘/layout.json)。角标中心、槽中心及宽高均以毫米计，左上为原点。托盘为 260 × 340，列中心 44、130、216，行中心 83、148、213、278。GW 中心为 (130,29)。设备与 GW 的有效码区为 10 × 10，每侧留白 2，成品 14 × 14。带柜号角标有效码区为 20 × 20，居中印在 26 × 26 的正方形内。上方 3 mm 白边内印方位，下方 3 mm 白边内印柜号，文字占用部分静区。旧通用角标仍为 18 × 18，每侧净白 4，成品同为 26 × 26。采样边缘放宽只为读完整码，码中心必须落入标称槽。A1 至 C4 对应 3 列 4 排物理槽。15 点第二盘复用 A1 至 C1，18 点第二盘复用 A1 至 C2，逻辑位置从 A5 继续，GW 取自第一盘。未启用的测点跳过，余下点位保留原编号和地址偏移。
3. **添加协议。** 在 [web.js](uni-x/src/platform/web.js) 的 `connect` 第四参数注入适配器。平台打开数据库后通过 `bridge.ports` 调用。默认没有外部实现，详细输入、应答及错误见[接口与数据规范](../交付/接口与数据规范/接口与数据规范.md)。接口文档、JSON 模式与 OpenAPI 均已给出，HTTP 路径与回执是后续对接草案。厂商下装及远端同步尚未启用。
4. **添加微信宿主。** 可复用 C 核心和配置、存储投影、导出协议。在 station 的条件编译分支提供新的平台连接器，适配 WASM 加载及 `random_get`、图像像素、后台任务、相机、文件、数据库载入与持久化。需要实测微信环境的内存、渲染、样式及文件生命周期。当前交付为安卓离线版。

验证脚本和量化边界见[开发验证](../README.md#开发验证)。
