# 光与潮汐 07 · 同机位画质研究

[拖动比较六组画面](https://lance-baba.github.io/all-movie/lightfield-07/) · [上下同步样片](https://lance-baba.github.io/all-movie/lightfield-07/compare.mp4) · [新版独立 HTML](https://lance-baba.github.io/all-movie/lightfield-07/live.html) · [原版 06](https://github.com/lance-baba/all-movie/tree/73f3985/lab/lightfield)

只用代码生成两处环境。实时页在一个 HTML 文件内用原生 WebGL 2 绘制，离线路径用 Node.js 执行同一场景生成器，再用 Python、ModernGL、EGL 和相同的 GLSL 逐帧绘制。噪声、光照场和海岸距离场均由程序建立。没有输入照片、生成底图、视频、下载的模型和贴图，也没有使用 Blender 或 C++。对照页另载入两版的渲染结果。

## 对照方法

- 基准为 73f3985。重新渲染 06 的 10 张静帧，SHA-256 与原发布一致。从中取两个场景各三个视角，与 07 的同机位第 2 秒比对，均为 1600 × 800。静帧无后期修图。
- [verify.mjs](verify.mjs) 核对机位、视角、太阳方向和种子，以及主体顶点数、数值有效性、同种子重复构建和改种子测试。771 和 998 分别用于石殿与海岸。两版布景算法有改动，种子相同不保证每块石头都在原地。
- 两版各 288 帧，1152 × 576、24 fps，无声。四镜分别为石殿正面、石殿侧面、海岸正面、海岸侧面。每镜采样 72 帧，时间为 (j+0.5)/24 加 0.37 或 3.94 秒。上下版由两次首轮渲染的母版逐帧堆叠，画面各占 1152 × 576。单看新版和看上下版分别编码。
- 横向拖动前后图可比较整体画面。点击反弹光、光束、材质细节时，两边都换成 07 主镜头，只改变一项。去掉反弹光保留环境遮蔽和局部灯光。关闭光束保留墙面投影。减少材质细节保留几何和基础颜色。这样可以把改布景的影响与单项着色效果分开。
- 原版机位移动与地形比较见 [06 制作记录](https://github.com/lance-baba/all-movie/blob/73f3985/lab/lightfield/README.md)。07 保存在研究分支，不改动旧版、混合路线或共享制作标准。

## 生成和照明

| 部分 | 06 | 07 |
|---|---|---|
| 间接光 | 半球天空和地面环境色 | 实体表面体素化、太阳方向遮挡、18 向首碰查询、两次漫反射近似。相机可自由移动，改太阳方位重算光照 |
| 石殿 | 圆窗、柱列、残幡、地面及浮叶 | 补拱券和柱头线脚、破损彩色窗格、青铜饰件、烛台、垂藤、蕨叶与反打的树丛 |
| 海岸 | 重叠的尖锥状岩块 | 连续远山与有倾角的多层岩架、凸出的风化石块、塔檐支撑、窗框、檐线和爬梯 |
| 材质 | 基础噪声与接缝 | 石灰析出、凹坑、纵向雨痕、砖缝倒角法线、潮线湿亮、金属掠射反射和漆面剥落 |
| 水面 | 三组正弦起伏和独立法线扰动 | 六组深水色散波共用高度与斜率，近岸距离场调制碎浪和飞溅，室内用局部衰减的环形涟漪 |
| 空气和运动 | 平面云噪声与移动光束 | 七层云采样和透射近似、随高度距离变化的雾、分段振翅、屏幕空间边缘平滑 |

[transport.js](transport.js) 的光照场为 64 × 40 × 80。石殿与海岸的单元宽度分别为 0.38 和 0.65 米。先沿太阳方向查找可见性，用材料基色、太阳、天光和发光体估算出射光。计算两轮邻近首碰单元的颜色传递。以三线性插值采样。18 向等权近似会漏光，也不能精确表达细小物体或镜面焦散。半透明彩窗以着色和局部透亮近似，未模拟彩色折射。水面使用平面镜像、解析波形和岸线距离，没有求解完整流体。云层是程序密度采样。与完整路径追踪仍有差距。

## 实测

Linux，四核 CPU 配额，Mesa llvmpipe LLVM 19.1.7。两版在同一工作区分别预热，880 × 440 取 2 秒起每隔 0.25 秒共 6 帧中位数，含读回。首次构建和光照预计算另计。首帧相同时刻重复绘制一致，换时间后不同。

| 项目 | 06 | 07 |
|---|---:|---:|
| 独立 HTML 字节 | 37,122 | 58,468 |
| 石殿主体三角形 | 104,087 | 216,190 |
| 海岸主体三角形 | 152,561 | 131,763 |
| 石殿离线秒 / 帧 | 0.2167 | 0.3581 |
| 海岸离线秒 / 帧 | 0.3124 | 0.3442 |

主体统计不含另绘的 64,800 个水面三角形与粒子。海岸的几何量下降，水面与大气采样仍增加计算量。实时预览由设备执行，不能把上表换算为手机帧率。

本次 07 的 1152 × 576 样片从启动离线命令到首次编码完成共 178.66 秒，包含生成几何和预计算，期间同机还在做浏览器回归测试。06 当时是 121.45 秒，负载不同，不用这两个总数推算纯渲染性能。手机压缩和制作上下版的时间另计。发布文件分别为 4,795,317 和 9,165,119 字节。

## 审核与结论

- 石殿主镜头中部较暗的柱廊有暖色回光，圆窗与水面形成呼应。侧面看窗格、残幡与藤蔓会相互遮挡，反打能看到树丛。首轮重做时烛台过亮、叶片过于规整，之后收小火焰、增加灯台暗边、降低叶片的受光亮度。仍有远处树冠简化、细线闪烁和静态阴影与飘动枝叶不完全一致的问题。
- 海岸在相同太阳角度下因山形改变而露出太阳。初版岩石像等间距尖锥，中间一版远山过白，后续缩小近岸白沫范围并减淡远山亮度。潮线比原版明确，灯塔的视距和塔身细节改善。部分岩架仍有块状轮廓，塔旁小屋偏简，雾中光柱没有逐物体投影，不能作为近景写实基准。
- [反弹光关 · 石殿](https://lance-baba.github.io/all-movie/lightfield-07/0-direct.webp) 与 [开](https://lance-baba.github.io/all-movie/lightfield-07/00.webp) 对比明显。[反弹光关 · 海岸](https://lance-baba.github.io/all-movie/lightfield-07/1-direct.webp) 与 [开](https://lance-baba.github.io/all-movie/lightfield-07/10.webp) 差异局部且较弱。按同质量 WebP 的 RGB 平均绝对差，石殿为 5.03，海岸为 0.62，满量程 255。数值只说明影响范围，不能作为审美评分。下次倾向室内保留反弹光，宽阔外景优先投入水面、天光和轮廓。
- 测试覆盖两个场景三机位、单项开关、同一时刻重复渲染、两版 288 帧完整解码，以及每秒抽帧检查同步版。390 像素宽 Chromium 测试过对照、切换、原图加载和播放。实时版测试过换种子、移动、改光、播放、复位与额外网络请求数为零。没有做 iPhone 真机长播、实时硬件帧率或独立观众测试。室内的新增细节增加绘制成本，自由飞行模式下镜头可以穿墙。
- [发布快照](https://github.com/lance-baba/all-movie/tree/46655f0/lightfield-07) 与 [校验清单](SHA256SUMS)。试验结果尚未合入公共引擎。跨场景的收益和成本需要按镜头取舍。

## 复现

从 07 分支的 lab/lightfield 运行。实时文件打包只依赖 Python 标准库。生成静帧和视频需要 Node.js、OpenGL 3.3、EGL、Python、FFmpeg、libx264。浏览器测试还需要 Chromium 与 Playwright。可设置 CHROMIUM 指定路径。复现原片需要包含 73f3985 的 Git 历史。不同的 GPU、驱动、编码器与运行环境不保证输出字节完全一致。

```sh
set -eu
OUT=$(mktemp -d)
mkdir -p "$OUT/old" "$OUT/site"
git -C ../.. archive 73f3985:lab/lightfield | tar x -C "$OUT/old"
node verify.mjs "$OUT/old"
python build.py "$OUT/site"
python -m pip install numpy Pillow moderngl glcontext playwright
export LP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
for src in "$OUT/old" "$PWD"; do
  tag=$(basename "$src")
  python "$src/offline.py" "$OUT/$tag-timing" 880 test
  python "$src/offline.py" "$OUT/$tag-proof" 1600 proof
  python "$src/offline.py" "$OUT/$tag-master" 1152 film
done
cp "$OUT/lightfield-proof/"*.webp "$OUT/site/"
for file in "$OUT/old-proof/"??.webp; do cp "$file" "$OUT/site/before-$(basename "$file")"; done
ffmpeg -v error -i "$OUT/lightfield-master/study.mp4" -c:v libx264 -pix_fmt yuv420p -threads 3 -preset fast -crf 22 -movflags +faststart -g 48 "$OUT/site/study.mp4"
sh compare.sh "$OUT/old-master/study.mp4" "$OUT/lightfield-master/study.mp4" "$OUT/site"
python check_browser.py "$OUT/site"
```

`world.js` 定义布景与镜头，`transport.js` 负责光照传递，`optics.js` 包含表面、波浪与后期程序，`render.js` 负责 WebGL、噪声、岸线场和镜像渲染。`export.mjs` 在临时目录生成离线缓冲，`offline.py` 调度 EGL。需要再次检查单一机位时，用 `python offline.py "$OUT/check" 880 quick 1` 绘制两张主镜头。
