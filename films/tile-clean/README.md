# 就擦这一块 · 手擦疲劳和跟拍修订
[观看](https://lance-baba.github.io/all-movie/tile-action/) · [ZIP](https://lance-baba.github.io/all-movie/tile-action/tile-clean.zip) · [原尺寸比较](compare.jpg) · [发布文案](PUBLISH.md) · [上一版](https://lance-baba.github.io/all-movie/tile-clean/)

720×1280，24 帧，22 秒。沿用第二版定稿对白、总时长及厨房。握把直径从 72 毫米改为 48 毫米，四指绕握把、拇指位于对侧。前臂从腕部引出，抬高以避开灶面。局部调整刷子机位以露出握点。手随柄移动，刷盘独立旋转。

手擦减速，离墙后甩腕两次，切到低头喘气。刷洗和收泡沫时相机跟随接触区，缩短前臂在画面里的跨度。

## 上版光照选档依据（对比图取自上版机位）

4 个 CPU 线程，帧 317–321，各档完整渲染连续五帧各一次。每像素一条主射线，分别用 8、16、32 和 128 个方向估计太阳可见性。深度和法线引导的 7×7 邻域只平滑直射光可见性与环境遮蔽，保留物体颜色。停用旧版整帧 hqdn3d。128 档为同一方法的高采样参考，仍含滤波。以上均为光照采样数，不代表整像素路径追踪次数。

|光照次数|着色秒/帧|降噪及色调转换秒/帧|合计秒/帧|局部 RGB 均方根误差|相邻帧误差变化|
|---|---:|---:|---:|---:|---:|
|8|0.473|0.046|0.519|1.023|1.107|
|16|0.688|0.043|0.731|0.558|0.639|
|32|1.134|0.045|1.179|0.384|0.458|
|128|3.742|0.058|3.800|参考|参考|

取图像左上角 (140,740) 起 460×240 像素，含手、袖口及墙面。误差以 0–255 通道值计，相邻帧指标为每帧减去参考后沿时间作差的均方根。结果见[逐帧数据](review/benchmark.json)。计时不含编译、建场、分配缓冲区后的外部写盘和编码，不能直接作为全片工期。旧版仅供观感对照，不进入误差计算。

8 次已去除大颗粒，16 次让袖口光斑更稳定。升到 32 次多花约六成时间，误差再降低约 0.17 个灰阶。选 16 次。本次只测厨房这一段。

## 复现步骤

1. 仓库根目录运行 `python lib/v09/verify.py`。进入本目录，D 指向包含 tracer.h、letters、3/volume.bin 的厨房构建目录，B 指向独立可写工作目录。依赖 Embree 4、OpenMP、FFmpeg、Python、Pillow、numpy、scipy、Noto CJK、ImageMagick、Chromium 及 Playwright。
2. 创建 B 并导出 B、D，设置 OMP_NUM_THREADS=4。运行 `python sound.py`。保留原有 WAV，3.wav 为未采用的第一稿台词。执行 `SPP=16 python shoot.py 202 226 258 319 350 501` 编译并渲染复核帧。lighting.py 从锁定源生成片内变体到 B，不写回共享核心。
3. 选档复测运行 `bash bench.sh && python metrics.py && bash comparison.sh`。bench.sh 会重写 B 内的测试帧。正式编码单独运行 `python encode.py`，它固定 SPP=16，将 528 帧经管道送入 FFmpeg。运行前确保没有设置 RAW。
4. 运行 `python check.py`、`python playback.py` 复核，网页另附同一个 MP4 的 ZIP。重渲后重新进行艺术与技术检查。原交付可用 `sha256sum -c SHA256SUMS` 校验。
