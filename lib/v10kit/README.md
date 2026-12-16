# Cinematic V10 · 天阙制作套件 1.0

这是可复现的仙侠制作基线。项目通用收片仍执行 V10 RC1 门禁。新镜头不能借用本片签核。新 Agent 从完整仓库获取标签 `v10-tianque-1.0`，在临时分支创作，保留当前工作树。只复制技能文档无法运行。需 Linux x86_64、G++、OpenMP、Embree 4、Python 及 NumPy、Pillow、SciPy、FFmpeg、curl，建议 16 GiB 内存，至少预留 3 GiB 临时空间。

```bash
git clone --branch v10-tianque-1.0 --depth 1 https://github.com/lance-baba/all-movie.git movie-kit
cd movie-kit
work=$(mktemp -d)
bash lib/v10rc/start "$work/base-check" && python -B lib/v10kit/verify.py --render
```

任何报错先停，核对编译平台、完整文件和版本。禁止自行改锁。快速校验可省略 --render，但不能代替重拍。--render 从零构建，不读缓存，核对第 88、214、521 帧的 1600×900 RGB 与 721 点路径。音频验证覆盖源码、单音索引和旧片校验记录，不会自动联网或重混。

|能力|从 lab/heaven 调用|移植要点|
|---|---|---|
|自然环境|land.h 的 spur、fall，grove.h 的 creepers，air.h|先山脊再植被，水面延至远景遮挡后，检查逆光和侧视|
|建筑|city.h 的 palace、bridge，districts.h 的 gallery，crown/world.in 的 summitWard|露台先接岩体，再接廊柱。给主殿留轮廓，避免齐排|
|生物|creatures.h 的 riverDragon、crane，crown/life.in|青龙只用 flight 侧掠，禁用 rush 近脸。鹤群检查航道|
|摄影|crown/camera.in、pathcheck.py|以米、秒、24 帧计。换路径重新测遮挡、转速和距离|
|声音|score/fetch.py、crown/score.py、mix.py|先核对 CC0 单音，再改谱。按显露时刻落拍，检查真峰值和原画流|
|验收|crown/shape.py、capture.py、inspect_pass.py、pilot.py、audit_trial.py|先三视图、双编译、侧视、去雾、手机、人工检查，再经 studio submit。用户确认后才试拍|

[可直接运行的完整示例](../../lab/heaven/crown/)含静帧、试拍、混音命令。把新场景放到独立目录，通过临时编译副本调用这些函数。不得改动上游头文件或将旧版回执作为新片证据。修改后要接入独立适配器，先登记风险帧、控制视图和拒绝项，未经审核的路径不能出片。保存镜头源码、资产参数和复拍结果。只在新场景验证过的组合才可晋级。锁文件用于检测漂移，不保证审美或任意硬件一致。
