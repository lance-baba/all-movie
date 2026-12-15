# 失重一刻 · Weightless

[手机看五张图和有声分镜](https://lance-baba.github.io/all-movie/weightless/) · [MP4](https://lance-baba.github.io/all-movie/weightless/boards.mp4) · [布景、姿势与内审](../../lab/weightless/) · [分镜表](../../lab/weightless/WORKSHEET.md)

一个徒步者突然浮起来。等眼前那片叶子落下，他已经飞过冰川、沙海、群岛和夕阳下的云层。

当前为 29 秒、9∶16 静帧审片版。五张主图硬切，末尾回看森林。音乐、风声、鸟鸣和落叶声按整片时间设计。没有对白。叶子落下、离地、俯冲等连续动作还未拍摄。画面为虚构地貌，未使用外部照片、模型、音源或生成式图像。

## 阶段与限制

基于完整的 cinematic-v10-rc1 版本 a736c64。先从头复拍三场校准，54 帧 RGB 校验值见 [calibration.json](calibration.json)。新布景沿用 cinema-08-09 的几何、光照体、Embree 和材质入口，扩展地形、水面、大气和体积云。V10 原有三处动态校准不代表这五处已完成动态适配。

五套姿势各 33,258 面。验形、主图 7×7 采样、侧机位、手机图、材质与光照控制、保护基准复跑、screen 和独立视觉内审后，由 submit 导出送审静帧。原始片门在输出时转正为 800×1600，视频中心裁至 792×1408 后缩至 720×1280。林叶高光略硬，沙脊较光滑，岛壁植被适合远看。造型以背面为主，手指、发丝不宜推到特写。待本批静帧的真实审片确认，再进入动态试拍。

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

最初的林中加速段在 4.92 秒附近有一处叶片相交，起始靴底也离路面过高。调整为先抬升再前移，提高近地跟拍机位。修正后 [记录](preflight.txt) 中抽测的视线、移动线段均无交点，画幅最小余量为 10.13%。仅作预检，未证明布料自碰撞、脚掌接触、光照稳定性或真实观感。动作清单通过 archive.py begin 建立，待试拍后登记实际表现。还需动态适配和规定的艺术、试拍、原速与批量验收。
