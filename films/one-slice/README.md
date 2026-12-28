# 先别费劲 · 第一集《我就吃一片》

[本地播放](index.html) · [手部前后对比](review/compare.jpg) · [三分钟试映版](film.mp4) · [动作抽帧](review/actions.jpg) · [中文台本](PUBLISH.md) · [审片记录](REVIEW.md)

两人争最后一个红苹果。她先挑一片，剩下全归他。苹果多厚、皮和核留不留，全听他的。连机器的摇把都交到了他手里。

横屏 16∶9，640 × 360，每秒 24 帧。一个镜头从第 0 帧算到第 4319 帧。普通话双人配音，画内没有文字标牌。字幕在最后一次编码时加入。此版用来检查三分钟的表演节奏、手部操作和运镜舒适度。审片页能直接回看十四处动作，默认从头连续播放。

## 手部修订

原试片见长镜头分支提交 `bb7a40a`，首次手部复拍见 `a4afe59`。本次用同一机位的第 938、960、991 帧对照取片动作。食指先拨出一片，拇指从下面接住，举起后转腕展示厚度。详见 [逐帧检查](review/hands.json) 和 [动捕资料及试验记录](review/MOCAP.md)。

## 动作与镜头

| 时间 | 观察重点 |
|---|---|
| 00:00 至 00:30 | 男主护住红苹果。女主把青的递到他嘴边。他退缩，两人才开始谈条件。 |
| 00:30 至 00:50 | 女主伸手，男主立刻缩回，拿盘里的薄片当样品。他自己加了去皮去核两条。 |
| 00:50 至 01:09 | 机器第一次空摇就滑。镜头顺着男主的手压低，让出扳手的位置。 |
| 01:09 至 01:45 | 先夹青苹果。摇动时看卷出的皮。果肉完整地回到盘中，丝杆退回。 |
| 01:45 至 02:09 | 镜头换到刀架一侧。翻起圆环，旁边还有一条刃。两人重申分法。 |
| 02:09 至 02:31 | 男主亲手摇，女主把手摊开。镜头横移，带出环内的果芯和环外的果肉。 |
| 02:31 至 03:00 | 取下果肉，双手拉开。回到两人的同框反应，最后呼应青苹果。 |

## 制作

- 动作由 timing.h 逐秒计算。拿红苹果用 0.64 秒，怕被抢而缩手用 0.33 秒，压扳手用 0.39 秒，拉开第二段螺旋用 0.79 秒。两轮手摇各转 18 圈。开始、放慢、换手势和停下都有独立的计时。对白保持原采样速度。
- camera.cpp 只改变机位、朝向和视野，不随曲柄旋转。人物边说话边做事。people.h 和 portrait.h 处理站位、目光和说话表情。hands.h 根据上臂、前臂和道具位置计算手腕与五指，分别控制双手。dialogue.py 从两路原声生成口型包络。
- props.h 按丝杆进度更新果皮、果核与果肉。红苹果的果肉是一条有厚度的连续螺旋，按两手间距展开。接触、变形和果皮的落点都是程序动画。刀刃路径和夹持动作属于剧情示意。
- [资产编号](props.tsv) 和 [本集场景](continuity.json) 记录厨房、两名角色、机器、食材及其地区范围。角色使用虚构家庭设定。片中的食材与厨具为通用款。
- [对白和语气](script.tsv)、audio 目录的合成声、[音乐和音效](post/bed.m4a) 与 [字幕](zh.srt) 单独保存。更换语言时可重新编剧并重排动作。原始动画底片没有字幕。
- 复用晴窗三号厨房和光场。本集另配前景、动作、道具和镜头。原四十五秒试片保留在独立目录。

## 在长镜头分支复现

本目录为仓库增量，需要同一分支的 lib、lab、skills 和 films/tile-motion。从仓库根目录开始。依赖 Embree 4 头文件与动态库、G++、OpenMP、Node、FFmpeg、Python、NumPy、SciPy、Pillow、Noto Sans CJK、Playwright 与 Chromium。录音已随工程保存，复现无需运行 cast.py。请用独立工作副本与缓存，输出会覆盖副本中的试片。

```bash
export ROOT="$PWD" B="$(mktemp -d)" D="$(mktemp -d)"
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
mkdir -p "$D/3"
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$ROOT/lib/cinema/bake.mjs")
cd films/one-slice
python ../../skills/cinematic/gate.py . plan
python dialogue.py
bash build.sh
python review/repeat.py
python review/hands.py
python post/mix.py
python post/retake.py > "$B/all.log" 2>&1
python review/dialogue_check.py
python review/motion.py
python review/check.py
python review/playback.py
python review/report.py
sha256sum -c SHA256SUMS
```

`post/retake.py` 直接读取已有 film.mp4 的音轨。也可以用环境变量 `AUDIO_REFERENCE` 指定上一版完整 MP4 文件。上面的混音步骤是为了核对原始录音和字幕。对照图用 `python review/compare.py 上一版.mp4` 重新生成。用 `python review/compare_clip.py 上一版.mp4 check.mp4` 生成同步对比视频。脚本默认测试本地播放页，设置 `PREVIEW_URL` 时另测带有省流版和 8 秒同步对照的审片服务。

### 仅复拍捏片动作

完整复现可使用上面的命令。本次修订保留了 a4afe59 的原始全片相机日志和 MP4，另用 `python post/pinch.py 上一版.mp4` 重拍 36 至 44 秒。运行前需将上版渲染日志放在 `$B/before/all.log`。脚本只适用于这一版的 24 fps、48 帧关键帧间隔和两帧解码提前量。用 `python review/splice_check.py 上一版.mp4` 对视频其余部分逐帧检查，并逐包比较整条音轨。详见 [此次比对结果](review/splice.json)。

如需只复查换刀，可单独运行 `FIRST=2520 STOP=2736 TAKE=blade python render.py`。起止范围包含第 2520 帧，不含第 2736 帧。自选帧使用 `python shoot.py 95 2674 3273 3757`。修改台词、动作或场景后需要重新执行 `python plan.py`，检查样帧后再渲染。完整拍摄时每帧计算摄影机与场景的相交情况。如需单独复算所有机位，先用 `bash review/replay.sh`，再用 `python review/motion.py` 比对。
