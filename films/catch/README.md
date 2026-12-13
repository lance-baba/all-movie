# 接住 ／ Catch

[看短片](https://lance-baba.github.io/all-movie/catch-08/)　·　[直接播放 MP4](https://lance-baba.github.io/all-movie/catch-08/catch.mp4)　·　[实时 WebGL 2 版](https://lance-baba.github.io/all-movie/catch-08/live.html)

一座停用了十七年的泳馆里，一只画着星星的球突然从水里飞了出来。

这次用 [Lightfield V08](https://github.com/lance-baba/all-movie/tree/8ea895e/lab/lightfield) 拍一部原创 30 秒短片。沿用白瓷浴场、拱窗、程序化材质、间接光体积和双层倒影。场景、道具、镜头、配乐和音效都由代码生成。没有生成底图、视频素材、外部模型、现成音频、配音或 Blender。中文字幕使用系统字体。独立 HTML 将所需代码打包成一个文件，载入后可以断网，观看页另提供固定 24 fps 版。

## 剧情与制作（含剧透）

| 时间 | 镜头任务 | 实现 |
|---|---|---|
| 0–2.75 秒 | 水下有人发球 | 出水、两侧机位接力、球在池岸弹跳衰减，反光和接触阴影随运动变化 |
| 2.75–8.125 秒 | 认出弟弟的球，回忆当年的遗憾 | 五角星与磨损随球转动，低机位特写后切向空旷的全景 |
| 8.125–14.75 秒 | 哥哥把球扔回去 | 抛物线、落水、振荡、被拖入水下。两次落水扰动和最初的出水共用一组波纹与飞溅代码 |
| 14.75–22.5 秒 | 看不见的来客 | 金属梯响，八个脚印依次显现。视线从地面抬向孩子抱球的高度 |
| 22.5–27 秒 | 认出熟悉的习惯 | 第 23.25 和 24.30 秒的球声对应两次落地，最后向接球机位飞来 |
| 27–30 秒 | 接住 | 镜头切黑，近距离闷响，音乐补上最后一个音，字幕收尾 |

[story.js](story.js) 共用一条三维时间线。12 段移动镜头共 648 帧，另有 72 帧片尾。分镜按绝对时间采样，以米为单位。出球与回球沿解析抛物线运动，地面弹跳分段拟合。刻意留出超自然悬浮与水下拖拽。没有使用全局刚体和流体模拟。[insert.js](insert.js) 扩展 V08 着色器，为球生成磨损标记、直射阴影、接触暗部、水花网格与水面扰动。脚印是湿砖上的动态材质。飞溅近景仍可见颗粒形状，脚印与碎屑没有碰撞反馈。

[sound.js](sound.js) 以 44.1 kHz 合成立体声。球的共振用多段衰减振荡器，滴水用短时扫频，脚步、水花和接球的衣料声使用分频噪声。不同延迟的早期反射与梳状滤波器模拟空馆回声。浏览器通过 Worker 合成声音，按音频时钟选帧。手机算力有限时会跳帧，完整动作建议看 MP4。

## 本地复现

从本分支的 films/catch 运行，保持相对路径。依赖 Node.js、Python 3、EGL / OpenGL 3.3、FFmpeg（libass、libx264、AAC、WebP）、Noto Serif CJK SC 字体。浏览器测试可用 CHROMIUM 指定可执行文件。

```sh
set -eu
out=$(mktemp -d)
python -m pip install numpy moderngl glcontext Pillow playwright
node verify.mjs
python bake.py "$out/code"
export LP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 SETS=2
python "$out/code/offline.py" "$out/frames" 1152 shoot 0 648
python finish.py "$out"
python audit.py "$out/site"
python check.py "$out/site" live
python check.py "$out/site"
```

仅生成独立网页可只执行 bake.py。该脚本在输出目录里装配锁定版本的引擎，不改动仓库里的 V08。静帧抽查可用 `SETS=2 python "$out/code/offline.py" "$out/check" 768 look 7 102 240 460 558 645`。渲染脚本支持指定帧段，目标已存在的 PNG 会复用，改动轨迹或着色器后请用新输出目录。完整成片使用同一份镜头和声音代码。不同驱动、字体和编码器可能产生细微差异。

## 发布复核

[成片快照](https://github.com/lance-baba/all-movie/tree/08c325d/catch-08) · [文件校验值](SHA256SUMS)

- 输出共 720 帧，1152 × 576，24 fps。H.264 与 AAC 双声道均为 30.00 秒，文件 19,753,070 字节，首部前置。综合响度约 −16.4 LUFS。独立 HTML 95,949 字节。
- 逐帧解码检查三维段的相邻帧变化、片尾原分辨率字形对比度和声音峰值时间。停顿与接球由声音完成，片尾有意切黑。程序测试核对 7 处瞬态、球与池沿的间距、两次弹跳的最低位置及接球终点。每秒抽帧复查镜头，关键动作另查局部帧。
- 390 像素宽 Chromium 测试了成片启动和声音开关状态。实时页从临时本机服务载入后断网，程序生成声音，定位到五个时间点并播放至片尾。没有在 iPhone 上进行硬件帧率测试。
- 参考环境为四核配额的 Mesa llvmpipe。生成 648 张三维帧大约用时 363 秒，计时不含初始化、预计算和编码。整部短片只占用一个浴场布景。这里的镜头和道具仍留在影片分支，尚未按双场景复用标准升级公共引擎。
