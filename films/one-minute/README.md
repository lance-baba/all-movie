# 等一分钟 · 作品工程

188 秒，39 镜，37 句台词。包含父女模型、两套面部拟合、服装、发型、舱景、渡船、道具、剪辑、字幕、程序配乐与音效。看 [制作技能](../../skills/one-minute/SKILL.md) 和 [许可说明](NOTICE.md)。

## 从克隆到审片

在仓库根目录运行。推荐 Linux、Python 3.11+、FFmpeg 及 ffprobe，中文字体 Noto Sans CJK SC 和 Noto Serif CJK SC。

```sh
cd films/one-minute
python -m pip install -r requirements.txt
python minute/live.py
python verify.py
```

直接打开 dist/live/minute.html。也可用 python -m http.server 3000 --bind 127.0.0.1 --directory dist/live 测试分文件版。浏览器需要 WebGL 2、DecompressionStream 和 AAC。验证脚本使用 /usr/bin/chromium 并在离线模式下播放、暂停、抽查每镜中点，截图保存在 dist/live。只对可信本地代码使用此无沙箱测试。

默认带字幕、音乐、环境音，无对白录音。保留原来的音量包络，所以人物仍做口型。若需声音，把授权的单声道 16 位 PCM WAV 按 0.wav 至 36.wav 放在 minute/voices 下，按录音时长更新 minute/vo.json 第四列，依次运行 python minute/speech.py 和 python minute/live.py。原版会对父亲和女儿应用不同的变速和滤波。若已有混好的 188 秒、24 kHz 单声道对白，可直接放在 minute/speech.wav，需与原时间码一致。独立保存不同声音版本，避免误用旧文件。

可选的 voices.py 使用 sherpa-onnx 和 VOICEDIR 指定的外部 vits-zh-aishell3 模型。确认授权后在干净副本运行 python minute/voices.py，再按前述步骤处理。它会替换单句录音和 vo.json。原配音模型和音频未随库发布。

## 离线成片与复用

在同一目录运行 bash minute/build.sh。需 Chromium、FFmpeg 的 libass 和 libx264 支持。人物按每秒 12 帧、桌面道具按 6 帧采样，海面和电台使用 minute/broll 的既有无字帧。合成为 1280×640、24 fps。dist/video 存放字幕和 MP4。重建前先移走 dist/frames，避免混入旧帧。完整逐帧渲染较慢。静态背景板和头发未做物理模拟。

预先拟合的资产已随包提供。重做拟合时在工程副本安装 three@0.170.0，执行 node identity/mesh.mjs 再运行 python identity/fit.py。备份原 fit 和 dn 文件。调整小满发型见 [发束参数](groom/README.md)。该工程是可独立构建的影片样例，尚未转成根目录渡船分镜 API 的通用插件。
