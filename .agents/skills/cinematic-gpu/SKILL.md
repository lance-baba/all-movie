---
name: cinematic-gpu
description: Run the isolated V10 GPU pilot on a local NVIDIA machine, diagnose drivers, compare CPU/GPU renders for baths, Qingling and celestial palace. No release authority.
---

# V10 GPU 本地研发

仅接手 V10 GPU 本地研发时，先读[研发交接与当前断点](../../../GPU-HANDOFF.md)。

目标是验证本机三景对照。遵循用户指定的硬件、路径和安装范围。可用任何能读文件、执行命令的本地模型，或直接用命令行。无需 API 密钥或云服务。工作目录取含 lab/v10gpu/bench.py 的仓库根目录。不要在云端替用户本机跑 GPU 数据。

1. 先读 lab/v10gpu/README.md，查 nvidia-smi、Python 版本、剩余空间。默认 GPU 0，确认是目标卡。缺驱动或权限时给出确切缺项，不擅自改系统。Windows 优先用 py -3.12，Linux 用 python3.12。
2. 首次在本地获准安装项目依赖后运行 python lab/v10gpu/local.py --setup --mode doctor。以后去掉 --setup。使用独立虚拟环境。doctor 只表示依赖可见，不能当作成功渲染。
3. 运行 python lab/v10gpu/local.py --mode compare --runs 5。不要改机位、抽样数或锁文件。诊断 CPU 可另跑 --mode cpu。任何缺卡、后端异常、漏景或像素偏差超限均留在 HOLD 或 CPU_ONLY。
4. 从最后一行获取 summary.json 路径。先读摘要与失败日志末尾，不回传大量原始日志。检查每景变体、相同摘要、首帧、含回读中位耗时、倍速、设备内存、平均误差、最差区域。并排查看三组 PNG 和 diff8，检查浴场窗格与湿地倒影、青岭站树叶与轨道、天宫飞檐和阶梯。记录具体异常。差异图放大八倍。
5. 输出三个场景的对照表，分别说明技术匹配、目视结果、未验证项。只可报告本次固定机位内核的实测倍速。禁止将 CPU_ONLY 或 NEEDS_VISUAL_REVIEW 解释为 V10 成片通过。不要自动发布、修改旧基准或启用生产后端。无视觉能力时标记待目视。
