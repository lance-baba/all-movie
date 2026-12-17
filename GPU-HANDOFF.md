# V10 GPU 研发交接 · 从这里开始

给新对话的 Agent。无需读取历史聊天。你负责继续研发，完成首轮实测后按结果推进下一项。用户希望只交代目标，由你处理技术细节、排障、复核和记录。用简明中文沟通。

## 先确认接到了哪一棒

- 仓库 https://github.com/lance-baba/all-movie ，独立分支 **lab/v10-gpu**。初始程序提交 be453bbcba6862ee3c84908bfbe62402ad84bef4。优先读取分支最新交接记录，核查工作区和已有结果。不要回退已有工作。
- 目标是用本地 NVIDIA 显卡加速纯代码电影制作，保持原 V10 画质，降低重复调试和模型往返成本。预期 RTX 4060，显存、系统与驱动均待核实。暂停凤凰；保持水体及原生产线不变。无需 Blender。不要改用生成图冒充渲染。
- **当前断点为首次真实 GPU 对照之前。** 已完成三景固定机位包、CPU/GPU 共用测试内核、本地启动器、差异检测。Linux CPU 安装与复测已完成。[云端 CPU 报告](lab/v10gpu/reference/summary.json) 仅作历史参考。Windows、CUDA 实际执行、显存、加速比和原片画质等价性尚未验证。没有可信的提速倍数或 token 节省承诺。
- 仅在用户指定的显卡电脑上执行硬件测试。若当前会话只有云端或没有本地命令权限，说明缺少的连接并保留断点，不在云端重复跑 CPU。若用户只要求整理交接，不启动测试。

## 首次接手操作

在目标机新目录运行下列命令。已检出本分支则复用，先检查未提交修改。完整研发需要源码，以下稀疏检出足够首轮对照。

```bash
git clone --depth 1 --single-branch --branch lab/v10-gpu --filter=blob:none --sparse https://github.com/lance-baba/all-movie.git all-movie-gpu
cd all-movie-gpu
git sparse-checkout set lab/v10gpu skills/cinematic-gpu .agents/skills/cinematic-gpu
git status --short --branch
git rev-parse HEAD
```

1. 读 [技能](skills/cinematic-gpu/SKILL.md) 和 [运行说明](lab/v10gpu/README.md)。Codex 可用仓库内的 $cinematic-gpu。其他模型按相同 Markdown 执行。检查目标机 nvidia-smi、Python 3.12、空间和 LLVM。确认 GPU 0 确实为目标卡。多卡环境若不符，先实现显式选卡，使设备查询、运行及显存采样绑定同一 UUID。
2. 在已有授权内使用独立虚拟环境，不擅自升级驱动或修改系统。Windows 用下面命令，Linux 将 py -3.12 换成 python3.12。已安装时省略 --setup。

```powershell
py -3.12 lab/v10gpu/local.py --setup --mode doctor
py -3.12 lab/v10gpu/local.py --mode compare --runs 5
```

3. 读取用户主目录 V10GPU 下**本次**时间戳目录的 summary.json 和对应 PNG。仅在出错时读取相关日志尾部。若已有同版本同硬件完整报告，先复核缺项再决定重跑。核对两端引擎、三景摘要、冷启动、含回读中位耗时、倍速、整卡显存采样峰值、平均及最差块误差。结果表见下方。
4. 逐景并排检查 CPU、GPU、八倍差异图。浴场看窗格和倒影，青岭站看叶片和轨道，天宫看重檐与远处台阶。无视觉能力时明确留待目视。不要拿云端 CPU 和本地 GPU 相除。脚本不调用大模型，汇报只附摘要与关键图。

## 根据结果继续研发

- 初始化失败或 HOLD：从对应日志定位驱动、LLVM、依赖、后端或数值问题。先保留失败证据，修复后按相同参数复测。遇到视觉差异先定位到像素区域，排查相机、法线、遮挡和浮点误差。不要放宽阈值或静默退回 CPU。
- 数值与目视匹配但速度收益小：分开测编译、场景构建、光线求交、同步与读回。先在最慢的一景验证一项改动，再用其余两景查回退。保持四采样和相同机位。
- 对照可靠后继续第一项画质移植，优先浴场湿面反射与间接光。按需用 git sparse-checkout add lib/cinema lab/daylight lab/summit lab/qingling lab/heaven lab/sky-gate skills/cinematic lib/v10rc 扩展检出。对照原版同机位，分清原版与新内核的差距、同内核 CPU 与 GPU 的差距。新输出另存。再做青岭站植被与体积光、天宫实例化与分区，最后验证连续帧、闪烁和动态加速结构更新。
- 现有缓存只覆盖固定机位命中几何，不能拿它移动相机或推算全场景容量。相关入口见 [导出器](lab/v10gpu/export.py)、[几何筛选](lab/v10gpu/extract.h)、[内核](lab/v10gpu/engine.py)、[测试](lab/v10gpu/bench.py)。新机位须重新提取或加载完整场景。不要覆盖旧包和锁文件。
- 首次任务至少交付真实报告和下一项实质进展，或明确的设备阻塞证据。正式影片仍受原 V10 的隔离签核流程约束。本交接不授权自动公开报告、上传本地数据、合并主线或发布影片。

## 每轮结束留下下一棒

在本地结果目录另存 HANDOFF.md，记录日期、提交号、硬件型号、驱动、系统、依赖、命令、变更、日志位置、失败原因和下一条可执行命令。向用户给出路径。若获准同步仓库，在本文件末尾追加脱敏摘要与新断点，不上传用户名、绝对路径、设备 UUID、密钥或私人照片。

|场景|CPU / GPU 首帧秒|CPU / GPU 中位秒|倍速|整卡峰值 MiB|平均 / 最差块误差|目视与问题位置|
|---|---|---|---|---|---|---|
|浴场|待测|待测|待测|待测|待测|待查|
|青岭站|待测|待测|待测|待测|待测|待查|
|天宫|待测|待测|待测|待测|待测|待查|
