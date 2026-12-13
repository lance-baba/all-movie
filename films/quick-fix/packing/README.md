# 《先别费劲》01 · 箱子终于合上了 / 动态版

直接播放 packing.mp4。网页播放可在解压目录执行 python serve.py，打开 http://127.0.0.1:39211/ 。按 Ctrl+C 停止。compression.gif 是第 7.25–13.25 秒的局部无声预览。

## 先看编排

工程内 [拍前技能](../../../skills/comedy-prep/SKILL.md) 可作为后续同类短片的拍前编排技能。

编排.md 是动手制作前的剧本和判断依据。storyboard.pdf 配入了完成后的分镜和下一集可以复用的五句提纲。先读两份文件，再改 cut.py 里的镜头和 lines。切点用 24 fps 帧号，动作和声音分别在 scene.py、animate.py、light.cpp 和 sound.py 中控制。

## 本地重建

Linux，Python 3.12、NumPy、SciPy、Pillow、Noto Sans CJK Bold、FFmpeg 含 x264 和 AAC、g++ 支持 OpenMP、Blender 4.3.2。字体位置见 render.py。以下命令在解压目录运行，生成文件会覆盖同名输出。

```sh
bash build.sh
bash finish.sh
```

- 首次运行 build.sh 会用 Blender 生成基础硬壳几何缓存 base.bin。改了箱体、泵或阀的造型后，先执行 blender -b -t 4 -P export.py 重新导出。scene.py 里 Cycles 预览仅用于开发。最终画面由 light.cpp 光栅化，按世界坐标计算遮挡、透明膜反光和阴影。
- 关键镜头使用 144 帧。animate.py 和 scene.py 生成羽绒服与薄膜的独立网格。衣物各区域随时间错开下沉，抽气泵随阀座下降，停机后离开，箱盖按后轴旋转。抽气与移泵每秒 12 个姿态，合盖每秒 24 个姿态，停顿复用固定帧。剖面为了看见内部省去了箱子前侧的一部分壳体。动作是设计的运动曲线，未经物理或实物测试。
- 其余镜头使用第一版的 AI 场景底图，辅以镜头移动、字幕、程序生成的行李秤液晶数字。拉链和人物反应是静态特写，靠剪辑和拟音衔接。无对白录音。
- assets/1.png 依次为行李箱塞满、装袋、旧版压瘪图（本版未使用）、合上。2.png 为泵、拉链、玄关和手提秤。3.png 为机场。全片为虚构演绎。行李额和重量只属于本片情节。
- 延续 lance-baba/all-movie 的 film/twenty-days 分支中 films/twenty 和 skills/static-narrative 的叙事流程，加入独立三维镜头。sound.py 沿用上游的合成与混响函数，上游权利归原作者。未引入原片画面或录音。原仓库源码再分发许可未独立核实，公开发布工程前请确认。

## 导出检查

MP4 720 × 1280，24 fps，共 600 帧，音画各 25 秒。完整解码并逐秒抽帧检查，见 review.jpg。三维剖面占 6 秒，GIF 预览 72 帧。未做真机播放和完整人工听审。
