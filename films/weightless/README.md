# 失重一刻 · Weightless

[修订版 29 秒](https://lance-baba.github.io/all-movie/weightless/soar/) · [中段 15 秒动态对照](https://lance-baba.github.io/all-movie/weightless/soar/compare.html) · [复拍说明](environment/)

[观看 29 秒动态试拍](https://lance-baba.github.io/all-movie/weightless/fly/) · [逐帧备用](https://lance-baba.github.io/all-movie/weightless/fly/frames.html)

[手机看五张图和有声分镜](https://lance-baba.github.io/all-movie/weightless/) · [MP4](https://lance-baba.github.io/all-movie/weightless/boards.mp4) · [布景、姿势与内审](../../lab/weightless/) · [分镜表](../../lab/weightless/WORKSHEET.md)

一个徒步者突然浮起来。等眼前那片叶子落下，他已经飞过冰川、沙海、群岛和夕阳下的云层。

前期分镜为 29 秒、9∶16 静帧审片版。五张主图硬切，末尾回看森林。音乐、风声、鸟鸣和落叶声按整片时间设计。没有对白。分镜仅用于确认整体构图。画面为虚构地貌，未使用外部照片、模型、音源或生成式图像。

## 阶段与限制

基于完整的 cinematic-v10-rc1 版本 a736c64。先从头复拍三场校准，54 帧 RGB 校验值见 [calibration.json](calibration.json)。新布景沿用 cinema-08-09 的几何、光照体、Embree 和材质入口，扩展地形、水面、大气和体积云。V10 原有三处动态校准不代表这五处已完成动态适配。

五套姿势各 33,258 面。验形、主图 7×7 采样、侧机位、手机图、材质与光照控制、保护基准复跑、screen 和独立视觉内审后，由 submit 导出送审静帧。原始片门在输出时转正为 800×1600，视频中心裁至 792×1408 后缩至 720×1280。林叶高光略硬，沙脊较光滑，岛壁植被适合远看。造型以背面为主，手指、发丝不宜推到特写。本批五张静帧已获用户整体认可，认可范围见审片记录。

音画分别解码核对。手机页面内嵌 MP4，同页可切章节或打开单图。[本地检查](mobile.json)覆盖 Chromium 手机视口的原速播放和跳转，未在实体 iPhone 上测试。

## 从制作库重建审片版

按 [V10 环境说明](../../lib/v10/)配置，另需 SciPy、Pillow、FFmpeg。浏览器测试需 Python Playwright 和 /usr/bin/chromium。以下命令从仓库根目录运行，使用空目录，保留已有证明。

```bash
work=$(mktemp -d)
export CPLUS_INCLUDE_PATH="$PWD/lib/v10/vendor" OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v10/movie.py demo "$work/base"
python lib/cinema/verify.py
python lib/v10rc/regression.py
python lib/v10rc/studio.py screen lab/weightless
python lib/v10rc/studio.py submit lab/weightless --output "$work/sent"
python films/weightless/score.py "$work/music.wav"
ffmpeg -v error -i "$work/music.wav" -c:a aac -b:a 192k "$work/music.m4a"
python films/weightless/boards.py "$work/sent" "$work/music.m4a" "$work/site"
python films/weightless/verify_boards.py "$work/site"
```

## 重建三维缓存

```bash
export D="$work/cache"
(cd lab/weightless && python shoot.py prep && python shoot.py mesh)
python lib/v10rc/quality/form.py lab/weightless
```

研发过程另建新目录，复制布景源文件和工作表，不复制审片意见。初次建模按 prep、mesh、cfg、lock 顺序运行 shoot.py，之后用 quality/form.py 的 --mesh-cache 参数建立三视图。人工逐套评估后运行 shoot.py capture，再以 quality/replay.py --study 复拍保护样本、studio.py screen 检查、复核全图和主体。不得重复使用先前批次的签核。本片尚无正式入库记录。

## 轨迹预检

[七镜预排](cut-plan.json)与 [飞行轨迹](route.h)只用于数值检查。重建缓存后运行 `bash films/weightless/preflight.sh`，按每秒 24 个时刻加各镜尾端点采样，七镜共 703 个时刻。逐顶点算裁切余量，沿每十三个三角面取一个点检查遮挡、对静态地形的连续碰撞，另测相机移动线段。测试不输出动态影像。

最初的林中加速段在 4.92 秒附近有一处叶片相交，起始靴底也离路面过高。调整为先抬升再前移，提高近地跟拍机位。修正后 [记录](preflight.txt) 中抽测的视线、移动线段均无交点，画幅最小余量为 10.13%。仅作预检，未证明布料自碰撞、脚掌接触、光照稳定性或真实观感。动作清单通过 archive.py begin 建立，待试拍后登记实际表现。动态试剪的证据与正式母版的批准独立。

## 动态试拍 · 12 fps

本次开放的是七镜连看的竖屏技术试剪。用同一部摄影机跟随人物，在相同的场景坐标中独立计算 348 个不同的画面。每秒 12 帧，全片 29 秒。亮点是 0 到 6 秒和 26 秒以后的同一片金叶。首尾两个片段共用叶片的时间轴，空中旅程中它的时间暂停。

V10 RC1 原版三个校准场景以外的试验适配。构建时调用 studio.plan 核对静帧认可、几何、光场和基准镜头，使用 V10 的曝光中心时钟。原场景的三角面顺序保持不变，使用独立 Embree 几何体更新背包、躯干、四肢、衣带和叶片。分离不动的地形与运动主体，每个机位只预计算一次环境。林中雾场的遮光来自静态环境，人物没有实时改写雾场。水面细波随时间移动。相机按七镜路线另加轻度横滚。没有外部图像和动画插帧。

每镜先计算 12 帧的单采样短试验，再检查同机位的 6 种开关。所有镜头统一加到每像素 4 次主采样，试剪片门为 544×1088，旋转后取中心 540×960 的画面。不是自动升档的生产母版。人形、飞行和叶片还需进一步评估，未执行正式 24 fps 的 studio.pilot、batch、收片和入库。仅手工送审记录能作为后续批准来源。

复拍前须按上文重建缓存并匹配锁定版本。以下路径不能已有试拍文件。若机器环境不一致，保留旧记录并在新目录独立复拍。先核查短试验和控制图，完成试剪后再复审整片。

```bash
film=films/weightless
T="$work/motion"
python "$film/build.py" "$T"
python "$film/preview.py" "$T" test 0 1 3 2 4 5 6
python "$film/preview.py" "$T" controls 0 1 3 2 4 5 6
python "$film/preview.py" "$T" trial 0 1 2 3 4 5 6
python "$film/assemble.py" "$T" "$work/music.m4a" "$work/fly"
python "$film/playback.py" "$work/fly"
```

## 本轮复核

[逐镜采样与文件校验](trial-report.json) · [播放器实测](trial-playback.json) · [公开试拍](https://lance-baba.github.io/all-movie/weightless/fly/)

从仓库根目录运行 `python films/weightless/audit_trial.py "$work/fly"` 核对本次发布的四个文件，逐一解码检查 348 帧的缩略亮度图和两声道。只比较同一批发布文件。不同编码器生成的文件校验值可能不同。原速播放测试环境为 Chromium 的 390×844 手机视口，未在实体 iPhone 上验证。播放器测试与视觉抽查分别记录。

| 时间 | 动作及观察 |
| --- | --- |
| 0–3 秒 | 金叶下落，鞋底与地面逐渐拉开。小屏能读出反向运动，起步时髋部反应偏小。 |
| 3–6 秒 | 树干之间向前升高，太阳显露时会短暂压低红衣对比度。 |
| 6–11 秒 | 身体转平飞向山口。山体和人有相对运动，缺少贴近身体掠过的参照物。 |
| 11–16 秒 | 横滚转向沙脊。双腿的随动变化较小，滞空时间稍长。 |
| 16–21 秒 | 俯冲群岛，切入时人物从画面右侧跳到左侧。风声衔接了速度感，视线还得重新定位。 |
| 21–26 秒 | 云顶抬升，人物减速，亮面背景下的轮廓清楚。 |
| 26–29 秒 | 回到林间，左下方的金叶继续落下，鞋底接近小径。 |

这批记录用于判断飞行动势和剪辑节奏。未批准动态母版、收片或动作入库。
