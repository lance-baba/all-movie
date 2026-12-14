# 废墟、雨街、厂房 · 纯代码静帧复拍

[手机审片与单项开关](https://lance-baba.github.io/all-movie/triad/) · [制作方自检](REVIEW.md) · [三维源码与强制验收](../../lib/v10rc/) · [两次独立构建的对照](review/repeat.json)

| 场景 | 1600 × 800 无损原图 | 512 × 256 侧机位 |
|---|---|---|
| 废墟搜救 | [主图](review/rescue-hero.webp) | [侧面](review/rescue-side.webp) |
| 雨夜街道 | [主图](review/rain-hero.webp) | [侧面](review/rain-side.webp) |
| 废弃工业厂房 | [主图](review/mill-hero.webp) | [侧面](review/mill-side.webp) |

从 [场景设定](WORKSHEET.md) 到 [拍摄参数](profile.json)、[代码锁](lock.json)、[原始缓冲摘要](review/render.json) 和 [静帧凭据](review/proof.json) 都在仓库内。三处共 31 张无损图。每处独立设置尺度、镜头和照明，使用同一成像管线。手机图用于检查缩放可读性。对照图与侧机位只用于排查问题。主图每像素 49 次采样，对照每像素 9 次采样。同一控制组只改变一项开关，[数值](review/metrics.json) 分别是通道平均绝对差与任意通道差超过 3 的像素比例。它们只证明开关有响应。

## 复拍

使用完整仓库，在根目录运行。实测 Linux、Python 3.12.14、Pillow 13.0、NumPy 2.3.5、Node 24.22、G++ 14.2、OpenMP、Embree 4（开发头文件与 libembree4.so.4）、FFmpeg 和 FFprobe。需安装 Noto Sans CJK Bold 和 Noto Serif CJK Bold，路径见 [字牌](letters.py) 及 [原版字形](../daylight/type.py)。编译使用本机指令集和快速浮点运算，跨平台要另做比较。

先在同级空目录复拍。缓存和网页输出都用新路径，保留原版凭据。以下使用 Bash。

```bash
set -e
mkdir lab/triad-replay
cp lab/triad/{WORKSHEET.md,REVIEW.md,profile.json,main.cpp,scene.h,letters.py,shoot.py,pack.py,index.html,lock.json} lab/triad-replay/
TEMP_ROOT=$(mktemp -d)
export D="$TEMP_ROOT/cache" SITE="$TEMP_ROOT/site" OMP_NUM_THREADS=4
python lib/v95/movie.py verify
(
  cd lab/triad-replay
  python shoot.py capture
  W=1600 S=7 D="$TEMP_ROOT/independent" python shoot.py test rescue rain mill
)
python lib/v10rc/studio.py stills lab/triad-replay
python lib/v10rc/repeat.py "$D" "$TEMP_ROOT/independent"
python lib/v10rc/regression.py "$D"
```

[repeat.py](../../lib/v10rc/repeat.py) 将两个目录里的网格、光照配置、光照体和未编码主图同时与此次存档比对。仅需测试新平台自身重复性时，在最后一个目录参数后附加 `lab/triad-replay` 作为基准。须单独标注新平台结果，保留旧档。[regression.py](../../lib/v10rc/regression.py) 默认核对已发布档案，带缓存时还会检查编译产物并重拍控制图。缓存和二进制不入库。

换道具、机位、灯光或几何需创建新批次并重拍。此次没有静帧签核，没有生成动态片。禁止将技术测试结果写入艺术批准文件。
