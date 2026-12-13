# 雨后的山间旧车站 · 青岭站

[五个机位与滑动对照](https://lance-baba.github.io/all-movie/summit/) · [北廊](https://lance-baba.github.io/all-movie/understory/) · [自审与不足](REVIEW.md) · [开工表](WORKSHEET.md)

V10 候选研究。把北廊从封闭石构庭院带到开敞的山谷，检验湿地表、植被和间接光是否经得起换场。山谷、线路和站房都是新建的三维场景，五机位共享同一组实物。青岭站及相邻地名虚构。用 C++、Embree 和脚本离线制作，HTML 只负责看图。没有使用下载模型、照片材质、生成图或 Blender。字形来自系统 Noto CJK。

|机位|日光原图|阴天原图|观察位置|
|---|---|---|---|
|站场全景|[2560 × 1280](https://lance-baba.github.io/all-movie/summit/platform.jpg)|[阴天](https://lance-baba.github.io/all-movie/summit/platform-cloud.jpg)|站房、月台、弯道与山谷的距离|
|雨棚下|[1920 × 960](https://lance-baba.github.io/all-movie/summit/house.jpg)|[阴天](https://lance-baba.github.io/all-movie/summit/house-cloud.jpg)|檐下层次、站钟、积水和柱脚|
|售票窗内|[1920 × 960](https://lance-baba.github.io/all-movie/summit/window.jpg)|[阴天](https://lance-baba.github.io/all-movie/summit/window-cloud.jpg)|票柜的台灯光、玻璃两侧亮度|
|贴近钢轨|[1920 × 960](https://lance-baba.github.io/all-movie/summit/track.jpg)|[阴天](https://lance-baba.github.io/all-movie/summit/track-cloud.jpg)|钢轨顶面、锈蚀、道砟、枕木接触|
|候车长椅|[1920 × 960](https://lance-baba.github.io/all-movie/summit/bench.jpg)|[阴天](https://lance-baba.github.io/all-movie/summit/bench-cloud.jpg)|磨损、近处地面、盆花|

## 继承范围

- [main.cpp](main.cpp) 调用公共编译入口和 V09 的几何、Embree 求交、成像曲线等底层代码。日光借助 V08 光照体。最终像素由北廊的 radiance 和 expose 扩展程序生成，没有直接调用 V09 的整套 shade。原始 V08、V09 和北廊均未改。版本依据见 [lock.json](lock.json)。
- [letters.py](letters.py) 从已锁定的北廊 field.h 和 light.h 生成两份场景头文件。将六向场下移至道床以下，日光与阴天共用几何、分别采光，每格 144 方向。山谷保留阴天的远景雾，取消太阳直射与日光束。反射、玻璃穿透和台灯分别见 [transport.inc](transport.inc)、[direct.inc](direct.inc) 和 [lamplight.inc](lamplight.inc)。台灯是近似局部照明。
- [线路](way.h)、[站房](station.h)、[票房](desk.h)、[山谷](hills.h) 和[表面](finish.h) 是本次新做的部分。台面借用北廊的石板破损、地表高度和落叶支承算法。地表细栅格只覆盖月台附近，远山不享有近景精度。树冠、草叶、矿物与积水使用原有程序及本站参数。共 9,018,012 个三角形，含玻璃与标牌。
- [机位](camera.h) 每组锁住视野和曝光。全景每像素 25 个采样，其余高清画面 16 个。票房、轨道、长椅用薄透镜。页面下方 17 张对照一律用针孔、每像素 9 个采样和 960 × 480 尺寸。网页为有损副本，统计从无损图复算。跨场景复用结论只限于已经在两处实际拍过的部分。

## 复核与重建

已有仓库内证据可独立检查。第二个脚本对两套网格、光场和六种同机位对照核验，按像素回算各自原始 PPM 摘要。

```bash
python skills/cinematic/gate.py lab/summit stills
python lab/summit/review/check.py
python lab/summit/review/reuse.py
```

在独立工作副本中重拍将重写审片记录。使用 Linux、GCC 14、OpenMP、Embree 4.3.3、Node 24、Python 3.12、NumPy、Pillow、Noto Sans 和 Serif CJK Bold，以及仓库原有的 [V08 构建依赖](../../lib/cinema/)。编译器需能找到 Embree 头文件与动态库。不同平台的浮点实现、字体、图像编码版本会影响摘要。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd lab/summit
export D="$(mktemp -d)"
bash go
python review/check.py --site "$D/site" --bake "$D"
```

[渲染记录](review/render.json) 保留原始输入和每一帧摘要。[发布清单](SHA256SUMS) 绑定 38 个网页文件。[证据](review/proof.json) 只表明本次审阅对应哪批文件。动态开拍和技术入库分别遵循[写实审核](../../skills/cinematic/REALISM.md)，本轮未放行。
