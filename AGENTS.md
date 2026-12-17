# All Movie 新短片

仅接手 V10 GPU 本地研发时，先读[研发交接与当前断点](GPU-HANDOFF.md)。

## V10 正式发布 · 两种画幅统一验收

**新片使用 main 的 [验收程序](lib/v10rc/RELEASE.md)。旧标签和影片分支只用于研究和复拍。** 不得将旧导出器、试拍文件、项目自填的 final.json 或单纯的文件摘要当作正式签核。16:9 和 2:1 均须由隔离审核方依次签核静帧、粗剪、成片，执行 lib/v10rc/deliver.py。缺任一项必须标 HOLD。未经授权不得发布。仓库内程序本身无法阻止直接推送，服务器保护状态需另查。

## 同类仙侠片 · 《一剑凌霄》网络定稿

涉及御剑、天阙或复拍《一剑凌霄》，仅复拍历史片时从 [ascent-cloud-v1 制作包](https://github.com/lance-baba/all-movie/tree/ascent-cloud-v1/lab/ascentfilm) 启动。先读包内的 README.md、REUSE.md 和 skills/cinematic/SKILL.md。旧 guard 分支与天阙 1.0 基础标签没有这部全片。已有工作区保留原样，在新目录获取固定版本。

```bash
git clone --depth 1 --branch ascent-cloud-v1 https://github.com/lance-baba/all-movie.git ascent-kit
cd ascent-kit
work=$(mktemp -d)
bash lib/v10rc/start "$work/base-check" && python -B lib/v10kit/verify.py --render && python -B lab/ascentfilm/verify_final.py --render
```

原片复拍继续按制作包执行。新片从 main 另建分支和项目目录，保留基准文件，按下方流程独立审片。六帧匹配只能证明参考环境可复现，不能给新片签核。无需将这套题材、人物、时长或镜头路线套用到其他项目。

## 其他项目的通用入口

使用本仓库完整的 `cinematic-v10-guard` 分支或含这套门禁的主线。只复拍历史基准才使用旧 RC1 标签。先执行以下命令，保留输出目录和提交号。

```bash
run=$(mktemp -d)
bash lib/v10rc/start "$run/base-check"
```

这会重建三景、比对解码摘要并跑制作和收片回归。新题材必须单独验证。要复现[踏风四景静帧实验](lab/sky-gate/)时可改为 `bash lib/v10rc/start "$run/sky" sky`。不得用已有片、草图或角色签核补齐新场景的证据。 sky 路径完成复查后返回 3 表示 HOLD，禁止继续出片。

- 原 studio 的正式动态只接受适配过的流程。粗剪必须包含每一镜的风险帧。投稿前审核原尺寸、灰模、侧视、开关和手机图。每个场景单独写明失败位置。有一项不合格即内部返修。
- 新影片出片统一用 `python lib/v10rc/deliver.py films/片名 已审母版.mp4 新路径.mp4`。2:1 另外调用 archive release，检查包清单、批次签核、文件内容、尺寸、帧率、总帧及解码。只有其导出的本地母版可以进入发布流程。发布仍需用户授权。未知引擎、缺证或运行错误一律报告 HOLD，禁止直接把 ffmpeg 输出上传。
- 此入口不会发送文件，也不能拦截绕开项目工具的手动 git push。旧片专用路径和既有签核不可移用。汇报时分别列出环境校准、逐景静帧、原速试拍、正式收片，未完成的写明未通过。

## 新 Agent 从这里开始 · Cinematic V10 RC1

[唯一制作入口](skills/cinematic/SKILL.md) · [干净环境复拍](lib/v10/) · [测量与限制](lib/v10/REPORT.md) · [手机对照试拍](https://lance-baba.github.io/all-movie/v10-lab/) · [逐帧版](https://lance-baba.github.io/all-movie/v10-lab/frames.html)

纯代码工程先按上方入口确认仓库和版本。通用新项目从 main 启动。不要只安装一个 Markdown 文件。用 `python lib/v10/movie.py demo 新目录` 从头重建并核对三景，再动自己的镜头。校准失败先报告具体缺项，禁止改用简模冒充通过。V10 候选仅开放三景技术试拍。新布景仍须独立验形、审光和取得静帧确认，原版母版、动作与正式入库门槛继续执行。旧片按原锁复拍。

## Cinematic 1.7 · 双轨制作

先读[制作技能](skills/cinematic/SKILL.md)和[调度与验收](lib/c17/DUAL.md)。新片先用 12 fps 试剪，确认后按 24、30、48 或 60 fps 拍摄，逐镜按质量升档。未接入的引擎保留旧版，不能借用其他片的放行记录。

## 新物体与已认可资产

新纯代码布景执行[造型验收与资产保护](lib/v10rc/quality/README.md)。锁定主要物体清单，先审无光三视图及用途，再拍高清。用户希望保持的部分默认沿用已认可版本，不因此加戏、重建或放大。每批检查全部保护参照和本次修改以外的区域。执行 form、capture、replay、screen、独立主体与全图内审、submit。任何否决或缺证都先内部返修。

## 未通过内审的候选不外发

执行[先内审再送审](lib/v10rc/street/README.md)。stills 仅验证技术证据。先跑 screen，再由制作方对原图、侧机位和手机图做实际视觉检查。程序或制作方任一否决就内部返修复测。游戏感或模型感明显时不得给用户发图、发预览链接或上传候选图。只用 studio.py submit 导出的包供用户审阅。用户明确要求过程稿时例外。

## 新纯代码片必须逐镜验收

先读 [cinematic](skills/cinematic/SKILL.md) 与 [逐镜操作说明](lib/v10rc/README.md)。新 cinema-08-09 工程按 [三场景工程](lab/triad/) 建立新批次。先用 studio.py stills 和 regression.py 核对，保留既有正反例。静帧未获明确艺术签核不拍动态。逐镜 pilot 和粗剪通过后才能由 batch 拍整批。正式收片和入库走下文 archive.py 入口，禁止只跑旧版检查就宣布通过。更换渲染、几何、机位或镜头计划后重做相应证据，不能替用户签字。历史版本保持可复现。

## V9.5.1 动作组件与收片

所有新短片执行[动作回收流程](lib/actions/README.md)。先运行 `python lib/actions/archive.py list`。纯代码布景用 `python lib/actions/archive.py new lab/布景 片名`，静帧和动态计划继续走 V9.5。动态工程确定剪辑表后运行 `python lib/actions/archive.py begin films/片名`，混合片在命令末尾加片内剪辑表文件名。逐镜登记全部动作，保留接触、曲线、参数、可运行源码、可播放样片和原速意见。没有动作也要说明。收片执行 `python lib/actions/archive.py wrap films/片名`，提交片内记录、原始动作与生成的候选包。混合片执行 `check` 复核收片。纯代码动态工程正式放行和技术入库分别用 `python lib/actions/archive.py release films/片名` 和 `python lib/actions/archive.py library films/片名`，两者包含原门禁。历史片不追改。

动作正式入库另行执行 prepare、review、admit。原道具之外再换两种不同几何的道具，同一版源码跨至少两套独立布景。逐条以 1× 核对接触、穿插与自然度，取得针对该批证据的明确批准。失败留档，证据不足留候选，不自动签核。

制作新短片时，默认先读 [混合剪辑](skills/hybrid-edit/SKILL.md)，按内容逐镜选用静态、程序化三维或示意图。用户指定路线时按其选择执行。复现旧片时沿用该片锁定的版本。

涉及动态三维时读取 [程序化三维制作与验收](skills/cinematic/SKILL.md)。开新场景保留已验证技术与锁版依据。新三维工程按计划、预览、正式放行和入库分别运行检查，实验预览不得标为正式成片。

新片的纯代码写实路线按 [V9.5 制作流程](lib/v95/README.md) 执行，保留 [V09](lib/v09/README.md) 渲染基线和 [V08 间接光](lib/cinema/)。从仓库根运行 `python lib/v95/movie.py verify`，再用 `python lib/v95/movie.py list` 分清正式能力、参考镜头和实验模块。V10 尚未定版。先做工作表和可播放的短粗剪，执行[静帧写实审核](skills/cinematic/REALISM.md)，确认后再试拍动态。禁止自动批准或用同场地的两种机位代替跨场景验证。
