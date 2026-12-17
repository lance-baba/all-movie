# 一剑凌霄Ⅱ · 天外有天 — 惊鲲 · 网络正式版

[正式版](https://lance-baba.github.io/all-movie/skyfire/) · [原片下载](https://lance-baba.github.io/all-movie/skyfire/wake.mp4) · [钟鸣版](https://lance-baba.github.io/all-movie/sky-chime/) · [前版](https://lance-baba.github.io/all-movie/sky-wake/) · [对照](../beyond/) · [第一部](../ascentfilm/)

37 秒网络版，1280×720、24 fps，888 幅独立三维渲染，立体声。承接钟鸣版 314028e，复用同一条 37 秒摄影路径、起伏山体、宫殿、御剑角色和布料积分。开头三秒散剑向朱凤聚拢，出门后一次强振翅推开水雾。让观众跟随从凤尾分出的金色光束，穿桥擦响悬钟、惊散群鹤，再俯冲到巨眼旁。随后才看清山城的全貌。画面全部用代码生成，无底图或视频素材。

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
  CLEAR=1 "$d/$k/heaven" 1280 4 2>"$d/$k/clear"
  ROUTE=1 "$d/$k/heaven" 1280 4 2>"$d/$k/route"
  python -B lab/wake/probe.py "$d/$k"
done
python -B lib/v10rc/studio.py screen lab/wake --cache "$d"
python -B lab/heaven/score/fetch.py "$d/bank"
python -B lab/wake/music.py "$d/bank" "$d/music"
ffmpeg -v error -i "$d/music/scene-raw.wav" -af loudnorm=I=-16:TP=-1.9:LRA=11 -ar 48000 "$d/score.wav"
python -B lib/v10rc/studio.py pilot lab/wake --cache "$d" --trials "$d/run" --shot 0
python -B lib/v10rc/studio.py check lab/wake --cache "$d" --trials "$d/run" --shot 0 --output "$d/web"
# 同一版输入、画面、声音、复核记录和文件摘要全部一致时，可重复导出。
python -B lab/wake/web_export.py "$d" "$d/release"
python -B lab/wake/verify_final.py --movie "$d/release/wake.mp4" --render
```

渲染与查验接入单镜头 screen、pilot 和 check。两次独立构建的机位、36 个检查点各 6 种视图需一致，核对 scope.json 的本次静帧审查记录，逐帧从第零帧积分。check 比对未压缩锚点及封装前后视频流，验证解码画面、时间戳、音频和路线。若改动场景、调整动作或更换工具链导致摘要不同，须重新检查。本片沿用第一部 16:9 网络版流程。独立导出工具只验证本片 final.json 固定的成片，不改全库批量门禁和 2:1 发行母版规则。不同机器复拍时耗时会变化，核对画面和声音时不比较耗时。

### 修订与验收

旧镜头让剑尖沿相机视线的水平投影朝前。用实际人物位置作差，发现 17.13–21.17 秒和 22.96 秒之后存在倒飞。镜头平滑、角色始终在视野内，两项都不能证明飞行方向正确。

保留摄影和人物位置曲线。riderAt 在前后 75 毫秒取样，按位移构造人物、布料与剑的共同坐标轴，竖向斜率取 56% 以免人物在俯冲时过度前倾。check.py 对每次位移与首尾两帧的剑尖方向分别做点积，归一化后最低值须大于 0.9。朝向相机时剑身投影变短。该验收限此段持续前飞的镜头。

金羽于 15.30 秒擦钟，钟沿发光，钟身摆动，火星散开。鹤群按距离先后升起。钟声有绵长低音与错开的回声，翅声从两侧掠过。为定时编排，未解算刚体碰撞。动态为 720p 每像素 4 次采样。

### 凤凰与布景

原版剑雨伸到门廊内，部分尾羽和地形相交，翅膀又扫过门柱与邻近建筑。镜头中心四周的射线检测遗漏了这些位置。现在凤凰在门外成形，侧殿后移，门内剑群于 4.45 秒前收束，门口横穿的鹤群移除。保留原片摄影路线、云鲲、撞钟、山城远景。

振翅主拍位于 1.88、3.54、5.16、6.57、8.16、9.68、10.89 秒。抬翼时向后折，压翼时展宽。翼尖比肩根滞后约四帧，胸部有起落，尾羽跟随。配器在最初四次下压加入风声，8 秒处的主拍带动云和天河。

CLEAR 模式从零推进 288 帧。contact.in 沿角色、凤凰和汇聚剑群的三角形边测试不透明静态几何，同时检查羽翼和剑群到角色原点的 6 米安全间距。命中会阻止 pilot。它不覆盖运动物体彼此之间、体积雾、振翅飞灰或两帧间的连续碰撞。羽毛展开采用分段形变，适用于本镜位的法术凤凰，不能据此承诺生物特写和任意角度均通过。

### 网络版复核

原速解码 888 帧，画面以全片时间序列和风险帧抽查，声音用时点和响度检查，未作人工全片试听。实测 -15.4 LUFS、真峰 -1.9 dBTP。两次独立检查的开场 288 帧静态相交计数均为零。887 次位移对应的前向点积最小值 0.961252。36 个采样时刻各查 6 种视图。正式版指纹见 final.json，参考环境的六帧复拍与本片的 36 帧核对分别执行。成片中背阴岩壁前的鹤群对比度仍低，云鲲的动作主要在眼睑和发光纹路。
