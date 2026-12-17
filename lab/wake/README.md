# 一剑凌霄Ⅱ · 天外有天 — 惊鲲

[连续试拍](https://lance-baba.github.io/all-movie/sky-wake/) · [对照](../beyond/) · [第一部](../ascentfilm/)

独立的 16:9 动态试拍，未定稿。基线 89e9c15，复用同一条 37 秒摄影路径、起伏山体、宫殿、御剑角色和布料积分。开头三秒散剑向朱凤聚拢，出门后一次强振翅推开水雾。让观众跟随从凤尾分出的金色光束，越过桥面，俯冲到巨眼旁。随后才看清山城的全貌。画面全部用代码生成，无底图或视频素材。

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

只接入单镜头 screen、pilot 和 check。两次独立构建的机位、23 个检查点各 6 种视图需一致，核对 scope.json 的本次静帧审查记录，逐帧从第零帧积分。check 比对未压缩锚点及封装前后视频流，验证解码画面、时间戳、音频和路线。若改动场景、调整动作或更换工具链导致摘要不同，须重新检查。这个试拍入口不能给其他项目或发行母版签核。

### 动态试拍复核

全长 37 秒，720p24，888 帧按原速解码通过。8.1 秒处气浪段声音达到局部强点，21.38 至 22.77 秒眼睑张开，23.1 秒附近出现第二段声音强点。全片实测 -15.4 LUFS，真峰值 -1.7 dBTP。机器数据见 metrics.json。

按试拍标准通过。5.67 秒前景剑身在一帧内遮过腿部，保留快速掠镜，正式版应再控制贴镜亮度。灯阵靠画缘，分云集中在航道，云鲲苏醒主要靠眼睑与皮肤亮纹。静帧和动态沿用同一场景，动态采用每像素 4 次采样，未达到 1600×900 每像素 9 次采样的单幅规格。
