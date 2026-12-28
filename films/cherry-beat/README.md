# 先别费劲 · 再来一盆

[播放](index.html)　[中文试片](film.mp4)　[发布草稿](PUBLISH.md)　[逐镜计划](WORKSHEET.md)　[预览检查](REVIEW.md)

20 秒家庭工具喜剧，9∶16，270 × 480，每秒 12 帧。用新的按压动作验证《按两下》第三版的拍法。观众可以直接比较第一次的完整操作、连续几下和按空之后的停顿。三维角色、厨房与光场沿用上一集。压杆、樱桃、果核为新建工作资产。动作与光学采样都在程序化三维场景中计算。未更动共享研究文件。

## 制作与复拍

本目录是单集工程。增量包需配合原 motion 工程，不能独立编译。先检查注册表更新，只合并新增的三条记录和 lab/cherry-kit 原件。使用相同的模型、镜头时序和内容摘要。C++17、Embree 4、FFmpeg、Noto CJK、Node.js、Python 和 Chromium 的准备方式与《按两下》第三版相同。播出视频使用保留的 WAV。可选试音脚本 cast.py 使用本地 Qwen3-TTS-12Hz-1.7B-CustomVoice，Dylan 和 Serena 两种预设音色。实际使用音轨 0 至 5 和 8，其他为试音。sound.py 生成配乐、拟音、口型包络和混音，不依赖外部曲库。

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
cd films/cherry-beat
python ../../assets/registry.py shoot assets.json
python ../../skills/cinematic/gate.py . plan
python sound.py
python shoot.py 0 6 8 10 25 41 62 74 79 82 84 85 86 87 88 89 90 108 123 142 168 174 190 210 237
# 先审核关键动作及构图，通过后再渲染
python shoot.py
python encode.py
python check.py
python playback.py
~~~

## 道具说明

PIT-001 以台面压杆正下方为原点，X 正方向向右，Y 向上，Z 朝前。行程 0 至 1，左右两段滑槽分别由 feed 和 slide 输出果心位置。FOOD-011 以果心定位，整果和去核果共用基础函数，切面单独制作。FOOD-012 按果核中心放置。三项均为桌面动画原件，不作为实物工业设计或加工图。参考 [Leifheit 官方说明](https://www.leifheit.com/en-en/stoner/16882/cherry-pitter/37211)，不复刻品牌或商标，不使用厂家图像。入槽、果核落下、果肉滚动、碗内堆叠为简化运动，未做实物测评。
