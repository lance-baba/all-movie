# 二十天后见 · 三维动态版

[完整放映](https://lance-baba.github.io/all-movie/gongga/) · [省流放映](https://lance-baba.github.io/all-movie/gongga/?lite=1) · [静态叙事版](https://lance-baba.github.io/all-movie/twenty/) · [逐镜审片单](review/REVIEW.md)

开头问“背包找到了。人呢？” 红色背包的带子在风里动。两个月前，它和出发时的一句告别连在一起。回到发现背包的那一天，镜头向上退，直到山坡上的红色几乎消失。最后再听一次那句告别。

## 范围

- [参考讲述](https://www.bilibili.com/video/BV1imaN6tEK3/)来自神秘园。沿用静态版取材记录，复核了出发与搜寻段落。行程按本人视频中的估算叙述。片尾限定在原片记述范围，未独立核实实际路线、搜寻进展或原因。野人沟、两岔河和小贡嘎等字样用于说明故事，具体山形、天气时间、灯光、营帐和背包是示意。
- 新片没有使用原视频画面、声音或上一版 AI 场景图。普通话旁白使用预设合成音色朗读引语，没有模拟松客本人的声音。配乐、背扣、脚步、风雨和急流采用上一版音色函数重新编排。
- 共享库 film/gongga-motion 以 film/twenty-days 的 dcc3078 为影片起点。按 [cinematic](../../skills/cinematic/SKILL.md) 对照 AM-05.1 的站台逆光与设备层手电，运行原版锁和负例测试。室内灯光缓存不适用于雪山。这一版注册独立的户外实验场景，用 Python、ModernGL 和 GLSL 离线绘制。旧片及共享渲染器未改动。
- [镜头表](timeline.json) 共 37 镜，横幅 2∶1，24 fps，180 秒。用上游 film.validate 检查本片注册的场景与片长，用短测试表跑负例。AM-05.1-Gongga.1 是分支内编号。基准种子、影调参数沿用 AM-05.1，泛光简化为四点估计，快门按 180° 的相机屏幕速度估算，逐帧单次采样。水、布和粒子没有多时刻积分。
- 512 × 512 区域海拔来自 [Terrain Tiles](https://registry.opendata.aws/terrain-tiles/)，© [Mapzen contributors](https://github.com/tilezen/joerd/blob/master/docs/attribution.md)，转换步骤在 [上一版](../twenty/README.md)。新增亚网格岩脊、积雪和云雾。离线烘焙地平线阴影与天空遮蔽，基础几何为 256 × 256 网格。近景使用米制局部坐标，地表接触采用近似遮蔽。河面用流动噪声驱动顶点及泡沫，灯光用可移动的锥形光斑与雾散射。没有求解完整流体、衣料碰撞或室内的两次漫反射。
- 石材底色、法线与环境遮蔽来自 [Poly Haven Rock Boulder Dry](https://polyhaven.com/a/rock_boulder_dry)，[CC0](https://polyhaven.com/license)，来源及文件校验见 [maps/source.json](maps/source.json)。其余几何由本片生成。

## 中文旁白

选用 [Kokoro-82M-v1.1-zh](https://huggingface.co/hexgrad/Kokoro-82M-v1.1-zh)，[Kokoro 项目](https://github.com/hexgrad/kokoro) 与 [sherpa-onnx](https://github.com/k2-fsa/sherpa-onnx) 提供开源实现。模型卡标注 Apache 2.0。模型不随本仓库分发。[官方导出包](https://github.com/k2-fsa/sherpa-onnx/releases/download/tts-models/kokoro-multi-lang-v1_1.tar.bz2) SHA-256 为 b78e1ac42b852e839cceaafbe88f66806bf5860992d1d7b9a3f2ad1198427aed。

voice.py 的 sample 模式用相同句子测试九种音色。根据音高和时长选择男声 zm_011，编号 60。script.json 是每句的开始秒、文字和语速。修改后重新合成、混音再生成字卡，避免用旧声音。cues.json 来自音频实长。词典补充营地和野人沟。另用 [SenseVoice](https://github.com/k2-fsa/sherpa-onnx/releases/download/asr-models/sherpa-onnx-sense-voice-zh-en-ja-ko-yue-2024-07-17.tar.bz2) 回转写全部 35 句，修订开头和营地等句。识别仍有“夜人沟”“松克”等字词偏差，专名以字幕为准，未做真人听审。最短句间空隙 0.875 秒。

## 复现

Linux、Python 3.12、Mesa EGL、FFmpeg（libass、libx264、AAC）、Noto Sans / Serif CJK SC 和 Liberation Sans。进入本目录，将解压出的模型目录传给 voice.py。

```sh
python -m pip install numpy scipy Pillow moderngl glcontext sherpa-onnx==2.0.4
OUT="$(mktemp -d)"
(cd ../../lab/atlas && python film.py example.json --test)
python story.py
python bake.py "$OUT/bake"
python voice.py /path/to/kokoro-multi-lang-v1_1 "$OUT/speech" 60
python mix.py "$OUT"
python render.py "$OUT" 960
python verify.py "$OUT" 640
python shoot.py "$OUT" 960
sh finish.sh "$OUT"
python report.py "$OUT"
ffmpeg -i "$OUT/take02.mp4" -ss 3.13 -frames:v 1 -quality 89 "$OUT/poster.webp"
cp index.html "$OUT/"
```

shoot.py 最后可附从 0 起的镜号局部重拍。verify.py 对同机位关闭动态时间与降雨后重拍，联动开关不能证明每个独立光照分量正确。参考 [六对差异结果](review/tests.json)，pair 文件左为关闭、右为开启。重采误差为零。需要回转写时执行 `python recognize.py /path/to/sensevoice "$OUT/speech"`。浏览器播放页面只需 index.html、poster.webp、gongga.mp4、lite.mp4，托管端需支持 HTTP Range。

## 成片复核

- 对照[逐镜记录](review/REVIEW.md)检查 37 镜的起、中、末帧。开头从扣具退到空坡，第一次出现红色时埋下问题。G11–12 用帐内光源的熄灭表示时间跳跃。G16–18 转向急流，G21–22 切入搜寻，均用声音接过景别变化。G27 找到包，G32 拉升让人看清周围的空旷，G34 回到出发前。没有演绎失踪的具体过程。
- 首轮河道和搜寻机位有岩块挡住视线，重拍后重新检查前景。见[两组前后对照](review/rework.jpg)，左为初稿。约 01:18 的波峰高光有闪烁感，夜搜光束的起点缺少人物动作支撑。帐篷织物和背包扣具近看仍有模型感，远景个别云层有接缝。保留为单片实验，暂不作为已验收的全库写实标准。
- 两份 MP4 均完整解码，音画各 180 秒，4320 帧，综合响度 −15.5 LUFS。完整版 960 × 480，真峰值 −2.1 dBTP。省流版 672 × 336，真峰值 −3.8 dBTP。[文件校验](review/SHA256SUMS)。在 390 × 785 浏览器视口测试从省流切至完整版再切回，进度可接续。没有做 iPhone 真机长播、人工全片实时听审或独立盲评。
