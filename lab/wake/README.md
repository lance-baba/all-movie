# 一剑凌霄Ⅱ · 天外有天 — 惊鲲 · 钟鸣版

[钟鸣版](https://lance-baba.github.io/all-movie/sky-chime/) · [前版](https://lance-baba.github.io/all-movie/sky-wake/) · [对照](../beyond/) · [第一部](../ascentfilm/)

独立的 16:9 动态试拍，未定稿。基线 89e9c15，复用同一条 37 秒摄影路径、起伏山体、宫殿、御剑角色和布料积分。开头三秒散剑向朱凤聚拢，出门后一次强振翅推开水雾。让观众跟随从凤尾分出的金色光束，穿桥擦响悬钟、惊散群鹤，再俯冲到巨眼旁。随后才看清山城的全貌。画面全部用代码生成，无底图或视频素材。

## 动作和风险时刻

- 0–6.8 秒。用蓝衣、门柱、屋檐判断相对速度。保护凤凰头冠与主角的分离。散剑和羽片是两组几何体，尚未逐剑绑定。
- 6.8–12 秒。7.79 秒扬翼，8.14 秒开始下压。gust.in 的 impact 按离翼心的距离传播，速度每秒 96 个场景单位。悬云以密度场割出通道，水束沿高度加权弯曲，飞沫放大偏移，灯阵按各自锚点倾斜并回摆。天河端部仍固定。此处模拟的是局部云堤，远景底部的整片云海没有被移走。属于程序化形变，未做流体解算。
- 9.2–21.97 秒。emberWake 以世界坐标样条描绘羽火，带分散尾迹。重点复查 14–16 秒桥下近身、19–21 秒人物与尾迹交叠。
- 约 21–23 秒。skin.in 让金色纹路沿鲸皮逼近眼窝。blink 的上下眼睑贴着原有角膜张开，瞳孔随之收缩。鲸躯与背城仍为固定姿态。
- 23–37 秒。沿眼侧退出，逐渐看到鳍、城、云层、鹤群与全身。末端两侧山体有柱形重复。静态避碰抽查相机和人物原点周围 1.6 米，不代表每根羽毛、灯、流火和衣摆均无相交。

## 可重放步骤

从本分支完整检出，使用与第一部一致的 Linux x86-64、Embree 4、GCC、FFmpeg、Python 和科学计算依赖。原版 V10 三景校准与仙侠基准先运行。单音来自制作库指定的 VSCO 2 CE，按 bank.json 校验。music.py 重编管弦乐并合成筝、风压、铃声和鲸鸣。声音非现场录音。

```bash
set -eu
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=$(mktemp -d)
bash lib/v10rc/start "$d/base"
python -B lib/v10kit/verify.py --render
python -B lab/ascentfilm/verify_final.py --render
for k in ref replay; do
  python -B lab/wake/build.py "$d/$k"
  ROUTE=1 "$d/$k/heaven" 1280 4 2>"$d/$k/route"
  python -B lab/wake/probe.py "$d/$k"
done
python -B lib/v10rc/studio.py screen lab/wake --cache "$d"
python -B lab/heaven/score/fetch.py "$d/bank"
python -B lab/wake/music.py "$d/bank" "$d/music"
ffmpeg -v error -i "$d/music/scene-raw.wav" -af loudnorm=I=-16:TP=-1.9:LRA=11 -ar 48000 "$d/score.wav"
python -B lib/v10rc/studio.py pilot lab/wake --cache "$d" --trials "$d/run" --shot 0
python -B lib/v10rc/studio.py check lab/wake --cache "$d" --trials "$d/run" --shot 0 --output "$d/web"
cp lab/wake/index.html "$d/web/"
```

只接入单镜头 screen、pilot 和 check。两次独立构建的机位、28 个检查点各 6 种视图需一致，核对 scope.json 的本次静帧审查记录，逐帧从第零帧积分。check 比对未压缩锚点及封装前后视频流，验证解码画面、时间戳、音频和路线。若改动场景、调整动作或更换工具链导致摘要不同，须重新检查。这个试拍入口不能给其他项目或发行母版签核。

### 修订与验收

旧镜头让剑尖沿相机视线的水平投影朝前。用实际人物位置作差，发现 17.13–21.17 秒和 22.96 秒之后存在倒飞。镜头平滑、角色始终在视野内，两项都不能证明飞行方向正确。

保留摄影和人物位置曲线。riderAt 在前后 75 毫秒取样，按位移构造人物、布料与剑的共同坐标轴，竖向斜率取 56% 以免人物在俯冲时过度前倾。check.py 对每次位移与首尾两帧的剑尖方向分别做点积，归一化后最低值须大于 0.9。朝向相机时剑身投影变短。该验收限此段持续前飞的镜头。

金羽于 15.30 秒擦钟，钟沿发光，钟身摆动，火星散开。鹤群按距离先后升起。钟声有绵长低音与错开的回声，翅声从两侧掠过。为定时编排，未解算刚体碰撞。动态为 720p 每像素 4 次采样。
