# 三场景复拍与逐镜验收 · V10 研发版

[1.7 双轨试拍与自动升档](../c17/DUAL.md)另设入口。原 studio 的 7×7、逐镜和艺术验收保持不变。

[手机审片](https://lance-baba.github.io/all-movie/triad/) · [三张主图与全套对照](../../lab/triad/) · [技能](../../skills/cinematic/SKILL.md) · [回归清单](references.json)

保留 V9.5.1 收片、V9.5 原锁、V09 成像和 V08 光照体。本目录提供可执行的试验代码。目前只提交静帧，三处均未取得独立艺术签核。使用原项目验证不等于所有题材都能复现同等写实度。

| 能力 | 文件 | 已验证范围 |
|---|---|---|
| 程序化资产 | [资产](assets.h)、[表面](materials.h) | 楼房、救援车同时出现在废墟与街道。碎料、电缆在三处复用。楼板和头盔、两向出租车、罐体阀门各在单一环境试用。 |
| 场景模板 | [废墟](rescue.h)、[街道](rain.h)、[厂房](mill.h) | 共享构建器、程序字牌、场景坐标、烘焙和色调。每个模板包含两个世界空间机位、光源与几何。 |
| 三维摄影 | [相机](rig.h)、[薄透镜](camera.h)、[照明](optics.h)、[雨](weather.h) | 对相机位置、注视点、光圈和视角插值，按新视点重发射线。雨丝按空间位置投影并检查遮挡。只有静态端点和中间位置测试。运动模糊、移动光源、镜头间时间连续性没有通过原速审查。 |
| 强制验收 | [制作入口](studio.py)、[收片入口](../actions/archive.py)、[测试](test_studio.py) | 只允许显式批准后的单镜试拍。收齐逐镜试拍、风险帧和剪辑证据才允许批量输出。保留后续 V9.5.1 的整片检查。 |
| 长期基准 | [参考索引](references.json)、[核对脚本](regression.py) | 分开保存历史参照、失败反例和试验。历史哈希用于检测文件变化。同一构建复拍像素用于检测漂移。任何一项均不构成美术授权。 |

## 造型与资产复核

新布景必读[对象清单、三视图与跨资产复拍](quality/README.md)。下文的 stills 只验技术证据。正式送审必须补齐物体检查、复拍回执和制作方观察。静帧认可不自动授予动态许可。

## 送审前置检查

[内部检查、自动返修和送审](street/README.md)已接入制作与收片。下文三场案例保留作技术复拍。原雨街现列入否决样本，不能通过 screen、submit 或后续动态命令。stills 技术通过不能作为发图依据。

## 静帧检查

参照[搭景工程](../../lab/triad/README.md)构建。D 为本批次专用绝对路径。从仓库根运行，要求 Python 3.12、Pillow、NumPy、FFmpeg 与 FFprobe。

```bash
python lib/v95/movie.py verify
python lib/v10rc/studio.py stills lab/triad
python lib/v10rc/test_studio.py -v
python lib/v10rc/regression.py
python lib/v10rc/regression.py "$D"
```

不带缓存时仅检查参考文件与历史反例。带缓存时还核对三套几何与光照输入、镜头二进制和字形，重拍主视点与侧视点控制图，另测两机位之间的中点和终点。换机器、编译器或字体导致摘要变化时需独立复核。新增基准另建清单条目和保留历史文件，不能自动以新结果覆盖旧参考。

## 试拍成本与原帧复用

新项目先按[分档和留帧手册](../tiers/README.md)核算镜头开销。可将同一新批次的 pilot、batch 命令中的 studio.py 路径换成 lib/tiers/reuse.py，保留原有参数、审批与 check。它记录试拍原帧摘要，按相同参数补算缺帧。分档只管试剪，不更改正式放行条件。

## 生产约束

1. 采用 [example.json](example.json) 的镜头表结构。它仅演示 18 秒计划，未开拍。每镜按 0 起帧，含尾帧，集合、起止机位参数（0 至 1）、最高风险帧、风险说明都要填。计划只支持模板定义的空间路径。新机位超出路径时先改模板并另建静帧工程。整个批次绑定计划、程序、静帧证明和审核摘要，改动后旧试拍不能复用。
2. 沿用 V9.5 静帧 art 检查。每处 review/approval.json 的 sets 条目另需 source 指向真实审片依据，notes 逐项记录 scale、surface、lighting、composition 和 realism。reviewer、feedback、passed 及五项结论均需确切来源。开拍意向、缺席或自评不能替代明确通过。没有代签命令。
3. 用项目 profile.json 作 --plan，项目 trials 作 --trials，使用生成静帧的同一缓存。对每个序号执行 pilot。以原画质出首中尾及最高风险帧、同机位开关、风险点附近最多 72 帧的真实试拍。输出目录不覆盖已有证据。pilot.mp4 是无声摄影样段。
4. 确认后由审片者在 trials/序号/review.json 留下 record（同目录 record.json 的 SHA-256）、speed 为 1、reviewer、source、feedback、passed、五项结论、movement、continuity 和对应的七项 notes。另将 trials/edl.json 的片源写作 0/pilot.mp4 等，以 trials 为媒体目录运行 V9.5 rough 至 trials/edit。复看后在其 rough.json 填 speed、observations、reviewer、key 和 records（逐镜 record.json 摘要按序排列）。粗剪长 15 秒以上，不足时需覆盖全部可用时长。自动检查核对证据和参数，无法识别捏造的人类意见。
5. 逐镜通过后，check 和 batch 使用同一套校验。任一项缺失、降档、陈旧或否决时，batch 在创建输出目录前退出。批次输出是无声摄影素材。成片需另行完成剪辑、声音、原速审核、动作回收、原有工程锁和几何匹配。新 cinema-08-09 项目经过 archive.py release 或 library 时还会复核试拍与 takes/batch.json。旧片《再敲两下》原计划仍受旧版的艺术否决约束。此流程适用于标准入口，未建立 GitHub 分支保护或操作系统级拦截。

在实际批准后，示意调用如下。F 指向新影片工程，D 指向同一版缓存，I 指向本次单一镜头序号。

```bash
python lib/v10rc/studio.py pilot lab/triad --plan "$F/profile.json" --cache "$D" --trials "$F/trials" --shot "$I"
python lib/v95/movie.py rough "$F/trials/edl.json" "$F/trials" "$F/trials/edit"
python lib/v10rc/studio.py check lab/triad --plan "$F/profile.json" --cache "$D" --trials "$F/trials"
python lib/v10rc/studio.py batch lab/triad --plan "$F/profile.json" --cache "$D" --trials "$F/trials" --output "$F/takes"
```
