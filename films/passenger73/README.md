# 第七十三位乘客

[观看完整审片版](https://lance-baba.github.io/all-movie/passenger73/) · [高清 MP4](https://lance-baba.github.io/all-movie/passenger73/passenger73.mp4) · [省流 MP4](https://lance-baba.github.io/all-movie/passenger73/lite.mp4)

七十二人，全员登艇。气闸外却响起三下敲门声。

原创虚构科幻，180 秒，41 镜，24 fps，2:1。主画面 1280 × 640，省流版 896 × 448。页面默认省流，可切换或按 30 秒单独看。两条整片各自连续混音，分段版在六个镜头边界拆开，独立播放会打断音乐或跨切点的旁白。建议第一次连续看完。网页播放预渲染文件，手机不承担光追计算。

[开工表及分镜](WORKSHEET.md) · [复查记录，含剧透](REVIEW.md) · [V09 正式基线](../../lib/v09) · [逐镜帧号和亮度记录](review/shots.tsv)

## 来源与范围

- 本片纯代码三维。C++17、OpenMP 和 Embree 4 进行 CPU 光线求交，Python 生产调度、程序音乐、拟音、混音及字幕，FFmpeg 完成后期。未用 Blender、外部三维模型、实拍、生成图或视频转绘。远处星球和环由公式计算到方向缓存。舱门、抓手、灯态、数字、人物替身小九和飞船均由片内代码构造。舱内标识用 Liberation Sans Bold 栅格化，中文字幕用 Noto Sans CJK SC。两款系统字形按 SIL OFL 使用，仓库不分发字体。
- 中文旁白用 [Kokoro 多语言 v1.1 模型包](https://github.com/k2-fsa/sherpa-onnx/releases/download/tts-models/kokoro-multi-lang-v1_1.tar.bz2) 的预设音色 zm_011，sid 60。使用 sherpa-onnx 推理，模型包附 Apache 2.0 许可。不是声音克隆。回转写可选用 [SenseVoice](https://github.com/k2-fsa/sherpa-onnx/releases/tag/asr-models)。工程不含模型权重。使用预训练模型的环节为语音合成和核对。
- [V09 版本](https://github.com/lance-baba/all-movie/tree/cinematic-v09)锁定生产方法和参照资产。此片是独立的轨道布景适配，局部代码不自动写回公共模块。

## 重建

在本目录运行。Linux，g++，Embree 4 的头文件和 libembree4.so.4，FFmpeg 带 libass 与 libx264，ffprobe，两款字体，Chromium 与 Python Playwright。本次使用 NumPy 2.3.5、SciPy 1.17.0、Pillow 13.0.0 和 sherpa-onnx 2.0.4。KOKORO 指向上方模型解包目录。D 应为本次生产独占的绝对路径。留出约 2 GB。

```bash
set -eu
export D=$(mktemp -d)
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
export KOKORO=/path/to/kokoro-multi-lang-v1_1
python ../../lib/v09/verify.py
python ../../skills/cinematic/gate.py . plan
python paper.py
python voice.py
bash compile.sh
bash pilot.sh
bash reverse.sh
python boards.py "$D/look.bin" "$D/boards.webp"
python ../../skills/cinematic/gate.py . plan
```

先核对关键帧、反向机位和三对试拍。变更会引起锁版失败时先复查差异。freeze.py 仅供确认新版本后另存锁使用。现版复拍禁止直接刷新锁。继续前检查 review/post.sha256，另在工作副本保存本次复验产物。

```bash
sha256sum -c review/post.sha256
python switches.py
python shoot.py >"$D/renderlog" 2>&1
python sound.py
(cd "$D" && sha256sum -c "$OLDPWD/review/sources.sha256")
python captions.py
python encode.py 0 6
python mux.py
python frames.py 0 6
python audit.py
python timecheck.py
python mobile.py
```

复查 6 组首中末帧、切点前后动作、声画和字幕。SHA256SUMS 约束本次交付文件。不同处理器、字体、编码器或语音推理版本可能产生不同字节。对原交付文件运行 python validate.py 复验。另版在独立目录保存新清单与审核记录，勿沿用原签核。检查各阶段用 python ../../skills/cinematic/gate.py . 后接 plan、preview、release 或 library。

## iPhone 兼容性修订

线上使用 [兼容版清单](review/compatible.sha256)。原 SHA256SUMS 及审片日志对应初版。重建初版后运行 bash compatibility.sh，发布 D 下 compatible 目录。将八个文件 H.264 SPS 的 Level 6.2 改为 3.1，时钟从 24576/1 调整到 48/1，对应 24 fps。网页为媒体地址加版本号以绕开旧缓存。无重编码，保留原有直链。

复核方式为 ffprobe 检查级别和帧数，trace_headers 检查每条码流的 SPS，用 FFmpeg streamhash 对比解码后音视频。移动端 Chromium 无法替代 iOS 真机测试。
