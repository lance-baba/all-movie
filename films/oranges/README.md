# 妈，真拿不下了

[▶ 打开手机审片页](https://lance-baba.github.io/all-movie/oranges/?v=3) · [直接播放 MP4](https://lance-baba.github.io/all-movie/oranges/draft.mp4?v=3)

20 秒，普通话，单版极速试片。请先按平时的观看习惯看一次。片尾问题只在浏览器里显示，不收集回答。剧情已确认，封面和正片均无片名。未在短视频平台投放。

**[单独打开剧本、标题与平台发布单](PUBLISH.md)**

[拍前编排](WORKSHEET.md) · [对白时间轴](lines.json) · [首看验证](TEST.md) · [审片记录](REVIEW.md) · [逐镜抽查](review/actions.jpg) · [制作技能](../../skills/motion-comedy/SKILL.md)

全片 240 帧使用代码逐帧渲染，沿用《爸，笑一个》的角色造型与已审室内光场。改用日常衣装和新表演。行李箱、网兜、橙子、纸箱、门与人物均在三维场景中。新版采用 Qwen3-TTS 预设声线、Kenney 的 CC0 动作音和原创音乐。见[声音来源、声线和复现说明](SOUND.md)。

在检出完整分支且保留符号链接的 Linux 环境中，安装 C++17、OpenMP、Embree 4、Node、Python、NumPy、SciPy、Pillow、Noto CJK 和含 ffplay 的 FFmpeg。进入本目录运行 `D="$(mktemp -d)" bash run.sh`。如有同版本室内灯光缓存，可设置 ROOM_CACHE 复用。默认使用留存的 WAV。调整镜头或音频后，先复查编排、关键帧，再用 `python plan.py` 更新制作清单。preview 只说明通过技术预览检查。
