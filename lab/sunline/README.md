# 七号灯塔 · 云隙光的方向

[前后对照与透视线](https://lance-baba.github.io/all-movie/fogbell/sunline/) · [定位与不足](REVIEW.md) · [交叉实验](review/isolate.json) · [完整图测量](review/measure.json) · [上一轮](../sunbreak/)

这次针对主光带的弯折做静帧复查。旧研究、北廊、动态工程和正式基线均保留原样。暂不把候选效果用于正式短片。

## 这次改了什么

- [三维云层](front.h)采用太阳方向的正交截面定义较小的破口，随风场移动，减少细长错位的云隙。破口位置和形状有美术控制。透光率依旧从体积密度计算，主视角与侧视角共用同一套世界坐标。
- 雾的密度由风向、垂直衰减、离岸距离和多尺度噪声控制，延长远雾的有效距离，让远端逐渐变淡。积分步长按每一步在透光率网格上跨过的距离缩短，缓解等间距条纹。保留[共用的单次散射](sunpath.h)。太阳方向、曝光和拍摄时刻与上一轮相同，没有在画面中画光束。
- 利用[同一网格加载器](geometry.h)，从上轮烘焙恢复不透明网格。新程序反向导出，复查网格、配置、环境光体积和方向探针摘要。玻璃、水面、植被不在网格摘要内。复算 4.16 秒暴雨，关散射与全开的原始图片逐字节相同。与上一轮的暴雨图相比，460800 个像素中有 5 个像素相差 1 个编码级，见[记录](review/rain.json)。28.15 秒晴空只比较本轮开关。
- 光束只在[测量页](index.html)有可选的辅助标记，原始输出不含标记。打包时嵌入[测量](review/measure.py)产生的实测坐标。先看全图，再开局部和参考线。亮点在关塔灯图消失，关光束图保留，可独立辨认。
- 720 个时刻的[取样](review/timecheck.json)只算四个测点及两条观察方向。两条方向散射项步进最大处为第 535、543 帧。上轮曾用其他取样方向，不能跨版本直接比较步进。整片画质和动态稳定性未验。

## 复验

完整 Linux 工作副本保留符号链接，使用[原渲染环境](../sunbreak/README.md)。从仓库根执行。仅验证已入库的静帧技术证据不需要重新渲染。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/sunline stills
python lab/sunline/review/verify.py
```

若要复拍，请在独立副本执行。需要上轮相同工具链的烘焙、网格或导出程序，以及上轮拍摄的暴雨对照。如果已有完全匹配的原始工作目录可跳过第一组拍摄，令 BASE 指向该目录。若编译环境使网格或光照摘要改变，复拍会停止。

```bash
export BASE="$(mktemp -d)" D="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
cd lab/sunbreak
D="$BASE" python shoot.py stills
cd ../sunline
python shoot.py
python review/isolate.py
python review/timecheck.py
python review/pack.py
python review/verify.py "$D/site"
python ../../skills/cinematic/gate.py . stills
```

打包后将 PREVIOUS 指向 gh-pages 的 fogbell/rays 目录，运行 `python review/page.py`。需要 Playwright 和 /usr/bin/chromium。本轮 320、390、1440 像素宽的 Chromium 测试通过，未做 iPhone 真机测试。D 下的光照输入是指向 BASE 的只读用途链接。上轮镜头与本轮镜头请使用不同的输出目录。

## 下次如何查同类问题

先核对相机、太阳方向、遮挡与介质，再追踪相对太阳投影的亮带。云缝变化、海面截断和第二光源都可能导致局部峰值换束。先用关散射与关局部灯光确认峰值属于哪条光带，再看参考线。不同机位须重新投影，半径、角度窗口和峰值筛选要按可见范围设置。当前测量窗口只适用于本镜头。单一数字不能代替观看。
