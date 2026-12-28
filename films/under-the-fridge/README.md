# 先别费劲 · 我就掉了一颗

[本地播放](index.html) · [45 秒试片](film.mp4) · [接触动作](review/actions.jpg) · [配音时间表](zh.srt) · [道具登记](props.tsv) · [审片记录](REVIEW.md)

长镜头分支的第一阶段试拍。16∶9，960 × 540，24 帧每秒，普通话配音，硬字幕。正式发布与长篇制作待定。源头为同一间晴窗厨房，男主伏在地板上，猫、手、螺母、尺和取物夹在同一个连续时间里表演。屏幕显示探头看见的场景，观众的视角始终留在同一台摄影机上。画面里的工具是概念模型。

先看一遍全片，再单看三个动作。第 2 至 5 秒，猫碰到螺母。第 19 至 30 秒，工具亮灯，夹头从两侧合上。第 38 至 42 秒，猫第二次伸爪。重点看镜头推进和回撤时眼睛能否一直跟着螺母。

## 在仓库内复现

从同一分支根目录开始。需要 Embree 4 的头文件和动态库、G++、OpenMP、Node、FFmpeg、Python、NumPy、SciPy、Pillow、Noto Sans CJK、Playwright 与 Chromium。配音缓存已经保留，复拍不需下载语音模型。音频和字幕可以单独替换。保持两个缓存目录独立。

```bash
export ROOT="$PWD" B="$(mktemp -d)" D="$(mktemp -d)"
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
mkdir -p "$D/3"
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$ROOT/lib/cinema/bake.mjs")
bash lab/longtake/build.sh "$B/probe"
cd films/under-the-fridge
python ../../skills/cinematic/gate.py . plan
python dialogue.py
bash build.sh
WIDTH=960 PUPIL=2 SPP=3 python shoot.py 0 67 461 684 716 1029
python review/repeat.py
bash review/route.sh
python render.py > "$B/all.log" 2>&1
python post/mix.py
python post/finish.py
python review/motion.py
python review/check.py
python review/playback.py
python review/report.py
sha256sum -c SHA256SUMS
```

只查看本次交付时，直接打开 film.mp4 或将 index.html、封面和视频放在同一目录。复现请使用独立副本，后处理会重写输出文件。重新编排时先改动作、对白或道具，再运行 `python plan.py` 记录新版本，并重新检查和拍摄。用 `FIRST=648 STOP=722 TAKE=grab python render.py` 单独拍摄夹爪段，区间右端不含第 722 帧。重拍仍按全片帧号求值。完整输出从第 0 帧渲到第 1079 帧，存为独立的无字幕底片，按一次连续时间轴加入声音与字幕。

## 文件分工

- `camera.cpp` 决定摄影机的位置、朝向、视野和焦点。画面水平线以房间的竖直方向为准。
- `actor.h` 与 `cat.h` 控制人物动作、表情、手指、猫毛和猫爪。`things.h` 让尺尖、螺母和夹爪共享绝对时间与坐标。
- `lighting.py` 在临时目录内生成本集用的着色代码。`sunlight.h` 加入探头灯，`resolve.cpp` 计算景深与阴影。原厨房光场的摘要与静帧审核记录相符。保留厨房基准工程和短片分支。
- `dialogue.py` 将男声振幅转为口型包络。`audio/` 包含本次中文合成声与候选读法。`post/` 包含音效、配乐和字幕制作。画面不写入场景文字。
- `review/route.cpp` 复算每帧的位置和姿态，检查摄影机中心的移动路径。`review/repeat.py` 逆序重拍六帧。`review/check.py` 核对编码、时长和相邻帧。`review/playback.py` 本地检查播放、跳转和布局。
