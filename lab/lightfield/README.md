# 光与潮汐 · 纯代码场景实验 06

[十二秒试镜和逐项对照](https://lance-baba.github.io/all-movie/lightfield/) · [实时石殿](https://lance-baba.github.io/all-movie/lightfield/live.html) · [实时海岸](https://lance-baba.github.io/all-movie/lightfield/live.html?s=1) · [独立文件源码](https://github.com/lance-baba/all-movie/blob/gh-pages/lightfield/live.html)

这项研究考察纯代码能否独立构建并拍摄两处环境，同时保留改机位、换光和重新布景的能力。工程位于 lab/code-light，基于 0b3b5ed。保留混合叙事流程与现有影片。本次只提供场景实验。

## 如何复核

1. 直接打开独立文件。保持第 2 秒不动，先转太阳，再拖动画面，把视线从圆窗转向侧窗。用前进和后退检查柱子与远墙的视差，用反打看相机背后。手机双指可平移和调焦。没有碰撞约束。
2. 复位。关掉光束，观察侧窗亮斑与柱影依然存在。切到灯塔重复操作，检查旋转光柱和窗灯的区别。再开关材质细节，比较石灰墙及岩石的纹理和明暗。关闭材质细节仍保留几何分块和基础颜色。
3. 点重新布景，比较碎石、植被、海岸线与泡沫位置，然后复位。交互页面只需一个 37,122 字节的 HTML。所有 JS 和 GLSL 明文内嵌，不导入模型、贴图、字体、第三方渲染库、AI 底图、视频或预计算的光照数据。天空、阴影、纹理缓冲、镜像和到海岸的距离场均在运行时生成。
4. 试镜页单独提供视频和 1600 × 800 静帧，适合先看画质。它们是渲染输出。实时文件不读取这些结果。手机内置浏览器若禁用 WebGL 2 可用此页查看。

## 参考研究

2026-12-13 读到的 [C++ 3D Styles 主说明](https://github.com/petergpt/cpp-3d-styles)列有 630 种风格和 15 部较长作品。[Night Shift](https://github.com/petergpt/cpp-3d-styles/blob/main/films/night-shift/README.md)有 13 部、291 个镜头。[Twelve Steps from the Sea](https://github.com/petergpt/cpp-3d-styles/blob/main/films/twelve-steps-from-the-sea/README.md)建议改一件道具、保留原机位和光照复渲单镜。完整制作依赖 Apple Silicon 与 Metal 光追，文档给 Linux 列出五个可出图镜头。参考其局部改动和分镜验证思路，没有移植源码、素材或影片。未取得前次浏览时的仓库快照，无法断言哪些项目是在此期间新增。

[Afterlight 原帖](https://x.com/Dimillian/status/2131676819099361417)提及从全局光照开始研发。本次复查了此前保存的同一帖子文本与 30 秒演示。画面中的侧窗遮挡、地面积水、手电下的近景杂物和明暗空间切换是可观察的参考。单凭演示无法确定其构建成本、全部资源来源或渲染算法。没有分发或使用其图片和视频作为本实验输入。

## 两套布景共同使用的部分

| 部件 | 沉水回廊 | 风暴之眼 |
|---|---|---|
| world.js，固定种子几何 | 771，石柱、拱券、圆窗、藤蔓、残幡、睡莲 | 998，岩层、灯塔、附屋、杆线、鸟群 |
| optics.js，直接光与光束 | 侧窗开口决定光束和侧墙明暗 | 低太阳投影及旋转的解析光锥 |
| render.js，镜像与波面 | 静水面以小幅法线扰动为主 | 顶点波浪加岸线距离场形成碎浪 |
| 同一时间采样 | 水纹、浮尘、布幔 | 灯光、飞鸟、海水和云层 |

场景主体三角面计数（含可动构件，未计另绘的水面与粒子）分别为 104,087 与 152,561。水面共用 180 × 180 网格。使用 2048² 太阳阴影图、镜像视图、空间噪声、60 步体积采样、屏幕空间遮蔽、近似泛光与色调映射。生成的材质场是合成噪声。间接光是半球环境光近似，尚未做多次光反弹。布幔和叶片只在主视图、镜像中摆动，太阳阴影固定。光塔的转动光锥不模拟所有遮挡。

| 同机位 2 秒 | 完整 | 减少光束 | 减少材质 | 反打 |
|---|---|---|---|---|
| 石殿 | [完整](https://lance-baba.github.io/all-movie/lightfield/00.webp) | [关光](https://lance-baba.github.io/all-movie/lightfield/0-off.webp) | [简化](https://lance-baba.github.io/all-movie/lightfield/0-bare.webp) | [反打](https://lance-baba.github.io/all-movie/lightfield/02.webp) |
| 海岸 | [完整](https://lance-baba.github.io/all-movie/lightfield/10.webp) | [关光](https://lance-baba.github.io/all-movie/lightfield/1-off.webp) | [简化](https://lance-baba.github.io/all-movie/lightfield/1-bare.webp) | [反打](https://lance-baba.github.io/all-movie/lightfield/12.webp) |

首轮近景岩块呈尖锥，塔旁附屋缺乏支撑，石殿缺少明暗分区。第二轮调整岩层剖面，增加地基、窗棂、布幔与水边植被，改变入光方位。第三轮将碎浪绑到真实几何交线，增加浮尘、飞鸟及波浪网格。抽看 4 个动态镜头每秒一帧和 6 个静态机位。当前石殿的构图和光束较好。海岸远山仍显规则，海水近看有水平重复纹，薄边和远鸟会闪烁。自由机位能看到布景边界。没有验证近距离人物、电影级写实、剧情吸引力或 iPhone 帧率。先作为研究分支保留。

## 计时和边界

四核配额 Linux 云端 CPU，880 × 440，固定主镜头。每组预热一次，取第 2 秒起每隔 0.25 秒共 6 帧的中位数。无独显。Chromium 用 SwiftShader，包含 JS 调用和一像素同步读回，离线用 Mesa llvmpipe LLVM 19.1.7，包含全帧读回。两组非同一时刻，使用不同执行环境，数值仅用于本机选路径。

| 每帧 | 石殿 | 海岸 |
|---|---:|---:|
| 浏览器软件绘制 | 1.125 秒 | 1.395 秒 |
| EGL 离线 | 0.235 秒 | 0.338 秒 |

第二次独立运行浏览器检查脚本时，两项中位数为 1.024 秒和 1.440 秒。离线同秒重复渲染字节相同，后续时刻不同。两处主镜在 Chromium 390 × 813 下分别检查播放、移动机位、切换视角、转光、开关光束和材质、修改种子、复位。每次复位后画布摘要恢复。独立版额外网络资源数为零。硬件和驱动不同不保证位级一致。实时页按墙钟推进，机器慢会跳帧。

12 秒无声样片为 1152 × 576、24 fps、288 帧，四个镜头各 72 帧，石殿主镜、石殿侧面、海岸主镜、海岸侧面。第一遍渲染和 H.264 编码墙钟 121.45 秒，包括启动、几何生成和着色器编译。随后为手机另做压缩。发布版 4,348,988 字节，通过 FFmpeg 全片解码。此数据不含写代码、调参、审阅时间或推理费用，不应直接当成长片报价。

## 复现

在 lab/lightfield 下运行。构建独立实时页面只需 Python 标准库。离线输出还需 Node.js、Python、EGL、OpenGL 3.3、FFmpeg 和 libx264。Node 使用同一几何与着色器文件导出临时网格、噪声及 GLSL，Python 创建离屏上下文、调度绘制和编码。默认参数和机位在 world.js 底部。检查脚本需要 Playwright 和 Chromium，可用 CHROMIUM 环境变量指向浏览器。

```sh
set -eu
OUT=$(mktemp -d)
python build.py "$OUT"
python -m pip install numpy Pillow moderngl glcontext playwright
python offline.py "$OUT" 880 test
python offline.py "$OUT" 1600 proof
python offline.py "$OUT/master" 1152 film
ffmpeg -i "$OUT/master/study.mp4" -c:v libx264 -pix_fmt yuv420p -threads 3 -preset fast -crf 22 -movflags +faststart -g 48 "$OUT/study.mp4"
python check_browser.py "$OUT"
```

[公开构建](https://github.com/lance-baba/all-movie/tree/fed02f4/lightfield) 的文件摘要见 SHA256SUMS。改动代码后重跑构建。种子和摄像机参数用于复拍，场景切换无需修改着色器。新环境仍需设计空间结构和光位。
