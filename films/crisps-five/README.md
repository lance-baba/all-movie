# 先别费劲 · 第二集《谁动了我的脆片？》五分钟导演版

[审片 MP4](film.mp4) · [82 镜头抽帧](review/cuts.jpg) · [分场对白](review/lines.txt) · [字幕](zh.srt) · [动作和声音署名](CREDITS.md)

出门野餐，车还有五分钟到。昨晚的一个脆响和今天少掉的半罐苹果干把两人带回沙发边。观众先看见现场，随后才听见辩解。桌边留给抽气泵两次完整的操作，听一遍漏气，再听一遍贴平后自动停机。盖子凹陷只能说明眼下密封，不能说明昨晚没人打开。罐子、颜色配对和指示灯属于剧中无品牌套装，仅用于演示干燥食品。

| 入点 | 场面 | 剪辑线索 |
|---|---|---|
| 00:00 | 昨晚的客厅 | 先听到脆响，后见人 |
| 00:18 | 玄关到厨房 | 野餐篮交代行程，三只罐子交代问题 |
| 01:03 | 窗台、咖啡机 | 空位让人物动起来 |
| 01:33 | 沙发 | 人坐下，线索从身后出现 |
| 02:16 | 昨晚的客厅 | 相同道具连接两段时间 |
| 02:37 | 岛台 | 两次启动，听出区别，插入胶圈特写 |
| 03:43 | 岛台两侧 | 同角度切换红绿两盖，再看罐底 |
| 04:18 | 昨晚、厨房、门口 | 用果片数量交代真相，喇叭催人出门 |

## 素材登记

沿用第二集 KS02-JAR-01、KS02-PUMP-01、KS02-FOOD-01。动作库 HM-006、HM-008 和 BP-001 提供部分手形与时序，身体、手腕、物品轨迹和指尖接触另排。角色及已核准布景保持原版本。场内没有对白文字，中文字幕在出片时叠加。

| 编号 | 说明 | 使用范围 | 入口 |
|---|---|---|---|
| KS02D-PACK-01 | 提篮、卷垫 | 通用住宅入口，无文字与商标 | props.h 中的 basket |
| KS02D-REMOTE-01 | 复用客厅遥控器 | 室内影音、野餐篮彩蛋 | home::remote |
| KS02D-SFX-01 | 按键、两次电机、车笛、配乐和室内环境 | 无对白的立体声底轨 | mix/sound.py、mix/bed.m4a |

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
cd films/crisps-five
python -B dialog.py
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
bash build.sh
python -B shoot.py stills
# 先看 B/frames 下的构图和接触，再跑动态
python -B shoot.py
python -B mix/sound.py
bash review/prepare.sh
python -B review/camera_check.py
```

时长 300 秒，4500 帧，横屏 15 fps，576 × 324 渲染后处理至 768 × 432。拍摄日志位于 B/full.log。此次仅补拍 1122 至 1169 帧再合并，最新机位已写回 camera.cpp，复拍可整片直出。不同压缩轮次的文件散列会变化。

审片页的下载入口对应同一视频，附上保存响应头。将 shots.jpg 和 lines.txt 分别映射到 review/cuts.jpg 和 review/lines.txt。执行 python -B review/web.py 加上页面地址，再执行 python -B review/digest.py 和 python -B ../../skills/cinematic/gate.py . preview。当前审片版没有替换九分钟原片。
