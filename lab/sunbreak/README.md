# 七号灯塔 × 北廊 · 云隙光

[看两组静帧与开关](https://lance-baba.github.io/all-movie/fogbell/rays/) · [海岬自审](REVIEW.md) · [北廊自审](../lightwell/REVIEW.md) · [上轮天气](../headland/) · [开拍准备](../fogbell/)

**V10 候选，静帧待审。** 这轮检验阳光在潮湿空气里的光路。正式基线仍为 V09。没有生成动态镜头，北廊是独立复用测试。

## 为什么上一轮不明显

海上有体积云，但相邻视线得到的散射量太接近，空气只显得发亮。现在让日轮仍在云后时，远处的雾先被云隙透下来的阳光照到。20.95 秒看斜光，21.45 秒看暗隙和第二座塔的回光，22.14 秒再看阳光落到海上。角度与密度经过美术调整，时间压缩到 30 秒。

- [共享积分](sunpath.h)沿米制视线分步累积消光和一次散射，使用归一到峰值的 Henyey–Greenstein 相函数。场景提供局部消光系数、太阳可见度、积分距离和光源强度。没有在成像后叠加放射线或图片。
- [海岬](front.h)按太阳方向取样碎云的光学厚度，以三维云隙控制阳光透过的位置。光束随介质变化，近景按命中深度截断。海雾、有限大小太阳和远景遮挡均有近似。间接光沿用烘焙探针，没有逐帧求解多次散射。
- [北廊](../lightwell/roof.h)在太阳方向求交，换用石拱、树叶和柱列的深度遮挡。大跨度云影和近距离树隙光共用积分，雾的密度和采样间距独立设置。
- 开关 4096 保留消光，关闭定向入射散射。65536 只将积分中的太阳可见度设为 1。两项互斥对照使用本轮同一次烘焙。北廊的 131072 用于回看旧算法。海岬上一版取自[已发布的图片](review/previous.sha256)，用来对照同机位和同时间的版本差异。
- [报告](review/timecheck.json)按 24 Hz 计算 720 个时刻。四个测点每步的最大透过率变化为 4.34 至 5.75 个百分点。两条固定观察线的散射项最大步进各在第 554 和 532 帧附近。重点复查这次切镜前后以及末镜第 677 至 698 帧。仅有时序数值不足以判断成片是否闪烁。

## 复核与复拍

在仓库根目录用下列命令检查已存证据。需要 Python、Pillow 与 NumPy。传给 verify.py 的可选目录为 gh-pages 分支的 fogbell/rays。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
python lab/sunbreak/review/verify.py
python skills/cinematic/gate.py lab/sunbreak stills
python skills/cinematic/gate.py lab/lightwell stills
```

重新渲染和打包会写入两组 review，请在完整独立副本操作。环境为 Linux、GCC 14、OpenMP、Embree 4.3.3、Node 24、Python 3.12、NumPy、Pillow 和 DejaVu 字体。保留符号链接。处理器、编译器、字体和图像编码器会影响摘要。

```bash
export B="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
cd lab/lightwell
D="$B/nave" python shoot.py stills
cd ../sunbreak
export D="$B/light"
python shoot.py stills
python review/timecheck.py
python review/pack.py
python review/verify.py "$B/site"
python ../../skills/cinematic/gate.py . stills
python ../../skills/cinematic/gate.py ../lightwell stills
```

本次海岬用 MESH_RAM=1 暂存网格并重新烘焙。北廊复用原样核对过的烘焙，详见[北廊说明](../lightwell/)。上述默认流程全部重烘。页面测试另需 Playwright 和 /usr/bin/chromium。在 sunbreak 中设置 PREVIOUS 指向 gh-pages 的 fogbell/weather 绝对路径，运行 `python review/page.py`。本轮 Chromium 以 320、390、1440 像素宽检查了两组切换、连续点击、图像解码、放大链接及横向溢出。尚未在 iPhone 真机测试。

## 定版范围

在[静帧独立审片](../../skills/cinematic/REALISM.md)之后，先试拍海岬破云及切镜、北廊移动遮挡。重点看光束是否随空间走，近塔、树冠和石柱是否漏光，暗隙是否闪烁，海面是否突然跳亮。两地都要以原速审片并完成入库检查，才考虑将共享的单次散射纳入正式版。海上气象时序只在海岬试过，应与共享散射分开评估。
