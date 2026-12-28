# 就抱一下 · 24 秒竖屏高清版

[本地播放](film.mp4) · [剧本与配文](PUBLISH.md) · [审片](REVIEW.md)

基于 one-hug 第二版及 lab/embrace 婚房。D 指向原版缓存，含原始 tracer.h、letters、stage/volume.bin。B 指向另建的高清工作目录，分别链接 letters、stage/volume.bin。不要用同一个目录，以免覆盖原始着色代码。依赖 Embree 4、OpenMP、Noto Sans CJK、FFmpeg、Python、NumPy、SciPy、Pillow 与 Playwright。

确认环境变量 B、D 已导出，运行 bash run.sh 试拍。通过后运行 python encode.py 渲染 576 帧，再用 python check.py 和 python playback.py 检查。五条合成对白已保存在 audio 下。最终成片为 720×1280、24 fps。index.html 的下载按钮需同目录打包 one-hug-720.zip。
