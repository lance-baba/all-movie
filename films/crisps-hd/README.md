# 先别费劲 · 第二集《谁动了我的脆片？》720P 审片

[五分钟正片](film.mp4) · [51 秒动作对照](motion.mp4) · [分镜](review/cuts.jpg) · [对白](review/lines.txt) · [字幕](zh.srt) · [动作与声音署名](CREDITS.md)

半夜，客厅有一声很响的脆响。男人把锅甩给电视。到第二天，三罐苹果干少了半罐。他举着密封指示点，坚称没人开过。最想把使用方法讲清楚的人，偏偏是最不该知道操作要花几秒的人。

## 回看

| 入点 | 细节 |
|---|---|
| 00:42 | 看两人说话、扭头时下巴和衣领的间距 |
| 01:33 | 从过道跟到沙发，转身前减速，脚掌交替承重 |
| 01:43 | 先前倾、屈膝，再沉到坐垫，一只手短暂撑住，双手回到大腿 |
| 01:56 | 手掌从膝上移到坐垫。换方向时手指略晚于手掌，接着手指探向靠枕一侧 |
| 02:04 | 指尖刚触到泵顶，拇指和其余四指绕到两侧，再提起 |
| 02:40 | 一只手拿盖，另一只手扶罐。看盖子与罐口对齐的位置 |
| 02:51 | 松握、伸食指、按下，灯和电机跟着响应 |
| 03:20 | 翻泵找漏气处，另一人扫走胶圈旁的苹果皮 |
| 04:51 | 看结尾如何兑现开头的赌约 |

## 素材登记

本集保留原有角色与住宅母版。场内无中文标牌或品牌字样，中文字幕在合成时加入。原型是带阀干货罐和配套小型电动抽气泵。指示点和灯光是剧情设定，不能当成某款实物的规格或食品安全保证。

| 编号 | 素材与适用范围 | 入口 |
|---|---|---|
| KS02-JAR-01、KS02-PUMP-01、KS02-FOOD-01 | 复用干货罐、气泵、果干 | props.h、timing.h |
| KS02D-PACK-01、KS02D-REMOTE-01 | 提篮、卷垫与遥控器，通用住宅内景 | props.h |
| KS02H-RIG-01 | 本集两名成年角色的颈肩、脚步、落座和手部路径 | portrait.h、people.h、legs.h、arms.h |
| KS02H-SEAT-01 | 当前客厅坐垫和抱枕局部形变，依赖原有摆位 | seating.h |
| KS02H-MSG-01 | 手机来信动效，无文字 | props.h |
| KS02H-COSTUME-01 | 结尾的舞蹈服饰与脚步，室内表演 | legs.h、timing.h |
| KS02H-SOUND-01 | 立体声配乐、消息、脚步、摩擦、电机和环境声 | mix/sound.py、mix/bed.m4a |

本集手形参考 HM-006、HM-008、BP-001。动作路径按角色骨架和本集道具尺寸重排。资产仅在本片内部登记，没有更新公共角色库或场景母版。

## 复拍

从库根执行。需要项目的 Python 和 Node 依赖、Embree 4 开发环境、G++、FFmpeg 含 libass 和 Noto Sans CJK。保留分句音频即可复拍。cast.py 仅供更换试音时参考。重新生成分句需另备模型并检查许可。

```sh
export ROOT="$PWD" B="$(mktemp -d)" D="$(mktemp -d)" ROOM="$(mktemp -d)"
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONPATH="$PWD"
python -B lib/v09/verify.py
python -B lib/cinema/verify.py
python -B skills/cinematic/gate.py lab/kitchen art
python -B skills/cinematic/gate.py lab/sunroom-detail art
mkdir -p "$D/3" "$ROOM/3"
(cd lab/kitchen && python -B ../../lib/cinema/build.py)
(cd lab/sunroom-detail && D="$ROOM" python -B ../../lib/cinema/build.py)
for loc in "$D" "$ROOM"; do
  (cd "$loc/3" && ../lens 3 && node "$ROOT/lib/cinema/bake.mjs")
done
cd films/crisps-hd
python -B dialog.py
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
bash build.sh
python -B review/scan.py
python -B review/footfall.py
python -B shoot.py stills
# 先看 B/frames 下的构图和接触，再跑动态
python -B shoot.py
python -B mix/sound.py
ffmpeg -loglevel error -y -i "$B/score.wav" -c:a aac -b:a 128k mix/bed.m4a
bash review/prepare.sh
bash review/poster.sh
python -B review/contacts.py
python -B review/compare.py
python -B review/camera_check.py
```

本版逐帧按 1280 × 720 渲染，15 fps，共 4500 帧。整片采用 90 个镜头，93 句对白，8 个章节。曾局部重拍第 0 至 269、390 至 419、570 至 626、1740 至 1884、3618 至 3797 帧，合成时在 178 秒处分段编码。源文件已包含补拍调整。复拍请使用全新的临时目录，按最终时间线整片直出。不同编码轮次的文件散列可能不同。对照片依赖同库的上一版 MP4，仅保留新版声音。

审片服务将本目录映射到 /ep2-hd/。download.mp4 指向 film.mp4 并带附件响应头。shots.jpg 与 lines.txt 对应 review 目录下的 cuts.jpg 与 lines.txt。在审片服务所在环境运行 python -B review/web.py 并传入完整审片页地址，再执行 python -B review/digest.py 和 python -B ../../skills/cinematic/gate.py . preview。技术检查记录见 [审片记录](REVIEW.md)。
