# 妈，真拿不下了

[▶ 播放 20 秒竖屏短片](https://lance-baba.github.io/all-movie/oranges/?v=4) · [高清 MP4](https://lance-baba.github.io/all-movie/oranges/film.mp4) · [省流 MP4](https://lance-baba.github.io/all-movie/oranges/phone.mp4) · [无字封面](https://lance-baba.github.io/all-movie/oranges/cover.jpg)

**[标题、最终剧本和平台发布单](PUBLISH.md)**

《先别费劲》家庭轻喜剧。普通话，画面 9∶16。无片名卡和顶部说明。已提供发布文件，未代发到短视频平台。

|文件|用途|
|---|---|
|film.mp4|1080 × 1920，24 帧/秒，供发布和高清观看|
|phone.mp4|540 × 960，24 帧/秒，供低带宽观看|
|cover.jpg|从橙子递近箱口的镜头单独导出，不带标题或字幕|
|bed.m4a|同长度配乐和拟音，不含人声|
|draft.mp4|[已确认剧情和配音的 12 帧试片](https://lance-baba.github.io/all-movie/oranges/preview.html)，仅复用其 AAC 音轨|

高清版按 24 帧/秒重新计算人物动作、相机、光照和口型。480 帧均由三维渲染器生成。保留原定镜头时长，字幕按高清尺寸重排。对白使用千问的四种预设合成声线，动作声选用 Kenney 的 CC0 素材。

[拍摄单](WORKSHEET.md) · [对白时间轴](lines.json) · [声音来源](SOUND.md) · [首看验证](TEST.md) · [复核记录](REVIEW.md) · [逐镜抽查](review/actions.jpg)

## 复现

检出保留符号链接的完整制作分支。Linux 环境需要 C++17、OpenMP、Embree 4、Node、Python、NumPy、SciPy、Pillow、Noto CJK 和带 ffplay 的 FFmpeg。在本目录运行 `D="$(mktemp -d)" bash run.sh`。如有同一版本的室内光场，设置 ROOM_CACHE 复用缓存。口型用保存的录音重算。导出时从 draft.mp4 复制已确认的 AAC 数据包，视频只使用本次渲染的 1080p 画面。

[制作技能](../../skills/motion-comedy/SKILL.md) · [文件摘要](SHA256SUMS) · [技术记录](review/results.json)
