# 先别费劲 · 再来一盆

[播放](index.html)　[中文高清版](film.mp4)　[轻量版](phone.mp4)　[发布文案](PUBLISH.md)　[逐镜计划](WORKSHEET.md)　[制作复核](REVIEW.md)

20 秒家庭工具喜剧，9∶16，720 × 1280，每秒 24 帧。用新的按压动作验证《按两下》第三版的拍法。观众可以直接比较第一次的完整操作、连续几下和按空之后的停顿。三维角色、厨房与光场沿用上一集。压杆、樱桃、果核和对白沿用[试片](../cherry-beat/README.md)。动作与光学采样都在程序化三维场景中计算。未更动共享研究文件。

## 制作与复拍

本目录是单集工程。增量包需配合原 motion 工程，不能独立编译。沿用试片的资产编号和 lab/cherry-kit 原件。生产包中的登记表为该片制作时的快照，合并时保留后续条目。使用相同的模型、镜头时序和内容摘要。C++17、Embree 4、FFmpeg、Noto CJK、Node.js、Python 和 Chromium 的准备方式与《按两下》第三版相同。播出视频使用保留的 WAV。可选试音脚本 cast.py 使用本地 Qwen3-TTS-12Hz-1.7B-CustomVoice，Dylan 和 Serena 两种预设音色。实际使用音轨 0 至 5 和 8，其他为试音。sound.py 生成配乐、拟音、口型包络和混音，不依赖外部曲库。

~~~sh
export OMP_NUM_THREADS=4
export D="$(mktemp -d)"
export B="$D/build"
mkdir -p "$B/3/frames" "$D/3"
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
root=$PWD
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$root/lib/cinema/bake.mjs")
cd films/cherry-beat-720
python ../../assets/registry.py shoot assets.json
python ../../skills/cinematic/gate.py . plan
python sound.py
python shoot.py 16 52 87 127 164 166 168 170 171 173 175 177 179 181 183 212 302 340 348 425
# 先复核关键帧。完整渲染由编码器启动，逐帧写出。
python encode.py 2>"$B/all.log"
grep '^LENS ' "$B/all.log" > "$B/lenses.log"
python check.py
python review/verify_motion.py
python review/light.py
python review/lineup.py
bash review/derive.sh
python playback.py
python review/cadence.py
python review/preloaded.py
sha256sum -c SHA256SUMS
~~~

高清按原镜头的时间轴增加半格动画，每帧重新计算动作和口型。每次着力指尖收拢，去核果在滑道上加速，入碗后回弹。第 175 帧取自字幕合成前的原始渲染。中文字幕另存 zh-CN.srt，供重新剪辑。视频已带字幕，直接发片时无需再次导入。复现时如因编译器或编码库不同导致文件摘要变动，按新版本单独审片与记录。

## 道具说明

PIT-001 以台面压杆正下方为原点，X 正方向向右，Y 向上，Z 朝前。行程 0 至 1，左右两段滑槽分别由 feed 和 slide 输出果心位置。FOOD-011 以果心定位，整果和去核果共用基础函数，切面单独制作。FOOD-012 按果核中心放置。三项均为桌面动画原件，不作为实物工业设计或加工图。参考 [Leifheit 官方说明](https://www.leifheit.com/en-en/stoner/16882/cherry-pitter/37211)，不复刻品牌或商标，不使用厂家图像。入槽、果核落下、果肉滚动、碗内堆叠为简化运动，未做实物测评。
