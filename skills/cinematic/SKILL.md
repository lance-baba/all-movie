---
name: cinematic
description: 使用 All Movie 仓库制作纯代码写实三维短片。用于新布景、动态摄影、跨 Agent 复拍、逐镜验收。Cinematic V10 RC1 带三景可执行校准，保留 V9.5.1 正式收片和 1.7 双轨标准。仙侠复拍走 ascent-cloud-v1，其他项目按通用入口。
---

# All Movie 纯代码制作 · V10 RC1

## 新主体先对照参照（研发分支）

建模前实际看过至少两份不同来源图像，写明分别借鉴和舍弃什么。神兽同时看真实动物的同姿态结构与传统造型。先看无光效轮廓和侧面，再核对原机位、灰模、手机尺寸与材质。按风险帧并排看参照、上次否决版本和候选。结构连接错误、重复装饰替代生物结构、主体依靠光效才成立，任何一项均退回。记录具体差距，不能用三景校准或自评代替。详见 [视觉参照记录](../../lib/v10rc/RELEASE.md) 和 [凤凰反例](../../lab/living/REFERENCES.md)。

## V10 正式发布 · 两种画幅统一验收

**新片使用 main 的 [验收程序](../../lib/v10rc/RELEASE.md)。旧标签和影片分支只用于研究和复拍。** 不得将旧导出器、试拍文件、项目自填的 final.json 或单纯的文件摘要当作正式签核。16:9 和 2:1 均须由隔离审核方依次签核静帧、粗剪、成片，执行 lib/v10rc/deliver.py。缺任一项必须标 HOLD。未经授权不得发布。仓库内程序本身无法阻止直接推送，服务器保护状态需另查。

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

这会重建三景、比对解码摘要并跑制作和收片回归。新题材必须单独验证。要复现[踏风四景静帧实验](../../lab/sky-gate/)时可改为 `bash lib/v10rc/start "$run/sky" sky`。不得用已有片、草图或角色签核补齐新场景的证据。 sky 路径完成复查后返回 3 表示 HOLD，禁止继续出片。

- 原 studio 的正式动态只接受适配过的流程。粗剪必须包含每一镜的风险帧。投稿前审核原尺寸、灰模、侧视、开关和手机图。每个场景单独写明失败位置。有一项不合格即内部返修。
- 新影片出片统一用 `python lib/v10rc/deliver.py films/片名 已审母版.mp4 新路径.mp4`。2:1 另外调用 archive release，检查包清单、批次签核、文件内容、尺寸、帧率、总帧及解码。只有其导出的本地母版可以进入发布流程。发布仍需用户授权。未知引擎、缺证或运行错误一律报告 HOLD，禁止直接把 ffmpeg 输出上传。
- 此入口不会发送文件，也不能拦截绕开项目工具的手动 git push。旧片专用路径和既有签核不可移用。汇报时分别列出环境校准、逐景静帧、原速试拍、正式收片，未完成的写明未通过。

## 先证明拿到的是同一套工具

此技能依赖完整 Git 工程，包括链接文件、光照程序、模型、参照与检查器。仙侠题材使用上方固定制作包，不要切到旧 guard。旧工程换环境或换版先执行下面的校准。复拍旧片时直接遵循该片锁定版本。

1. 在项目根运行 `git rev-parse HEAD`，查看 `lib/v10/lock.json`。旧分支也有同名技能。如果只有本文、缺 lib/v10rc/start、目录不全或找不到 10-rc1，在新的空路径检出这个版本，原工程不动。
2. 上方启动命令已完成时无需重复校准。分步排错时按[环境和版本](../../lib/v10/README.md)检查依赖。不要假设有上次的编译产物。以下命令使用 Bash，每次选择新的目录。

```bash
git clone --depth 1 --branch cinematic-v10-guard https://github.com/lance-baba/all-movie.git all-movie-v10
cd all-movie-v10
git rev-parse HEAD
python lib/v10/movie.py doctor
run=$(mktemp -d)
python lib/v10/movie.py demo "$run/baseline"
python lib/v10/movie.py verify
```

3. 看完 `$run/baseline/preview/trial.mp4`，对照[三景基准](https://lance-baba.github.io/all-movie/v10-lab/)，核对 54 帧解码摘要。报告提交号、实际入口、校准结论。只跑 verify 只能证明存档能复核。失败时报告第一条失败命令、缺项和环境。不要降低门槛、重写指纹或临时用平面、简模替代。不要把“读过技能”当作执行。
4. 先列剧本的前三秒、镜间因果、需要观众看清的动作、结尾回收。运行 `python lib/actions/archive.py list`。给每个镜头写下秒数、已验证布景或新布景、主物体、保护区域和最容易穿帮的一刻。

## 按任务进入一条路径

**三景技术试拍**。支持雨夜车库、日光庭院和青岭站的已登记机位。复制 [trial.json](../../lib/v10/trial.json) 到片内，按[机位表](../../lib/v10/README.md)修改取景区间、风险时刻与细节框。先 plan，再 shoot、check。只支持实拍运动路径的子段。不得把试拍片段或旧片拼成新布景交付。

**新布景**。先读[静帧审核](REALISM.md)、[主体与资产](../../lib/v10rc/quality/)和[制作说明](../../lib/v10rc/)。可运行 `python lib/v10/movie.py new-study 项目英文名`，获得可编辑的车库和庭院，按新目录的 WORKSHEET 改场景。其他题材从下表找到最接近的真实工程，迁移真实结构、用光与相机。严禁把校验台当成成片布景。新物体先验无光轮廓、尺度、支撑和用途，已认可区域逐项保护。取景小图只供内部使用。

|需要解决的事|先打开|边界|
|---|---|---|
|车漆、雨地、立面与生活痕迹|[原场景](../../lab/carriage/)和[构件](../../lib/v10rc/coach/)|仅同款车验证过两处|
|树冠、山谷大气、站台与站牌|[静态](../../lab/summit/)和[动态](../../lab/qingling/)|单一地貌，换场须重烘焙|
|船体和人物站姿|[海燕号](../../lab/haiyan/)和[保护清单](../../lib/v10rc/quality/)|不可推断人物近景、对话或动作已合格|
|城市、室内、陌生道具|[V09](../../lib/v09/)、[光照核心](../../lib/cinema/)、[逐镜工程](../../lib/v10rc/)|先做原型，再独立验形、复拍、审光|

## 每片必须执行

1. 按[先内审再送审](../../lib/v10rc/street/)做 form、capture、replay、screen，实际查看主图、侧图、手机图和开关图。任何主体或画面不合格先内部返修。只由 submit 导出通过内审的包。静帧须取得本批明确认可才能试拍动态，严禁代签。新引擎先接入同机位复核，不能靠添加场景名跳过。
2. [双轨](../../lib/c17/DUAL.md)按秒计时。12 fps 试剪逐镜 1→4 次主采样。先看带临时声音的粗剪，静音再看一遍。24 fps 起拍，按需选 30、48、60。4→9→16→25→36→49，最差测点达标即停。高风险身份、接触和未适配镜头仍走原版。禁止补帧充数。逐镜 pilot 与粗剪确认后才允许 batch。
3. 整片按原速看。记录镜号、时间、画面位置、问题和改后证据。片内重测动作、镜头衔接、遮挡和声音，先解决影响理解的缺陷。手机优先内嵌视频与逐帧备用。技术通过只能送内审。
4. 正式母版继续走 [V9.5](../../lib/v95/) 与 [V9.5.1 动作收片](../../lib/actions/) 的 begin、wrap、release、library。新动作需再换两件不同道具及两处独立布景。新技术至少跨两个不同布景，保留证据和明确入库意见。旧片专属命令见[历史工艺](LEGACY.md)。

交接时写清版本、实际执行命令、校准摘要、复用了什么、哪些内容重做、门禁结果、已知缺陷和下一步。判断画质必须看成片。工具没有权限授予艺术认可。
