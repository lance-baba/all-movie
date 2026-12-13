# 青岭站 · 一座站，两段时间

[切换观看 A 和 B](https://lance-baba.github.io/all-movie/qingling/)　·　[静帧对照](https://lance-baba.github.io/all-movie/summit/)　·　[分镜](WORKSHEET.md)　·　[自审与限制](REVIEW.md)

|试片|拍法|观察重点|
|---|---|---|
|[A　檐下长镜头](https://lance-baba.github.io/all-movie/qingling/a.mp4)|16 秒，384 帧，无声|让站房、雨棚柱和山谷在同一画面里错开。注意越过柱子时的遮挡、地面倒影和细枝。|
|[B　最后一班车](https://lance-baba.github.io/all-movie/qingling/b.mp4)|18 秒，432 帧，六镜，立体声|列车还没进站，水面和桌上的杯子先有反应。推荐横屏开声音。|

本次只验证青岭站这一处布景。A 和 B 的取景、节奏与声音不同，分别看动态质感与剪辑效果。技术归因另见[锁机位复拍](review/controls.json)。静帧认可仅限[这一批图](../summit/review/approval.json)。两版均为 V10 候选试拍，保留 V09 正式基线。

## 怎么拍的

1. 读取[青岭站](../summit/)原有代码与日光缓存。材质、站房、山谷、线路和光源位置沿用静帧，编译前核对网格、六向环境光、光照体、字模和渲染头文件的摘要。按同一随机种子重建 9,018,012 个基础三角形。保留 V08 光照体与 V09 的底层求交和成像代码，使用北廊和青岭站扩展的着色路径。没有引入下载模型、照片、生成底图、实拍画面或 Blender。
2. [机位](camera.cpp)用米和视角定义起止位置、目标、弧线偏移、缓入缓出、对焦距离与光圈。A 与 B 第四镜分别调用同一套 Dolly。另做一个镜头时可替换两端的 Mark，先用 `python shoot.py look 4` 试构图，再用 `python shoot.py clip 4 32 63 512 pilot` 看这段的真实时间变化。新镜头需另立计划与锁定，不能用此处的摘要替代新证据。
3. [场景变化](motion.inc)包括按位置传播的水波、随时间插值的[搪瓷杯和秒针](actions.inc)。同一曝光的主光线、阴影和反射共用几何时间。局部动态沿用固定场景的间接光。票房近景单独复拍，用[茶面反射](enamel.inc)和[搪瓷釉面](glaze.inc)补上亮部。茶面包括实际求交和按窗户方向近似的宽高光。没有流体求解，没有开进画面的列车，草木也没有风动画。
4. [逐帧成像](resolve.cpp)在相机变化后重新追踪三维场景。每像素每帧一个抖动主样本，杯体补算光照，体积光从静帧 128 步减为 48 步。在当前帧的世界坐标上查询相邻帧，按深度与材质差异降权。通常最多参考前后各 7 帧，玻璃各 3 帧，运动几何各 1 帧。水洼特写单独保留当帧的反射部分。每镜重新建缓存。细小高光与叶缘的稳定性仍低于静帧。
5. [声音](sound.py)以 48 kHz 双声道生成水滴、风、鸟、钢轨、轮对、汽笛、杯响、擒纵声和一次站钟。用短混响与滤波区分站外、票房和空谷。没有录音样本、音乐、配音、对白或字幕。B 的声音和动作共用时间基准。
6. [封装](deliver.py)输出 1280 × 640、24 fps、BT.709、H.264 High 3.1、YUV 4:2:0，B 加 AAC。每秒至少一个随机访问点，元数据前置。网页一次载入一个视频，播放器不参与三维渲染。两版都能单独下载。

## 复现

在独立的 Linux 工作副本中运行。需要能保留符号链接的 Git、GCC 14、OpenMP、Embree 4.3.3 开发头和动态库、Node 24、Python 3.12、Pillow、NumPy、SciPy、系统 Noto CJK 字体、FFmpeg 含 x264 和 ffprobe。运行网页复核还需 Chromium 和 Playwright。具体环境见[基础工程](../summit/README.md)。更换工具链、处理器、字形或编译选项会影响二进制结果。不要用更新摘要的方式跳过场景校验。

从仓库根目录开始。已留存青岭站静帧工作目录时，直接把 G 设为该目录即可。以下子进程只重建日光缓存，不重写原有静帧或签核。

```bash
set -eu
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/summit art
python skills/cinematic/gate.py lab/qingling plan
export G="$(mktemp -d)" D="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
lib="$PWD/lib/cinema"
(
  export D="$G"
  cd lab/summit
  python "$lib/build.py"
  mkdir "$G/6"
  cd "$G/6"
  ../lens 6
  node "$lib/bake.mjs"
  ../lens 6 0 144
)
cd lab/qingling
python shoot.py build
python shoot.py masters 0 1 2 4 5 6
python enamel.py build
python enamel.py master
python sound.py
python deliver.py
```

网页产物在 `$D/site`。下面的检查会重写当前工作副本内的技术记录。复拍后还需逐镜看图、听音、用原速检查并更新自审，技术预览不代替独立审片。

```bash
python review/controls.py
python review/paths.py
python review/check.py
python review/playback.py
python review/finish.py
```

[交付清单](SHA256SUMS)绑定两个视频、两个首图和对比页。[预览记录](review/results.json)分别登记放行状态。网页文件位于同仓库的 [gh-pages/qingling](https://github.com/lance-baba/all-movie/tree/gh-pages/qingling)。
