# 夜行光影 · Studio 0.3 实验分支

[实时 3D](https://lance-baba.github.io/all-movie/light/) · [轻量同帧对照](https://lance-baba.github.io/all-movie/light/compare.html) · [三景动图](https://lance-baba.github.io/all-movie/light/motion.webp) · [原雨夜分支](https://github.com/lance-baba/all-movie/tree/lab/rain-road/lab/rain)

三个环境分别播放 6 秒。3.25 秒切车尾，3.75 秒开始制动。入场默认为地下车库，点击行车镜头可回到 2.64 秒。切换场景保留当前时刻。此处只验证道路光照，未升级正式库。

| 环境 | 2.64 秒 | 4.75 秒 |
| --- | --- | --- |
| 地下车库 · 冷白低顶，无天空补光 | ![车库车头](review/light03/garage-normal.webp) | ![车库制动](review/light03/garage-rear.webp) |
| 沿江明洞 · 侧面开放，暖灯 | ![明洞车头](review/light03/tunnel-normal.webp) | ![明洞制动](review/light03/tunnel-rear.webp) |
| 跨海高架 · 露天，蓝色夜光 | ![高架车头](review/light03/bridge-normal.webp) | ![高架制动](review/light03/bridge-rear.webp) |

## 这次测到了什么

同一构建、固定曝光，开关一次漫反射。下表单位为 8 位 RGB 平均绝对差，数值反映光照贡献大小，不代表审美评分。先看行车镜头，再看护栏。车库值得优先考虑，露天场景的正常镜头变化很小，高架的局部干预差 3.13 也只略过本轮阈值。不能据此给所有镜头默认开启。

| 场景 | 正常全图 | 护栏底面 | 路面反照率降至 8% 后的底面 | 两组差值之差的绝对均值 | 两组路标最大变化 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 地下车库 | 1.0610 | 12.9523 | 2.1329 | 10.8194 | 0 |
| 沿江明洞 | 0.6478 | 4.8181 | 0.7287 | 4.0894 | 0 |
| 跨海高架 | 0.0965 | 3.6241 | 0.4931 | 3.1310 | 0 |

[原始读数与检测摘要](review/light03/lighting.json) · [无损证据包](https://lance-baba.github.io/all-movie/light/evidence.zip) · [车库设置](review/light03/garage-evidence.json) · [明洞设置](review/light03/tunnel-evidence.json) · [高架设置](review/light03/bridge-evidence.json)

证据包按场景提供五张 PNG、设置和采集日志。日志也包含其他视角的帧摘要，完整图片可用下列命令复采。原始 960 × 480 PNG 的哈希及构建摘要只用于检查一致性。现场实时播放器在窄屏上使用 768 × 384。对照页的成对行车和车影图使用无损 WebP，护栏使用 PNG 原尺寸裁切。动图单独按 480 × 240、每秒 10 帧渲染，仅用于查看镜头节奏。

## 复现

仓库根目录运行。打包需要 Python 3.10+ 标准库。采集使用 Pillow、NumPy、Playwright 和系统 /usr/bin/chromium，仅对可信构建运行断网无沙箱渲染。实时播放需要支持 WebGL 2、浮点颜色缓冲、import maps 和 DecompressionStream 的浏览器。

```sh
python lab/rain/pack.py
python lab/rain/capture.py
python lab/rain/lighting.py
python lab/rain/motion.py
python lab/rain/publish.py
python lab/rain/verify.py
```

pack.py 生成 dist/light03/index.html。capture.py 每景采集 22 帧。lighting.py 独立检查构建和图像摘要、参数、无损格式、像素与着色读数。motion.py 在窄屏模拟触控后生成六秒动图。publish.py 只写入 dist/light03/site，便于独立托管。verify.py 回归原雨夜的两个场景。修改场景或着色器后需重新采集。

## 复用与边界

- transport.js 和 sets.js 共享米制坐标、两排灯的位置、灯距、颜色与功率。每点按前后两排共四个灯中心计算方向、两端余弦与距离衰减。顶灯的直射可见性测试包含左护栏和随车平移的车身、座舱两个包围盒。轮胎和底盘的接触压暗保持独立。
- 每景按墙高、材料和路面反照率重新计算静态面片的一次漫反射。取一个灯距和前后相邻区段，写入 23 × 11 × 16 的六方向半浮点纹理，按位置和法线插值。车体能接收间接光。灯条按点近似，反照率贴图按区域近似，面片积分只处理护栏遮挡。移动车辆不写回反弹缓存。
- 共用几何、材质、照明和镜头模块的适用范围是平直道路。新布景要同步核对发光体、遮挡代理、墙高和材质。坡道、弯道、新车型、车身自阴影、柱体精确投影、动态车灯反弹和多次光传输尚未覆盖。车漆环境反射、灯晕、水膜以及天空补光仍有解析近似。
- 车库新增卷帘门、楼层标牌、顶棚、管线和防撞柱。与室外相比雨丝关闭、地表反射减弱。对照时固定场景和机位，只改变一项开关。

## 如何排除误判

1. 在护栏机位固定 2.64 秒，关闭湿面反射和降雨。取左上原点的底面矩形 (440,236,80,9) 与独立发光路标 (452,173,56,8)。底面法线向下。读同一材质程序中心像素的线性入射量 E/π 和独立直射通道，三景直射读数都为零。
2. 原路面关、开、重复开，再将反照率乘 0.08，重建缓存，分别开、关。两次开关的差值应随路面变暗而减小。亮度变化和干预效果要求至少 3 级，重复误差不超过 0.5 级，线性探针最大通道变化至少 0.005、复采误差不超过 0.0001。两个物理状态的路标开关差、差分变化和关闭时的漂移都不超过 0.6 级。以上为本轮预算。
3. 最初发现旧发光标和新护栏重叠，暗部曲线也压掉了低亮度层次。移除重叠灯标，改用平滑暗部曲线，未移动测量区。最终复采时两组控制区与重复帧均稳定。在内存中仅将干预开帧全图抬高 14 级，三景都被控制区检查拦截。另测重复帧抬亮也会失败。
4. 车影机位锁定相机，3.0 与 3.1 秒相隔 1.2 米。分别开关车体遮挡，统计变暗超过 2 级的像素及其重心。三景重心均向右下移动。该检查确认车影随车变化，不能证明轮廓、方向和软硬度已准确。
5. 仍需独立盲评、真机动态性能和逐镜美术验收。例如柱体穿插或污迹明显重复，单独的反弹光检查仍可能通过。重点看车库顶灯光晕、后视玻璃、切镜、轮胎旋转、积水倒影稳定性。保留实验状态。

## 素材与许可

外壳衍生自 [Car Concept](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/CarConcept)，Eric Chadwick，© 2024 Darmstadt Graphics Group GmbH，[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。上游基于 Unity Fan 的 CC0 模型。car.gz 只保留筛选后的几何、法线、材质槽和索引，去除内饰与原贴图，校直前轮、量化并压缩。演示图含该模型。原厂商与 Khronos 未对本项目背书。Three.js 使用 [MIT 许可](../../vendor/LICENSE.txt)。

重新转换时安装 numpy 与 scipy，从上游下载 CarConcept.glb，在本目录运行 python bake.py /path/to/CarConcept.glb。原文件 SHA-256 为 c272098089d78c5cd9fd9f24ff50ee8acf8d932c55f2d55fc10adb6c8998966b，转换器依赖该文件的节点索引。
