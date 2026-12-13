# 先别费劲 02 · 就拧两颗螺丝

播放 two.mp4，或先看 screws.gif（5–11 秒，静音）。storyboard.pdf 是配图分镜，编排.md 保留制作前写下的节拍。[拍前技能](../../../skills/comedy-prep/SKILL.md) 是本项目内的拍前技能副本，末尾有本集补充的经验。

## 复现

在解压目录用 Linux x86-64、g++ 11+、Python 3、Pillow、NumPy、SciPy、FFmpeg（含 x264 和 AAC）、Noto Sans CJK Bold。字体路径在 cut.py 和 board.py。运行 bash run.sh。脚本会重建同名输出，临时帧约 2.3 GiB。单独执行 bash draw.sh 可获得 900 × 1600 的原始帧。

- film.cpp 编排工具、螺纹、面板、表情和镜头。decor.inc 放置工作台道具及其余 24 块面板。相机采用正交投影。每帧重新计算三维几何、投影、遮挡、阴影与高光。没有静态底图和实拍镜头。
- cut.py 缩小到 720 × 1280 并叠加字幕、睡眠符号和敲击短线。对白以字幕呈现，无对白录音。sound.py 合成配乐、拟音和角色的非语言声音。
- 本集从前集的三维程序复用向量与栅格化思路，另写场景和角色。声音基础函数延续 lance-baba/all-movie 的 film/twenty-days 分支中 films/twenty/sound.py。上游授权需在公开再分发代码前确认。没有使用原片的视频和音乐录音。
- tests/macro.cpp 保留了第一轮局部试镜。tests/contact.jpg 是试镜拼图。acts.jpg 和 sleep.jpg 是从本集帧号抽取的动作检查图。

## 验证范围

工具为悬空表演的原创拟人角色。螺丝预放在孔中，转角、行程、时间是动画设计，十字槽使用黑色表面模拟。没有测量真实装配时间、效率和扭矩。没有真实受众试映。成片检查涉及接触、换位、遮挡、拉远、叫醒动作、文件解码和音轨响度。

成片长 23 秒，24 fps，552 帧，H.264 + AAC。已完整解码，综合响度 −15.8 LUFS，真峰值 −1.9 dBFS。未做完整人工听审或手机真机测试。
