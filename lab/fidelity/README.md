# 三处光景 · 运镜保真与实物结构

[手机对照页](https://lance-baba.github.io/all-movie/fidelity/) · [复查与建议](REVIEW.md) · [技术记录](review/motion.json) · [上轮布景](../patina/)

这是两项独立实验，未改动共享核心和正式基线。网页只发布静帧。算法研究保留上轮模型，分析相机移动时的取样与压缩。新模型单独按静帧流程重烘和复拍。审批状态见 [写实验收](../../skills/cinematic/REALISM.md)。

## 查看

默认左右拖动，左为上轮，右为本轮。运镜试验是同一位置实际解码的无损截帧。可切到第 9、31、53 帧，再选「对照静帧」看这个位置的独立参考。起幅和落幅只作画面检查。切到「模型返修」对比高采样静帧，点右上角可看新模型高清原图。展开测试能看到四次采样下不同重建结果与单独关灯光效果的变化。

## 只读复核

在本目录运行 `python probe/check.py`，检查静态证据、上轮摘要、样本数、码量范围、三视角平均数和本次研究文件。前置环境沿用 [patina](../patina/README.md)。各阶段都使用 Linux、Python、Pillow、NumPy、C++17、Embree 4、OpenMP、Node.js、Noto CJK Bold 及带 libx264 的 FFmpeg。浏览器测试另用 Playwright 和 Chromium。

## 独立复算

在独立副本运行，避免覆盖已提交记录。P 表示上轮 patina 的原始计算目录，D 必须是另一个空目录。若没有 P，在同版复制的制作库中按上轮说明用空白缓存运行 shoot.py、probe/run.py 和 probe/audit.py。保留其原始 PPM、光场、matches.bin 及临时编码，P 指向该缓存。脚本核对上轮原始摘要，硬件、编译器或编码器差异可能触发停止。跨环境须按上轮完整流程独立建立技术记录，再作本机配对复核。不能只改摘要。当前实现为研究保留全部子样本，需要约 7 GiB 独立临时空间。

```bash
set -eu
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/fidelity setup
cd lab/fidelity
export OMP_NUM_THREADS=4
export D=$(mktemp -d)
mkdir -p "$D/site"
test -f "$P/letters"
python shoot.py
python probe/build.py
python probe/mix.py
python probe/export.py
python probe/second.py
python probe/assess.py
python probe/codec.py
python probe/reference.py
python probe/present.py
python pack.py
python probe/mobile.py
python probe/check.py --bind
```

原始实验分场计算并交错运行，顺序复算不需要并行启动多个脚本。probe/tune.py 只在临时试验目录用于参数诊断，会覆盖选中的中间帧，正式复算不调用。移动端预览依赖 results.js，完整发布只需 SHA256SUMS 中的静态资源。上轮导航与源码需要网络。

## 实现边界

- [capture.cpp](probe/capture.cpp) 引入上一轮的 main.cpp，从上一轮相机代码提取路径。每像素分四格，每格独立求交、着色和记录材质、深度、HDR 辐射近似。仅泵房空气散射沿用半分辨率步进后插值。着色和光场是 [V08 与 V09 组合核心](../../lib/cinema/)。
- [resolve.cpp](probe/resolve.cpp) 用相同四个样本比较先平均再进原合成器与先按采样格重投影再合成。新算法最大前后各六帧，材质冲突和深度不符时丢弃该贡献，玻璃、水、镜面和字形还检查颜色差。光照按采样格积累后做色调映射再缩回输出。投影假定格心位置，实际射线有亚像素抖动。
- [stabilize.cpp](probe/stabilize.cpp) 在显示空间按四个深度的偏前中值重投影。第一遍参考前后各四帧和局部邻域，第二遍参考前后各两帧并限制不同色块的混合。它适用于相机运动、静态布景。没有动态物体运动矢量，未验证人物、树枝摆动或流体。
- [评估](probe/assess.py) 和 [编码对照](probe/codec.py) 分离加采样、合成、稳定和编码。最终编码与上一轮接近等体积，编码参数有变化。单独记录同参数和中间输出，不能把最终差异全部归功于某一个开关。
- [图像导出](probe/present.py) 保存第 1、9、31、53、60 帧无损 WebP。每张反解后检查 RGB 一致。网页上的模型及灯光对照为有损预览，技术核验使用 review 目录原始控制组。没有使用生成底图、外部素材、Blender、静图变形、音频或人物。
