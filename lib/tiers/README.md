# 逐镜试剪分档和无损留帧

[制作技能](../../skills/cinematic/SKILL.md) · [海燕 07 三档对照](https://lance-baba.github.io/all-movie/ferry-sprint/) · [实验前提](WORKSHEET.md) · [独立构建数据](review/cross.json) · [分档结果](review/plan.json) · [无损复用](review/replay.json)

## 为什么三分钟不能直接换算制作时间

[旧片](../../films/passenger73/shoot.py)用 1280 × 640、一次主采样和时间滤波。截图中的 31 分 13 秒是当次任务耗时，没有逐项计时。现行 [studio](../v10rc/studio.py) 除静帧外还检查动态计划和静帧的采样参数一致，至少 1600 × 800、每像素 49 次。主采样预算相差约 76.6 倍，实际耗时还取决于材质、光线、机器与复用。只按海燕号相乘得到的 40 分钟是全片都用极速档的一次输出估计。

同一份 180 秒、41 镜、4320 帧的剪辑表，若按现行流程逐镜试拍，另有 2952 帧试拍窗口。无损留帧可让试拍和批渲共用这部分主画面。合计从 7272 次降到 4320 次，省 40.59%。这是对旧剪辑表的模拟，不代表旧片曾经重复计算。此处未计窗口外证据帧、静帧、开关图、编译、声音、编码、审片或重拍。每个镜头要用自己的数据算。没有跨场景的整片完工时间承诺。

## 两次独立构建的实测

|布景|极速拍 24 帧，秒|首帧、尾帧全图平均色差|画质优先首帧色差|试剪选择|
|---|---|---|---|---|
|货车公路|21.24 / 20.04|3.83 / 3.47|2.39|原档|
|岸站|14.96 / 14.80|1.94 / 1.73|1.11|极速候选|
|纪念碑|22.35 / 22.97|4.26 / 3.16|2.55|原档|

两个独立构建的 72 对帧全部逐字节相同。色差为 8 位 RGB 每通道绝对差均值。仅岸站通过极速技术初筛。这里的岸站人员为远景固定姿态，不涉及表演或身份特写。车牌、碑文本身不能代表整幅画面。近景两处连画质优先档的首帧也未通过全图线，停止该档后续渲染。没有降低筛查线，也未确认通用极速默认。测试计时含进程启动、布局、动态机位、着色与输出，编译、光场准备、编码和人工审查另计。换算到 180 秒，若全是与某一处一样的短镜，按两次均值约 45、62、68 分钟（岸站、货车、纪念碑），后两项仅代表未达标的速度测试。以此前三秒轮渡为例，90% 极速、10% 画质优先约 94 分钟，只代表一次渲染的算术示例，未计原档镜头和制作开销。

## 运行分档

在仓库根执行。命令不写许可。档位只决定试剪，正式母版以站内锁版为准。

```bash
python lib/tiers/route.py films/passenger73/profile.json
python lib/tiers/route.py lib/tiers/study.json --roles lib/tiers/roles.json
python lib/tiers/route.py "$PROFILE" --roles "$ROLES" --probes "$PROBES"
```

- [kernel.json](kernel.json) 固定已有海燕代码。极速档为 mode 2，画质优先档为 mode 5，master 沿用原版 7×7。前两种自适应方式均有像素变化。不得冒用正式母版摘要。
- 按 [roles.json](roles.json) 逐镜记录 profile 的 SHA-256、ordinary、key 或 reference 和风险列表。无风险填空数组。identity 和 contact 直升原档，其他风险或关键镜头至少用画质优先。普通低风险镜头可试极速。检测出闪烁、重影、遮挡错误时手工增加风险并升档复检。
- 新镜头的探测目录中放 probes.json。profile 是时间线文件的 SHA-256，kernel 是 kernel.json 的 SHA-256。shots 是以镜头编号字符串为键的对象。每项有 box 和 files。box 为左上、右下像素坐标，右下不含在内。files 将相对路径映射到 SHA-256。例如 `0/master/12.ppm` 表示 0 号镜头的第 12 帧。每镜需要 master、sprint、quality 在首、中、尾和风险帧的同机位 RGB PPM，重叠只存一次。必须从片内渲染器导出，不能以截图代替。缺整镜证据推荐 master，证据不完整停机。摘要只检测文件漂移，不证明来源。工具对新片输出建议，不自动改锁、不代替原速验收。自动调度渲染仅对本次封闭试验的三个场景实现。
- [工作表](WORKSHEET.md)给出初筛线。原有严格画质线不变。海燕号只认可已看过的试拍。此次技术适配直接复用同一套历史重投影、可见性、边缘采样和滤波。独立布局静止，镜头沿真实三维机位参数 0 至 0.15 移动，雨随原场景时间参数变化。切镜清空历史。首帧以无损 WebP 还原并核对原 PPM 摘要，尾帧另用锁定程序计算。所有动态帧复核两次构建的摘要与帧间变化。没有以旧版被否决的船为参考。

## 正式留帧

新批次在 studio 的 pilot 和 batch 两个命令中将程序路径改成 `lib/tiers/reuse.py`，参数一致。原 studio.py check、艺术签核、粗剪、archive.py release 和 library 不变。审批仍需针对新批次。程序以原始渲染器拍证据帧、控制图和试拍，逐一绑定无损帧摘要。批渲再次执行原计划和验收检查，核对后从同一份字节编码。没有匹配证据则调用原渲染器。摘要不符、软链接、缺必需证据或试拍程序改变时停止。旧试拍不能补签缓存清单。不要把极速稿混入正式留帧。

每帧约 3.84 MB，72 帧约 276 MB，41 个 72 帧窗口约 11.34 GB。空间不足应另选存储或继续原流程。可清掉非证据的可选留帧，代价是批渲时补算。不要删除任何验收必需文件。原版 72 帧复用测试单独使用原片归档摘要，核对无声视频逐字节一致，没有授予原片放行。

## 复现技术测试

沿用 [原工程依赖](../../lab/ferry/README.md)。只运行封闭回归，不发布试验画面。双构建约需 1 GB 可用空间，建议预留 2 GB。复现与留帧测试均在仓库根运行。OLD 指向含 72 帧原试拍 PPM 的目录，仅最后一步需要。

```bash
set -eu
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
R=$(mktemp -d)
python lib/tiers/test_tiers.py
python lib/tiers/bench.py "$R/a" 24
python lib/tiers/bench.py "$R/b" 24
python lib/tiers/anchors.py "$R/a"
PYTHONPATH=lib/tiers python -c 'from bench import *; [shoot(Path(sys.argv[1]),k,1,5) for k in sets]' "$R/a"
python lib/tiers/check.py "$R" > "$R/measure.json"
python lib/tiers/replay.py "$OLD"
```

下面只调度 1 号试剪镜头。要求实验程序和输入摘要与已测批次一致。其余镜头退回原档，实际执行会产生 24 帧原档渲染成本。

```bash
PYTHONPATH=lib/tiers python -c 'from bench import *; build(Path(sys.argv[1]).resolve())' "$R/c"
python lib/tiers/route.py lib/tiers/study.json --roles lib/tiers/roles.json --dispatch 1 --build "$R/c"
```
