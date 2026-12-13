# 二十天后见

[播放](https://lance-baba.github.io/all-movie/twenty/) · [轻量版](https://lance-baba.github.io/all-movie/twenty/?lite=1) · [下载 MP4](https://lance-baba.github.io/all-movie/twenty/twenty.mp4)

本片试验用环境、物件和声音表现画外的人。3 分钟，30 镜，中文字幕，无旁白。单片试验保留在独立分支，暂未通过另一题材的复用验证。

![成片每隔十五秒抽取一帧](review.jpg)

## 取材范围

依据[神秘园《松客小贡嘎失踪事件，花有重开日，但少年不可用得太满》](https://www.bilibili.com/video/BV1imaN6tEK3/)的画面和字幕整理。主要参考原片开头、约 05:15 至 06:00 的出发记录，以及约 06:00 至 07:33 的失联和搜寻时间线。引用出发时短句，数字改为中文。未使用原视频画面和录音。未独立核实事件或更新后续搜寻情况。

片中红背包、营地、饭桌、夜搜等是为本片制作的 AI 情景图。地形表示区域地貌，不能据此推断松客的具体路径。没有表现他失联后的个人经历，没有给未知的原因下结论。最后的两句是创作感想。

## 从成片复核剪辑

| 时间 | 叙事与判断 |
| --- | --- |
| 00:00–00:14 | 先看见沾水的扣具，2.8 秒切到碎石坡上的红点。观众先知道找到了包，再追问人在哪里。 |
| 00:14–01:02 | 用房间、打包声、山路、脚步和帐篷开口替代人物表演。三维地形帮助理解距离，风格变化明显，保留示意图标记。 |
| 01:02–01:25 | 云雾遮山后转雨，洪水近镜只留 1.5 秒。基础画面中的水没有真正流动，不能承担持续跟拍。 |
| 01:25–01:55.5 | 报警日期接空桌，再到夜搜和雨窗。时间变化主要靠字幕。头灯只变化亮度，第二次使用同一景别时能看出重复。 |
| 01:55.5–02:26 | 查看片中 114 至 117 秒的转场。雨窗淡出后回到开场石坡，此时才给日期。再接扣具、出发时的包，完成前后对应。背包外观是示意，跨视角不能作实物鉴定。 |
| 02:26–03:00 | 把出发时的一句话留给野花和山谷。最后 8 秒说明素材来源和故事边界。 |

建议复用的做法是让观众看到行动前后的变化，声音提供画外动作的时间线。若关键情节恰好是动作本身，或者需要清楚说明人物之间的位置关系，这个办法就不够用。20 张静态底图叠加重构图、光照、雾和降水，只有 3 个地形镜头使用三维网格。没有验证复杂表演、流水模拟或连续实拍质感。

## 验证记录

- 母片 H.264 / AAC，1024 × 480，24 fps，4320 帧，音画各 180 秒，34,925,752 字节。FFmpeg 完整解码，综合响度 −15.6 LUFS，真峰值 −1.4 dBTP。按每秒一帧检查所有镜头，个别转场加密抽查。没有逐帧人工审阅或完整主观听审。
- 轻量版约 7 MB，音频时钟驱动画面，需 WebGL 2。Chromium 软件渲染测试播放和暂停，跳到 10、35、101、119、176 秒，切换到 MP4 从 176 秒续播。检查了窄屏排版。尚未实测 iPhone。静态站点需支持 HTTP Range 才能可靠拖动进度条。
- 成片 SHA-256 为 `0b9458cf3afc2fe8063e0c8b38e14ae924319a4b82facc9dddbe6b092496f7fb`。

## 本地复现

Linux 需 EGL / Mesa、FFmpeg（含 x264、WebP）、Noto Sans CJK Regular 和 Noto Serif CJK Bold，字体路径见 render.py。在本目录执行以下命令。

```sh
python -m pip install numpy scipy Pillow moderngl glcontext
OUT="$(mktemp -d)"
python cut.py
python sound.py "$OUT/music.wav"
python render.py "$OUT" 0 180
sh mux.sh "$OUT"
python site.py "$OUT" "$OUT/site"
```

cut.py 定义镜头、时间、字幕，sound.py 合成乐器及环境音。render.py 与 play.js 使用同一套着色器。传给 render.py 的参数只有输出目录时只渲染分镜中点。site.py 生成字图、页面、海报、独立音轨与成片副本。

高程数据来自 [Terrain Tiles](https://registry.opendata.aws/terrain-tiles/) 的 Terrarium 瓦片，© [Mapzen contributors 和各上游数据提供方](https://github.com/tilezen/joerd/blob/master/docs/attribution.md)。已附处理后的 512 × 512 米制高程数组。若需重建，可下载 https://s3.amazonaws.com/elevation-tiles-prod/terrarium/11/{x}/{y}.png 的四个组合（x 取 1603 和 1604，y 取 846 和 847），文件名为 x-y.png，执行 `python prepare.py 瓦片目录`。
