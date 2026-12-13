# All Movie 新短片

制作新短片时，默认先读 [混合剪辑](skills/hybrid-edit/SKILL.md)，按内容逐镜选用静态、程序化三维或示意图。用户指定路线时按其选择执行。复现旧片时沿用该片锁定的版本。

制作《先别费劲》的程序化生活短剧时，使用[小场景版](skills/motion-comedy/SKILL.md)。人物和动物按自然比例塑造，优先检查视线、承重和手部操作。新旧角色同机位对比见[婚房复拍](lab/embrace/)。

涉及动态三维时读取 [程序化三维制作与验收](skills/cinematic/SKILL.md)。开新场景保留已验证技术与锁版依据。新三维工程按计划、预览、正式放行和入库分别运行检查，实验预览不得标为正式成片。

新片的纯代码写实路线以 [V09](lib/v09/README.md) 为正式基线。开工前从仓库根目录运行 `python lib/v09/verify.py`，先审关键帧再渲染动态。新三维工程须核对 [V08 与 V09 核心](lib/cinema/) 并执行 [静帧写实审核](skills/cinematic/REALISM.md)。
