# 就吹一个

[手机观看 23 秒极速试片](https://lance-baba.github.io/all-movie/just-one-more/) · [剧本与快手发布资料](PUBLISH.md) · [审片记录](REVIEW.md)

270 × 480，12 fps。没有开场标题。验证人工换气、连续充气与护泵的前后反差。未定稿，未向短视频平台投稿。

![镜头表](sheet.jpg)

沿用本分支 oranges 的室内场景与工具链。先在仓库根运行 python lib/v09/verify.py 和 python lib/cinema/verify.py。设 D 为独立空缓存目录，运行 bash films/just-one-more/run.sh。ROOM_CACHE 可选，使用同版本公寓烘焙缓存。默认使用已存对白，不需下载语音模型。talk.py 和 encore.py 仅用于另行试音，使用 Qwen3-TTS 官方预设声线。拟音授权见 audio/foley/license.txt。改镜头后需重跑 plan.py，先检查关键帧再批渲染。
