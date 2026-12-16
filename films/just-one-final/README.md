# 《就吹一个》高清版

[手机播放与高清下载](https://lance-baba.github.io/all-movie/just-one-final/) · [逐镜剧本与快手文案](PUBLISH.md) · [复核记录](REVIEW.md)

[13 秒版](../just-one/)先交代了为什么用泵。[23 秒版](../just-one-more/)补了疲惫、连续操作和收泵时的反应。本次完整保留手吹段，电泵镜头只留绿、红、黄三次。原时间轴 11 到 16.5 秒按 1.2 倍重采样，原 17.5 秒开始的拱门和结尾接到第 374 帧，恢复原速。音效与音乐跟随动作，对白不变速。

本片直接渲染 506 张 1080 × 1920 帧，每秒 24 帧。film.mp4 为高清片，phone.mp4 为 540 × 960 省流版，cover.jpg 为无字竖封面，bed.m4a 为不含对白的音乐与拟音。

![逐镜缩略图](sheet.jpg)

## 复现

在本分支按仓库说明准备 Cinema 工具链。从仓库根目录运行如下命令，D 指向新的缓存目录。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
D=/tmp/balloons-rebuild bash films/just-one-final/run.sh
```

可设置 ROOM_CACHE 复用同版本公寓光场。混音默认读取保留的四句 WAV，talk.py 与 encore.py 仅作 Qwen3-TTS 预设声线选角记录。Kenney 拟音见 audio/foley/license.txt。改拍后重新检查关键帧，复核记录只绑定现有交付摘要。
