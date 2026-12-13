# 第七码头 / Pier 07

[播放 · 38.3 MB](https://lance-baba.github.io/all-movie/pier7/)　[省流 · 11.0 MB](https://lance-baba.github.io/all-movie/pier7/?lite=1)　[逐镜图表（含剧透）](review/REVIEW.md)　[制作与验收记录](WORKSHEET.md)

码头拆除前的最后一个夜班，靠岸铃响了三声。申请进港的白鹭号，二十年前就沉了。

原创虚构短片。普通话双人合成配音，中文字幕，原创配乐和拟音。页面使用原生 HTML 播放器和两份预渲染 MP4，便于手机按需加载和跳转。画面宽高为 960 × 480 和 672 × 336。播放文件单独保存在 [gh-pages 的 pier7 目录](https://github.com/lance-baba/all-movie/tree/d8caac0/pier7)。

## 从山地纪实换到海港悬疑

本片用[混合剪辑 1.0](https://github.com/lance-baba/all-movie/blob/hybrid-edit-v1.0.0/skills/hybrid-edit/SKILL.md)做一次跨题材验证。工程从 8c3775a 继续。计时以输出帧为准，静态图上的推镜、雨和亮灯仍计入静态。

| 180 秒成片 | 静态合成 | 三维实景模拟 | 动态图示 | 独立尾卡 | 总镜数 |
|---|---:|---:|---:|---:|---:|
| [二十天后见](../hybrid/README.md) | 30 镜 / 83.375 秒 | 24 镜 / 81.125 秒 | 4 镜 / 15.5 秒 | — | 58 |
| 第七码头 | 39 镜 / 114.875 秒 | 17 镜 / 50.625 秒 | 3 镜 / 12.75 秒 | 1 镜 / 1.75 秒 | 60 |

上一部需要跟着人走进山里。这一部要辨认说话的人、等候的孩子和两张相隔二十年的照片。把人物留给静态特写，动态镜头集中在距离和方向发生变化的地方。01:34.75 的鞋底接栈桥、01:57.75 的舵轮接俯拍转向，最适合检查这条规则是否管用。

| 项目 | 本片处理 | 下次可以怎么用 |
|---|---|---|
| 直接调用 | Atlas 风格校验和时间线检查、旧片网格与几何函数、雾噪声、Kokoro 单句合成、工作室渡船 | 保留版本与相对路径，替换故事和分镜 |
| 适配 | 上一部的镜头合成、画面后处理、乐器函数、字幕、双码率输出、手机播放与逐镜检查 | 核对素材编号、机位、对白落点和屏幕标注。渡船取自《等一分钟》，加舷窗和护栏后导出离线几何 |
| 新作 | 30 张情景图、2 张天空图、港区布景、双通道渲染的水面反射、船体转向与尾流、雷达、航迹、钟、港口音效和本片乐谱 | 留在分支。准备在不同的场景验证相同功能后再考虑共用 |

结论限于制作可行性。换题材后能用同一套选镜与输出步骤完成三分钟成片。两片都依赖有细节的静态底图。近景客舱和三维船体容积有落差，人物对话没有连续口型。特写连续性和场景建模仍需要逐片投入。没有统一工时统计或观众留存对照。

## 来源和版本

- [镜头与参数](timeline.json)、[锁文件](lock.json)、[台词及语速](script.json)、[音频起止](cues.json)。assets 下的 WebP 均为本片生成的 AI 图像，128、129 用于天空。未采用原视频片段或真人录音。
- [渡船](../../lib/ferry.js) 和仓库内 Three.js（MIT）。[Poly Haven 岩石贴图](../gongga/maps/source.json) 使用 CC0 的 rock_boulder_dry 漫反射图。音乐、铃、汽笛与天气声由 mix.py 合成。
- [Kokoro 1.1 中文](https://huggingface.co/hexgrad/Kokoro-82M-v1.1-zh) 模型卡标注 Apache 2.0。预设音色 60 与 28。模型和回转写工具不随工程分发。[下载和校验说明](../gongga/README.md)。

## 复现

使用当前分支的完整仓库。从 films/pier7 运行，需要 Python、Node.js、EGL、OpenGL 3.3、FFmpeg（libass、libx264）、ffprobe、Noto Sans/Serif CJK SC 和 Liberation Sans。先将 KOKORO 环境变量设为解压后的 kokoro-multi-lang-v1_1 目录。模型版本、图形驱动、字体与编码器差异会改变输出字节。

```sh
set -eu
python -m pip install numpy scipy Pillow moderngl glcontext sherpa-onnx==2.0.4
OUT=$(mktemp -d)
mkdir -p review
python plan.py
node hull.mjs "$OUT"
python sea.py "$OUT" test
python sea.py "$OUT" render
python compose.py "$OUT"
python voice.py "$KOKORO" "$OUT/speech"
python mix.py "$OUT"
sh finish.sh "$OUT"
python report.py "$OUT"
ffmpeg -v error -y -ss 1.25 -i "$OUT/take48.mp4" -frames:v 1 -quality 92 "$OUT/poster.webp"
cp index.html "$OUT/"
printf '%s\n' "$OUT"
```

plan.py 会重建 lock.json 和 timeline.json。检查这两份文件的 Git 差异可发现素材或参数漂移。单镜重拍可用 `python sea.py "$OUT" render S12`。静态图用 `python compose.py "$OUT" P115`，会更新所有使用该底图的分镜。重新生成配音后须重新混音、出片并运行逐镜检查。
