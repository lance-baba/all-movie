# 北廊 · 雨后近看

[六个机位与滑动对照](https://lance-baba.github.io/all-movie/understory/) · [第一轮](https://lance-baba.github.io/all-movie/basalt/) · [自审](REVIEW.md) · [开工表](WORKSHEET.md)

沿用[雨停以后 · 北廊](../basalt/)的布景位置、三个原机位、太阳方向、日光强度、空气散射和色调。原参照研究见[第一轮笔记](../basalt/RESEARCH.md)。这轮研究近距离下的植被、材质、磨损和接触。六个机位共用一套三维网格。静态网页展示 CPU 离线渲染的图像。没有用 Blender、生成式图片、模型下载、照片材质或画面贴片。保留独立实验，不改正式核心，不制作动态。

|机位|高清日光|高清阴天|看什么|
|---|---|---|---|
|石阶|[1600 × 800](https://lance-baba.github.io/all-movie/understory/stair.jpg)|[1600 × 800](https://lance-baba.github.io/all-movie/understory/stair-cloud.jpg)|石块前沿、缺角、积水附近的接缝|
|树根|[1600 × 800](https://lance-baba.github.io/all-movie/understory/root.jpg)|[1600 × 800](https://lance-baba.github.io/all-movie/understory/root-cloud.jpg)|树皮到根系的过渡、蕨与藤蔓、潮湿土层|
|浅水|[1600 × 800](https://lance-baba.github.io/all-movie/understory/pool.jpg)|[1600 × 800](https://lance-baba.github.io/all-movie/understory/pool-cloud.jpg)|石头没入水面的位置、池底、树叶、倒影|
|中庭|[2560 × 1280](https://lance-baba.github.io/all-movie/understory/nave.jpg)|—|主图尺度、原有光色|
|侧廊|[1920 × 960](https://lance-baba.github.io/all-movie/understory/aisle.jpg)|—|侧逆光、近柱与树冠明暗关系|
|窗下|[1920 × 960](https://lance-baba.github.io/all-movie/understory/landing.jpg)|—|移动到台阶前观察整体连续性|

## 这次改动的核心

以前先做一个台阶或树干，再给每件物体单独添加细节。这样会出现栽在空气里的草、被一条水线切成两种颜色的石头。现在先建立几何，再从这些几何提取局部高度、缝隙和到水边的距离。植株、苔藓、落叶和表面着色可以查询同一组数据。

1. [relief.h](relief.h) 生成石阶、地面、卵石与平滑法线。台阶踏面用位移网格，通道、局部径流、边缘冲刷与随机裂损改变轮廓。将实体三角形投到 12 × 20 米局部地表，每米 150 格。每次添加树根、碎石等承重几何后更新落点。凹槽与水边的影响范围由高度差和距离估计。
2. [rhizome.h](rhizome.h) 让主根沿原地表分叉、起伏、埋入。[ecology.h](ecology.h) 用群落、距树干的遮阴近似、离水高度与占地半径决定落点和植株类型。[grove.h](grove.h) 给树冠边缘加趋光和垂落偏移。草叶、蕨片沿曲线展开。[moss.h](moss.h) 将苔藓的连续密度记录在承载面上，短绒再以小几何进入遮挡。
3. [bank.h](bank.h) 从叶片多个采样点查找水面或地面支撑，拒绝跨越过大高差的落点。叶片的干湿、卷曲程度、缺损和颜色有差异。[facets.h](facets.h) 对树皮刻槽、矿物孔隙、冲刷与沉积分别计算。水上和水下石材共用着色函数，折射光程另算吸收。[patina.h](patina.h) 按岸线距离减弱细波，并用岸边坡度近似贴边弯曲。
4. [field.h](field.h) 从相同网格烘焙两组六向场。日光继承上一轮的 V08 光照体与天空、反弹分离计算。阴天对无遮挡方向直接采漫射天空，在首次命中处额外采一次余弦加权的天空可见性，保留弱环境近似。阴天着色不叠加原日光光照体，关掉直射太阳、光束与距离雾。两种天气使用相同相机、曝光和表面。[light.h](light.h) 继续追踪反射和折射。
5. [optics.h](optics.h) 定义六个机位。三个特写按所在明暗区域单独测光，同机位跨版本固定。网页上方特写用薄透镜，每像素 25 样本。下方的 24 张控制帧均使用针孔相机，960 × 480，每像素 9 样本。下方可以关闭表面细节，查看剩下的轮廓与遮挡。不要把上方高清特写和下方旧版控制帧当成等条件比较。

## 可复现范围

[锁文件](lock.json) 同时固定本轮源码、上一轮基线源文件和公共核心。原有机位直接用原程序拍摄。扩展机位采用 [baseline.cpp](baseline.cpp) 调用第一轮的场景与着色程序，只添加相机定义。中庭和侧廊的旧版图逐字节匹配原项目归档。新机位原本没有历史帧，旧版为本次补拍。全部旧版与新版均为三维渲染。

在仓库的独立工作副本中运行，重拍将更新本目录下的审核证据。测试环境为 Linux、GCC 14.2、OpenMP、Embree 4.3.3、Node 24、Python 3.12、NumPy、Pillow、Noto Sans 与 Serif CJK Bold 字体。编译参数包含本机 CPU 优化，跨平台的字节一致性未验证。

```bash
python lib/cinema/verify.py
cd lab/understory
export D="$(mktemp -d)"
bash go
python review/check.py --site "$D/site"
(cd "$D/site" && python -m http.server 8090 --bind 127.0.0.1)
```

默认重烘旧网格和光场。如果留存第一轮的原始输出，可将 PREVIOUS_DIR 指到其 5 号子目录。四份输入的摘要必须与旧版记录一致，只复用旧光照数据，所有画面仍重新渲染。这次使用了该选项。新版的网格和两套光场每次重新计算。

[渲染记录](review/render.json) 保留各次输出的 SHA-256 和新版拍摄参数。[数值检查](review/metrics.json) 基于无损对照计算。[发布清单](SHA256SUMS) 覆盖页面和所有网页图像。技术验收只判断输入、输出及计算响应。一个布景内换机位、换光照不能替代跨场景验证或动态审核。
