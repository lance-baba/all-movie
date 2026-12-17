# 一剑凌霄 · 云上天阙

[网络定稿](https://lance-baba.github.io/all-movie/ascent-cloud/) · [MP4](https://lance-baba.github.io/all-movie/ascent-cloud/leap.mp4) · [接剑试拍](../leap/)

[复用手册](REUSE.md) · [定稿指纹](final.json) · 固定标签 `ascent-cloud-v1`

原 MP4 保持不变。运行 `python -B lab/ascentfilm/verify_final.py --movie 文件路径` 核对下载文件，另加 `--render` 可从头编译复查六帧。定稿状态单独保存在 final.json，原试拍历史和门禁记录保留。

40 秒，1280×720，24 fps，960 个不同的三维渲染帧，每像素 4 采样。声音含 CC0 单音重编的乐队、合成筝、脚步、风和龙吟，无对白。沿用天阙的程序化资产，不读人物照片、视频或图片底板。编译时在独立目录拼接代码，未改写天阙基线。

| 秒 | 镜头 | 复拍时要看 |
|---|---|---|
| 0–6 | 稻草屋与篱笆之间背跟 | 灯火、雾、脚步相位，村末不能封死小路 |
| 6–12 | 从竹林跃过倒竹 | 第一次跃起必须落地，崖边仍无剑 |
| 12–17 | 腾空、接剑、越过右肩 | 先看到靴与剑的空隙，14.37 秒剑托住脚，随后才有鼓点和粒子 |
| 17–25 | 俯冲、过桥、沿瀑布攀升 | 第一人称保留剑尖，桥拱和山道之间有连续参照 |
| 25–34 | 青龙横掠、沉入云谷、随鹤上升 | 先看宫阁与龙的比例，再让龙身扫过上沿。禁止正面硬切和重置风场 |
| 34–40 | 主殿显现、背手收尾 | 让观众先看到目的地，再从肩侧退到全景 |

## 在干净仓库中复拍

使用天阙 1.0 同款 Linux 工具链。在仓库根目录运行，准备至少 3 GiB 暂存空间。播放页沿用初御播放器，半速回看只改变 13.5–15.5 秒的播放速度。

```bash
set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4
d=$(mktemp -d)
bash lib/v10rc/start "$d/cal"
python -B lib/v10kit/verify.py --render
python -B lab/ascentfilm/build.py "$d/ref"
mkdir "$d/clean"
git archive HEAD lab/ascentfilm lab/ascend lab/heaven lab/daylight lab/sky-gate films/skyroad lib/v10/vendor | tar -xf - -C "$d/clean"
(cd "$d/clean" && python -B lab/ascentfilm/build.py "$d/replay")
PATH_ONLY=1 "$d/ref/heaven" 1280 4 {0..959} 2>"$d/path"
python -B lab/ascentfilm/pathcheck.py "$d/path"
python -B lab/ascentfilm/probe.py "$d/ref"
(cd "$d/clean" && python -B lab/ascentfilm/probe.py "$d/replay")
python -B lib/v10rc/studio.py screen lab/ascentfilm --cache "$d"
python -B lab/heaven/score/fetch.py "$d/bank"
python -B lab/ascentfilm/music.py "$d/bank" "$d/audio"
ffmpeg -v error -i "$d/audio/scene-raw.wav" -af loudnorm=I=-16:TP=-1.7:LRA=11 -ar 48000 "$d/score.wav"
python -B lib/v10rc/studio.py pilot lab/ascentfilm --cache "$d" --trials "$d/run" --shot 0
python -B lib/v10rc/studio.py check lab/ascentfilm --cache "$d" --trials "$d/run" --shot 0 --output "$d/review"
```

## 检查范围

局部动画时间比影片时间少 8 秒。龙沿原先的脊线做侧向穿越，模型在画外开始计算。镜头防碰撞和脊线最短距离是风险提示，不能证明每根鬃毛都不穿插。初御服装需从零开始逐帧积分，直接跳到接剑帧会改变结果。关键图包含正片、两种灰模、偏移机位、去雾图及小屏图。新镜头需要独立验证，不沿用本片的 scope.json。

此目录只开放独立的 screen、pilot、check 流程。检查包括画面锚点、连续运动、解码、封装前后视频流、立体声峰值与时长。本次网络定稿与 V9.5 的 2:1 发行母版分开，未给全库开启批量收片权限。

本次全片记录见 metrics.json。成片用 FFmpeg 按正常速度解码，画面按时间抽帧检查，用户已看完全片并确认定稿，制作方未另做人工全片试听。混音测得 -13.5 LUFS，真峰值 -1.6 dB。镜头至龙脊最近约 23.2 米。远端逆光会削弱龙身与云海的对比度。
