# V10 GPU · 三景本地实验 0.1

仅接手 V10 GPU 本地研发时，先读[研发交接与当前断点](../../GPU-HANDOFF.md)。

独立研发分支。复用 Mitsuba 3.7.1 的 LLVM/Embree 和 CUDA/OptiX 光线求交，Dr.Jit 将同一套着色计算编译到 CPU 和 GPU。仅用于研究。旧 V10 的生产渲染器、技能和签核入口不变。凤凰不在本次范围内。

## 本地运行

Windows 64 位，建议 Python 3.12、Git、近期 NVIDIA 驱动及可用的 LLVM 动态库。Linux x86_64 同样支持。预留约 3 GB 磁盘。预打包场景不需要 Blender、Node、nvcc 或手动编译 OptiX。仅安装 CUDA Toolkit 不能代替 NVIDIA 显卡驱动。先确认 nvidia-smi 中 GPU 0 是目标卡。若有多张卡要先核对编号，本版只取首卡。

在新目录用 PowerShell 执行。Linux 将 py -3.12 换成 python3.12。

```powershell
git clone --depth 1 --single-branch --branch lab/v10-gpu --filter=blob:none --sparse https://github.com/lance-baba/all-movie.git all-movie-gpu
cd all-movie-gpu
git sparse-checkout set lab/v10gpu skills/cinematic-gpu .agents/skills/cinematic-gpu
nvidia-smi
py -3.12 lab/v10gpu/local.py --setup --mode doctor
py -3.12 lab/v10gpu/local.py --mode compare --runs 5
```

首次 setup 从 PyPI 下载二进制依赖，安装到用户目录 V10GPU/venv371。后续比较可离线执行。重复测试会建立新的时间戳文件夹，不覆盖旧报告。没有 GPU 时用 --mode cpu。Windows 找不到 LLVM 时安装 64 位 LLVM，设置 DRJIT_LIBLLVM_PATH 为实际 LLVM-C.dll 文件路径，启动器已尝试标准安装路径。Linux 需 libLLVM。GPU 初始化失败检查显卡驱动、OptiX 支持和对应场景日志。不要通过更名 CPU 输出绕过失败。Windows、4060 尚待实机验证。

Codex 在本地打开仓库，使用 $cinematic-gpu。其他模型直接读取 [SKILL.md](../../skills/cinematic-gpu/SKILL.md)。也可由人直接执行。所有图片和数据留在本机。运行脚本不会调用大模型。

## 已跑通的云端 CPU 基线

[机器报告](reference/summary.json) · 640×360，固定 2×2 子像素，每景首帧另计，随后五次计时。以下是 CPU 端测试图，方便排查空场景、相机错误和材质错位。不能代替正式影片的画质基准。

|场景|缓存三角形|CPU 稳态中位数|GPU|
|---|---:|---:|---|
|[白瓷浴场](reference/bath-cpu.png)|34,133|0.431 秒|待测|
|[青岭站](reference/station-cpu.png)|397,596|1.112 秒|待测|
|[仙界主殿](reference/heaven-cpu.png)|183,024|0.676 秒|待测|

每个后端独立进程。load_s 记录读取及场景构造调用，延迟构建和 JIT 可能计入 cold_s。samples_s 每对为同步结束、再含 CPU 端读回的秒数。median_s 和倍速使用含读回时间，不计 PNG 存盘或场景生成。process_s 包含子进程启动与输出。每约 250 ms 采样整卡用量，含桌面及其他进程，可能漏峰。CUDA 使用驱动报告的 GPU 0 UUID。仅对本机运行的两端计算加速比，不用云端 CPU 时间替代本地成绩。

临时数值门槛为显示空间 RGB 平均绝对误差不超过 1/255，任意不重叠 40×40 块均值不超过 6/255。另报第 99 百分位。通过仍须对照目视。运行异常、数据漂移或未过门槛均不进入后续制作。

## 取样边界

- 浴场取 lib/cinema/v08 的 geometry(2,1841,true)，青岭站取 lab/summit 的 way、building、valley 和 0 号固定机位，天宫取 lab/heaven 的 realm 和新增主殿机位。原始场景合计约 4903 万三角形。
- 由 extract.h 取固定机位 1280×720 命中面及太阳、镜面和一个环境方向的二次命中面，保存顶点、基础色、材质编号和机位。没有烘焙成图片。每次测量都要在两端重新构建加速结构并追踪光线。包在其他机位、分辨率、运动或更深反弹下可能漏面，不可挪作完整场景资产。
- 此内核只覆盖硬阴影、简化的一次环境采样、镜面及基础着色。玻璃和标签简化，未移植 V10 的体积光、完整间接光照、羽毛、湿面细节、风场、动态几何和调色。没有证明与原版最终画质等价。不能外推完整显存、整片耗时或 token 节省比例。
- 下一关需要用同机位旧版静帧逐项复核材质与光照，再测连续帧的闪烁和更新成本。正式制作仍走原 V10 验收。

## 维护者重建

使用完整仓库，在原 Linux 制作环境（G++、Embree 4、Node、Pillow、Noto CJK 字体）运行 python -B lab/v10gpu/export.py /绝对路径/空目录。默认依次导出三景，可在末尾指定 bath、station 或 heaven。不要设置 FULL_GEOMETRY，除非专门研究全量显存。scene.bin 为小端 float32，前 6 个三元组为原点、前、右、上、太阳方向、水平半视角正切，之后每面 13 个数依次是三顶点、RGB 和材质编号。gzip -1cn 压缩，lock.json 对未压缩内容做 SHA256。若工具链更换，先查差异，不能自动更新基准。测试在 lab/v10gpu 中运行 python -B -m unittest test_bench。
