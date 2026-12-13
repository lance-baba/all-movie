# 三处光景 · 纯代码静帧研究

[看三景与开关对照](https://lance-baba.github.io/all-movie/three/) · [旧泵房](https://lance-baba.github.io/all-movie/three/pump.jpg) · [澜川街角](https://lance-baba.github.io/all-movie/three/street.jpg) · [轨道观测舱](https://lance-baba.github.io/all-movie/three/orbit.jpg)

[开工表](WORKSHEET.md) · [复查](REVIEW.md) · [固定实现](../../lib/cinema/) · [验收规则](../../skills/cinematic/REALISM.md)。本次没有动画、音频或真人授权素材。代码建模、CPU 光线求交、程序纹理及程序生成的行星云层。没有外部图片、三维模型、生成式图像或 Blender。只用系统 Noto CJK 字体生成字标。

### 复现

依赖 Linux、C++17、OpenMP、Embree 4 开发头和 libembree4.so.4、Node.js、Python、NumPy、Pillow 和 Noto CJK Bold 字库。可选 Chromium 和 Playwright 做窄屏测试。源代码、取景、参数、预览页、渲染清单分别见 lock.json、profile.json、review/render.json 和 SHA256SUMS。不要在原签核目录内覆盖审片记录，完整复拍请用独立工作副本。头文件未安装在标准路径时设置 CPLUS_INCLUDE_PATH。

```bash
set -eu
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/three setup
cd lab/three
export D=$(mktemp -d)
export OMP_NUM_THREADS=4
python shoot.py
python pack.py
python mobile.py
python ../../skills/cinematic/gate.py . stills
```

复拍会按当前环境写出独立证据。CPU、浮点、字体和编码器差异可能改变摘要。用网页的“对照全开”比较同机位各项单独关闭后的图，不要把低采样对照与高采样主图直接作差。控制组 960 × 480，每像素 16 次，网页为压缩副本。review 内使用无损 WebP 做像素校验。主图 2560 × 1280，每像素 64 次。侧机位另移相机，检查物体间的遮挡。不将本页列作影视作品或动态技术通过。
