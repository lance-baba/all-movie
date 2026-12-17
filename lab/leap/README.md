# 一剑凌霄 · 初御

[播放 20 秒试拍](https://lance-baba.github.io/all-movie/first-ascent-hd/) · [直接下载 MP4](https://lance-baba.github.io/all-movie/first-ascent-hd/leap.mp4) · [前一轮静帧](../ascend/) · [天阙 1.0](../../lib/v10kit/)

一条时间线、一个三维场景、一个连续机位。采用天阙的渲染核心、山体、山殿、仙鹤及 skyroad 的角色与衣料系统。只提交程序化资产和试拍记录，无个人照片。分辨率 1280×720，24 fps，逐帧 4 次采样，适用范围为动作与运镜试拍。雾场采用 192×108×70 网格，细枝、远山和丝线的精度低于高清静帧。此目录不开放 batch 或正式收片。

| 时间 | 调度 | 复拍注意 |
|---|---|---|
| 0–4 秒 | 贴背起跑，越过倒竹，踏上崖缘 | 第一次小跳保持正常落地，脚下不能有剑 |
| 4–6.4 秒 | 加速离崖，镜头移到左后上方，视线下压 | 先露出落差，再从右下引入飞剑。前 2.4 秒用重力抛物线 |
| 6.4–9.3 秒 | 接住后继续下沉卸力，伸臂，摄影机从右肩绕到前方 | 保持同一座石桥的方向，镜头绕开头和手。眼位前移避免穿过角色 |
| 9.3–15.6 秒 | 第一人称侧倾下潜，穿桥拱，沿瀑布攀升，越过第二座桥 | 两段跨桥分别走桥下和桥上。第一人称时继续计算人物、风和衣摆 |
| 15.6–20 秒 | 先见天阙，随后摄影机退到背手的少年身后，扩大景别 | 背手动作在第一人称期间完成，最后揭示结果。持续飞行，不倒放 |

## 接剑的可读性

[旧版](https://lance-baba.github.io/all-movie/first-ascent/)的后摆与靴底在投影上重叠。新版镜头从 4.83 秒转向人物左侧，6.29 秒到达低位，再从 6.43 秒起沿弧线回到原轨迹，8.38 秒完全合流。只在这段改变水平距离、视线和高度，保持前后机位与动作时钟一致。

1. 第 149 帧先看清剑与靴之间的空隙。第 153 帧剑到靴下，6.39 秒鼓点紧随其后。
2. 第 154、158、165 帧检查光点有没有遮挡靴子，以及回稳时衣摆与剑的分离。后靴短时仍与衣料重叠。
3. 控制每帧镜头转角小于 2.5 度。用连续帧复核回正段，首轮只看接剑静帧遗漏了回旋过快的问题。
4. 播放页的半速回看只在 5.5 至 7.5 秒改变播放速率。视频保留原始的连续 24 fps。

## 复拍与验收

用同一编译工具链、CPU 指令集和 Embree 版本。在干净仓库的本目录所在提交运行。先按天阙的文档校准，原静帧批准只用于这条试拍。两次独立编译、19 个风险时刻各 6 个视图逐像素相符后才可继续。新镜头应重新审核所有视图，不能沿用 scope.json 的签名。

```bash
set -eu
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=$(mktemp -d)
bash lib/v10rc/start "$d/cal"
python -B lib/v10kit/verify.py --render
python -B lab/leap/build.py "$d/ref"
python -B lab/leap/probe.py "$d/ref"
mkdir "$d/clean"
git archive HEAD lab/leap lab/ascend lab/heaven lab/daylight lab/sky-gate films/skyroad lib/v10/vendor | tar -xf - -C "$d/clean"
(cd "$d/clean" && python -B lab/leap/build.py "$d/replay" && python -B lab/leap/probe.py "$d/replay")
python -B lib/v10rc/studio.py screen lab/leap --cache "$d"
# 检查 pNNN-0 至 pNNN-5 的正片、两种灰模、侧机位、去雾和小屏图
python -B lab/heaven/score/fetch.py "$d/bank"
python -B lab/leap/music.py "$d/bank" "$d/audio"
ffmpeg -v error -i "$d/audio/scene-raw.wav" -af loudnorm=I=-16:TP=-1.6:LRA=11 -ar 48000 "$d/score.wav"
python -B lib/v10rc/studio.py pilot lab/leap --cache "$d" --trials "$d/run" --shot 0
python -B lib/v10rc/studio.py check lab/leap --cache "$d" --trials "$d/run" --shot 0 --output "$d/review"
```

### 最容易漏掉的复拍问题

衣摆和袖口都记得上一帧的速度。直接按帧号抽取姿势，连续播放时衣服会变。首轮在第 48 帧被原始像素检查拦下。route.in 的 warm 路径从前一个时刻补算每一步衣料，只省去不需要输出的画面。换机位、单独抽帧或分段重渲染时都要保留这一步，不能将上一段的最后一张图当作物理状态。

程序从机位向周围发出 44 条近距离探测线，并在躯干高度检查 16 个方向。只用于定位风险，不能证明脚底、衣摆或每根头发都没有穿插。接触为动画约束，未求解全身刚体碰撞。

### 声音

使用[天阙乐器清单](../heaven/score/bank.json)中的 VSCO 2 CE（CC0）单音，古筝、风声、脚步和低频共鸣由程序生成。音乐与衣料都使用 24 fps 的动作时间。离崖后减少乐器，飞剑接身时恢复节拍，越桥后引入铜管。合成时复制原始视频流，逐帧解码并核验时间戳和锚点。
