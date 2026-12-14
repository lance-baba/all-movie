# All Movie 新短片

制作新短片时，默认先读 [混合剪辑](skills/hybrid-edit/SKILL.md)，按内容逐镜选用静态、程序化三维或示意图。用户指定路线时按其选择执行。复现旧片时沿用该片锁定的版本。

涉及动态三维时读取 [程序化三维制作与验收](skills/cinematic/SKILL.md)。开新场景保留已验证技术与锁版依据。新三维工程按计划、预览、正式放行和入库分别运行检查，实验预览不得标为正式成片。

新片的纯代码写实路线按 [V9.5 制作流程](lib/v95/README.md) 执行，保留 [V09](lib/v09/README.md) 渲染基线和 [V08 间接光](lib/cinema/)。从仓库根运行 `python lib/v95/movie.py verify`，再用 `python lib/v95/movie.py list` 分清正式能力、参考镜头和实验模块。V10 尚未定版。先做工作表和可播放的短粗剪，执行[静帧写实审核](skills/cinematic/REALISM.md)，确认后再试拍动态。禁止自动批准或用同场地的两种机位代替跨场景验证。
