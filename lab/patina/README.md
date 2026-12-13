# 三处光景 · 使用痕迹与运镜保真

[同机位前后对照](https://lance-baba.github.io/all-movie/patina/) · [第一轮原页](https://lance-baba.github.io/all-movie/three/) · [复查结论](REVIEW.md) · [开工表](WORKSHEET.md)

这是纯代码布景研究，沿用 V08 反弹光、V09 日光与光线求交、原版双向时域合成。原版核心、第一轮布景和正式制作基线保持原样。网页只发静帧及技术截帧。研究没有人物运动、风、流体或叙事剪辑，不代表动态影片通过验收。

在网页切换「本轮」与「上一轮」，点「局部放大」检查细节。「运镜截帧」取相机穿过主图机位的 H.264 解码结果。展开测试可查看未合成、合成后未压缩、起幅和落幅。光照控制请只与「对照全开」比，主图与控制组采样量不同。

## 独立复拍

Linux、C++17、OpenMP、Embree 4 开发头和 libembree4.so.4、Node、Python、Pillow、NumPy、Noto CJK Bold、FFmpeg 和 libx264。移动端布局测试另需 Chromium 和 Playwright。每次用干净的工程副本和空的 D，避免覆盖原有证据。非系统路径安装的头文件通过 CPLUS_INCLUDE_PATH 传入。

```bash
set -eu
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/patina setup
cd lab/patina
export D=$(mktemp -d)
export OMP_NUM_THREADS=4
mkdir -p "$D/site"
python shoot.py
python probe/run.py
python probe/audit.py
python pack.py
python mobile.py
python probe/verify.py --bind
(cd "$D/site" && sha256sum -c "$OLDPWD/SHA256SUMS")
```

只读复核已有记录，在本目录运行 `python probe/verify.py`。独立重算各场景全开对照，从库根目录运行 `python lib/cinema/replay.py lab/patina`。浏览器预览是有损副本，光照控制验证使用 review 内的无损 WebP。建立网页时只发布 SHA256SUMS 中列出的文件。页面的上一轮高清原图链接依赖同级的 three 目录。

## 复用边界

- [核心](../../lib/cinema/)按原清单校验。几何导出、光场、字形、输出摘要见 [render.json](review/render.json)。布景与材质在本实验目录独立维护。
- [相机诊断](probe/diagnose.cpp)在内存中保存 13 帧深度和颜色。根据每帧相机重新求交、着色。行星背景按方向采样，压力窗正面的深度取远处。泵房散射用半宽半高的格点，每条射线 184 步，双线性插值后叠回。没有形变或风场。
- [合成](probe/run.py)读取锁定的 V09 resolve.cpp 中的合成函数，使用本次摄影机路径与缓存。三组各 60 个视点，24 fps，1280 × 640，H.264 High 3.1、4:2:0、BT.709、CRF 16。临时编码只用于测量和取帧。首尾的可用邻帧少于中间帧。
- [测量](probe/audit.py)保存原始摘要和统计量。[检查脚本](probe/verify.py)将研究证据绑定到静帧记录，只复核文件和覆盖范围。CPU、编译器、字体与编码器可能造成数值差异。
- 后续如需正式开拍，仍需按[写实验收](../../skills/cinematic/REALISM.md)获得明确审片意见，并为动态工程单独锁定计划。正式技能、V08、V09 均未升级。
