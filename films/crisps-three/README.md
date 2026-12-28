# 先别费劲 · 第二集《录音为准》

[三分钟视频](film.mp4) · [逐镜抽帧](review/cuts.jpg) · [对白](review/lines.txt) · [编剧笔记，含结局](STORY.md) · [文案草稿](PUBLISH.md) · [字幕](zh.srt) · [署名](CREDITS.md)

“就吃两片，凭啥洗六天碗？”为了证明剩下四片跟自己没关系，他要把昨晚的呼噜放给她听。

本项目为三分钟中文审片版，沿用上一版横屏 1280 × 720、每秒 15 帧的规格。77 个镜头，61 句对白，6 处声音字幕。上一版的[五分钟工程](../crisps-hd/)和 [九分钟工程](../second-serving/)均保留。合成配音和道具为试拍所用，本次未公开发行。

## 编排

场面跟着证据换地方。开场直接拍他手里的半罐，接水槽里要洗的碗。先给观众看过指示钮再说它。客厅里找声音，回厨房做一次对照。自动停机的两声提示用前面听过的音高与间隔。口型由对应角色的音轨驱动，录音用窄频处理，回忆切回夜景。最后一个镜头回到水槽。

| 时间 | 对应画面与声音 |
|---|---|
| 00:00 | 绿盖罐现状，认两片，欠六天 |
| 00:26 | 昨晚扣好的盖，黄色指示钮仍凸起 |
| 00:44 | 转身离开岛台，切到沙发旁，走、停、坐 |
| 00:56 | 手机上第一次播放，先听到呼噜 |
| 01:15 | 单手沿沙发垫摸索，另一只手留在腿上 |
| 01:23 | 手指在泵两侧合住，泵随后离开坐垫 |
| 01:38 | 一手扣盖，另一手扶罐 |
| 01:50 | 第一次试抽，灯亮，一直不停 |
| 02:04 | 翻转泵，胶圈上粘着红色果皮 |
| 02:18 | 第二次试抽，自动停机，两声提示 |
| 02:27 | 把刚才的声音和夜里那段放在一起比较 |
| 02:43 | 录音接着放 |

## 素材登记

| 编号 | 资产及地区 | 调用位置与限制 |
|---|---|---|
| KS02-JAR-01 · KS02-PUMP-01 · KS02-FOOD-01 | 复用无品牌干货罐、小型电动泵、苹果脆，通用室内道具 | props.h、timing.h。只配本套阀。按钮起落与工作声属剧情设定 |
| KS02H-RIG-01 · KS02H-SEAT-01 | 复用两位成年角色和客厅软垫 | people.h、portrait.h、arms.h、legs.h、seating.h。HM-006、HM-008 和 BP-001 的手形经匹配，服装、身形和握距沿用前版 |
| KS02T-STEP-01 | 离开岛台、走向沙发、落座与起身 | timing.h、legs.h。坐标按本套房屋及沙发尺寸，换场需要复测 |
| KS02T-REC-01 | 无字手机录音界面，图标适合多语言场景 | props.h、mix/wave.h。回放按录音电平每 10 毫秒采样，独立于现场对白。换录音重建波形 |
| KS02T-BOWL-01 | 无品牌家用釉碗、流水，现代住宅厨房 | props.h 的 basin()。与母版龙头坐标匹配 |
| KS02T-PEEL-01 | 果皮，日常零食场景 | props.h 的 evidence()，配合 arms.h 中另一人指尖的位置和扫动方向 |
| KS02T-SOUND-01 | 原创短乐句、拟音、手机录音、干净伴奏 | mix/sound.py、mix/bed.m4a、mix/*.flac。对白为普通话，中文另加在字幕层。授权说明见署名页 |

资产在本集目录登记，未写回母版。食物、餐具与录音设备没有品牌或地区标牌。影片没有对某款实物的保鲜时长、停机秒数或兼容型号作出承诺。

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
cd films/crisps-three
python -B dialog.py
python -B mix/sound.py
ffmpeg -v error -y -i "$B/score.wav" -c:a aac -b:a 112k mix/bed.m4a
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
bash build.sh
python -B review/scan.py
python -B review/footfall.py
python -B shoot.py stills
# 检查 B/frames 的接触、视线及布光，再逐帧渲染
python -B shoot.py
bash review/poster.sh
bash review/prepare.sh
python -B review/contacts.py
python -B review/camera_check.py
```

主时间线是 board.tsv 的第一列，第四和第五列给出每镜在旧版动作轨道上的起止秒数。剧本、口型、字幕、拟音和镜头按新时间线安排。换对白时先更新 script.tsv 和对应的 audio 文件。mix/sound.py 生成的波形会编译进手机模型，改过录音须在拍摄前再编译一次。

这次制作过程中局部补拍了第 660–709、838–875、980–1018、1825–1931 帧。review/pickups.py 在镜头边界拼合，并逐帧对照编码数据。当前源程序已包含补拍改动，新复拍可以直接按上面步骤整条输出。不同编码轮次不要求字节相同。

审片页为 /ep2-three/ 。download.mp4 以附件形式返回 film.mp4，shots.jpg 与 lines.txt 对应 review/cuts.jpg、review/lines.txt，story.txt 与 post.txt 对应 STORY.md、PUBLISH.md。服务端把这些路径映射完成后，运行 python -B review/web.py 并传入完整审片页 URL，再执行 python -B review/digest.py 与 python -B ../../skills/cinematic/gate.py . preview。参见[审片记录](REVIEW.md)。
