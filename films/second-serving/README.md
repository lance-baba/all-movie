# 先别费劲 · 02 · 谁动了我的脆片？

[九分钟试映](film.mp4) · [手机播放器](index.html) · [对白](script.tsv) · [字幕](zh.srt) · [抽帧](review/cuts.jpg) · [署名](CREDITS.md)

这是一集完整长度的中文动画审片版。镜头从三罐零食开始，跟随两个人在厨房复盘昨晚的经过。故事把真空盖上凹下去的指示点当作关键线索。它能说明眼下的密封状态，却没法证明昨天没人动过罐子。片中的阀盖、按键、指示灯和自动停机是演示套装的设定，只用干燥果片展现原理。

## 片段索引

| 时间 | 内容 |
|---|---|
| 00:00 | 三罐为什么不一样高 |
| 01:19 | 红罐对照实验，开阀取盖 |
| 02:46 | 用小气泵重新抽气 |
| 04:19 | 袖口上沾了一点东西 |
| 05:46 | 排查密封圈漏气 |
| 06:45 | 看盖子和罐底的颜色 |
| 07:39 | 只问最后一个问题 |

## 复拍与审片

继承同库的第一集角色和晴窗三号厨房。内部渲染 512 × 288，放大到 640 × 360 合成中文字幕，12 fps。横屏取景，使用 0 到 6479 的同一条世界时间轴。首次试映只对 07:16–07:52 同机位补算修改后的对白口型和字幕。常规复拍直接用最终分句文件，无需旧版和补拍脚本。脚本从工程目录运行。需本仓库的运行依赖、Embree 4、FFmpeg、Noto Sans CJK、NumPy 和 SciPy。保留 audio 下的分句可跳过重新合成试音。

```sh
export ROOT="$PWD" B="$(mktemp -d)" D="$(mktemp -d)"
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONPATH="$PWD"
python -B lib/v09/verify.py
python -B lib/cinema/verify.py
python -B skills/cinematic/gate.py lab/kitchen art
mkdir -p "$D/3"
(cd lab/kitchen && python -B ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$ROOT/lib/cinema/bake.mjs")
cd films/second-serving
python -B dialog.py
python -B ../../skills/cinematic/gate.py . plan
bash build.sh
python -B shoot.py
python -B mix/sound.py
bash mix/finish.sh
python -B review/decode.py
bash review/samples.sh
```

手机页面支持视频按字节读取。预览服务把 download.mp4 映射到同一视频并增加保存响应头。验证时执行 python -B review/web.py 加页面地址，再执行 python -B review/digest.py 和 python -B ../../skills/cinematic/gate.py . preview。页面上的 MP4 直开入口可独立使用。预览尚未正式放行，商用前确认试音许可。封罐器和玻璃收纳罐未使用真实品牌。

## 新道具登记

| 资产 | 用途 | 地域和限制 | 调用 |
|---|---|---|---|
| KS02-JAR-01 | 红、黄、绿底色识别罐 | 无文字，室内通用，配套阀盖 | timing.h 的 jar、cover |
| KS02-PUMP-01 | 手持式电动抽气泵 | 无插头与文字，只配套装内单向阀 | timing.h 的 pump、run |
| KS02-FOOD-01 | 红皮、青皮干苹果圈和碎片 | 透明干货罐，避免液体 | props.h 的 appleCrisp、evidence |
| KS02-SFX-01 | 电机、阀门、碰罐、咬脆片 | 无对白 | mix/sound.py、mix/bed.m4a |

动作调用见 motion.py 与 arms.h，含 HM-006、HM-008 和 BP-001 的部分姿态、时序。身体、手腕、提放及两人的相对位置由本集程序指定，手指采用近似接触，非全程真人动捕。
