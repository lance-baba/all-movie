# 就擦这一块 · 720p 定稿
[播放](https://lance-baba.github.io/all-movie/tile-motion-720/) · [下载](https://lance-baba.github.io/all-movie/tile-motion-720/tile-motion-720.zip) · [剧本与发布文案](PUBLISH.md) · [第二版试拍](../tile-motion/)

按第二版 22 秒时间轴在原三维场景逐帧渲染。机位切换、字幕、配音和情节不变。渲染器按 24 Hz 求姿态与清洁轨迹，嘴型跟随同一条声音的 24 Hz 振幅包络。音源跳过试拍一稿留存的 3.wav。使用逐帧管道，避免写入约 1.46 GB 的中间图。

## 复现
从仓库根目录运行 `python lib/v09/verify.py`。在本片目录设置绝对路径 D 指向精修厨房构建目录，包含 tracer.h、letters 和 3/volume.bin，B 指向独立的可写输出目录。需要 Embree 4、支持 OpenMP 的 g++、FFmpeg、Noto CJK、numpy、scipy、Pillow、Playwright 和 Chromium。

1. 创建 B，运行 `python sound.py`。复现已锁版本用 `python ../../skills/cinematic/gate.py . plan`，仅修改源码时重新评估并用 `python plan.py` 更新锁。
2. 运行 `python shoot.py 52 156 260 319 376 456 514` 编译并复核关键帧。不要在空间有限时直接无参数运行 shoot.py。
3. 运行 `python encode.py` 调用上一步的渲染器并输出 film.mp4、cover.jpg。运行 `python check.py`，用 `python playback.py` 检查手机视口。网页部署时从该 MP4 另打包 tile-motion-720.zip。
4. `sha256sum -c SHA256SUMS` 用于核查原交付版本。重渲后需重新审核，原记录不能用于不同文件。
