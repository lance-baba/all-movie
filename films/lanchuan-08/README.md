# 澜川 · Lightfield 08 城市复拍实验

[观看与滑动对照](https://lance-baba.github.io/all-movie/lanchuan-08/) · [同步对照，上原下新](https://lance-baba.github.io/all-movie/lanchuan-08/compare.mp4) · [实时开关](https://lance-baba.github.io/all-movie/lanchuan-08/live.html) · [原片源码](https://github.com/lance-baba/all-movie/tree/c054421/films/lanchuan)

复拍虚构城市，保留十镜、光向、24 fps、原 30 秒合成配乐和标题。两版有意改变了几何、照明和色彩，滑动图不宜用来判断单个算法的效果。单项检查请看[验收记录](REVIEW.md)。本片是预览实验，未获正式艺术放行。

[分镜](WORKSHEET.md) · [参数](profile.json) · [源码锁](lock.json) · [共享模块与适用范围](../../lib/lightfield08/README.md) · [技术证据](review/)

## 制作和复现

本仓库的 c054421 原片工程提供城市基础、配乐和播放器，8ea895e 提供光照求解器。无外部影像、模型、录音或生成底图。字形由系统安装的 Noto Serif CJK SC 和 DejaVu Sans 渲染，未分发字体文件。全程 JavaScript、GLSL、Python、EGL 和 FFmpeg。HTML 在设备上重建场景，可能因首次求解或性能不足而跳帧。

在本目录运行。需 Node、Python 3、moderngl、Pillow、numpy、支持 EGL 的 OpenGL 3.3、带 libass、libx264、libwebp 和 drawtext 的 FFmpeg。浏览器检查需要 Chromium 与 Python Playwright。原版 MP4 取自原片路径，compare.py 会核对其哈希以及两版音轨。

```sh
set -eu
out=$(mktemp -d)
python ../../skills/cinematic/gate.py . plan
python build.py "$out"
node export.mjs "$out/src"
python switches.py "$out"
python draw.py "$out" 1664 film film 0 720
python finish.py "$out"
python audit.py "$out/site"
python frames.py "$out"
curl -fSL https://lance-baba.github.io/all-movie/lanchuan/lanchuan.mp4 -o "$out/original.mp4"
python compare.py "$out" "$out/original.mp4"
python check.py "$out/site" live
python check.py "$out/site"
python ../../skills/cinematic/gate.py . preview
```

计划检查读取仓库随附的锁。plan.py 专用于审核过改动后生成下一版锁，依赖原片提交。不要在常规复现中自动重写。每轮都使用空输出目录，避免旧帧残留。SHA256SUMS 只对应本次发布，其他驱动和编码器可能产生不同字节。验收脚本读取本次留档，复拍其他版本请更新其证据和结果。
