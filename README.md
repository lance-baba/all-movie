# all movie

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

[《六岁》手机预览](https://lance-baba.github.io/all-movie/six/) · [逐帧备用](https://lance-baba.github.io/all-movie/six/frames.html) · [站钟 24 帧](https://lance-baba.github.io/all-movie/six/clock.html) · [实验与源码](films/six/)

## Cinematic 1.7 候选试拍 · 三声

[播放 15.5 秒短片](https://lance-baba.github.io/all-movie/three-horns/) · [逐镜结果与耗时](films/three-horns/) · [自动升档和复验](lib/c17/) · [制作技能](skills/cinematic/SKILL.md)

## 制作标准 · 造型验收与资产保护

[操作流程、实测数据与边界](lib/v10rc/quality/) · [受保护资产与反例](lib/v10rc/quality/assets.json) · [核验记录](lib/v10rc/quality/checked.json) · [制作技能](skills/cinematic/SKILL.md)

## 最后一班轮渡 · 静帧审阅

[五张原图与临时音轨](https://lance-baba.github.io/all-movie/ferry/) · [第 04 张海燕号重制](lab/haiyan/) · [首版布景](lab/ferry/) · [60 秒计划与声音工程](films/ferry/)

## 雨停之前 · 30 秒纯代码车辆动态试映

[播放与章节](https://lance-baba.github.io/all-movie/ignition/) · [工程与复拍说明](lab/ignition/) · [技术内审与限制](lab/ignition/REVIEW.md) · [动作候选](lib/actions/candidates/ignition-coupe-v1/)

## 双门轿跑的两处静态研究

[夜班与午后](lab/carriage/) · [车辆曲面、建筑、光学与使用痕迹](lib/v10rc/coach/) · [复拍及材质分区验证](lab/carriage/review/reuse.json)

## 静帧送审

[内部自动检测与返修](lib/v10rc/street/) · [正式送审入口](lib/v10rc/studio.py)。内审有否决时只作内部研究，旧雨街留作检测反例。

## 三场景写实研发与逐镜验收

[手机查看静帧](https://lance-baba.github.io/all-movie/triad/) · [原图和复拍记录](lab/triad/) · [程序化资产、布景、摄影和验收代码](lib/v10rc/) · [制作技能](skills/cinematic/SKILL.md)

新纯代码电影通过统一入口逐镜检查。研发版只完成静态复拍，独立审片和原速验证仍待完成，V10 尚未定版。

共享电影制作库 · Studio 0.2.0

## V9.5.1 动作组件库

[《再敲两下》45 秒完整实验预览](https://lance-baba.github.io/all-movie/twice-film/) · [工程与技术审片](films/twice/) · [静帧对照](https://lance-baba.github.io/all-movie/twice/)

[手机试动作与换道具](https://lance-baba.github.io/all-movie/actions-951/) · [调用与收片](lib/actions/) · [版本快照](https://github.com/lance-baba/all-movie/tree/cinematic-v09.5.1/lib/actions) · [逐项测试](lib/actions/report.json)

新片从选镜开始查动作，收片逐镜回收。首批八组均为技术候选。原道具外再换两种道具，跨至少两套布景复拍并原速审片，明确签核后才能列入正式目录。

## 新片默认流程 · 混合剪辑 1.0

[制作技能](skills/hybrid-edit/SKILL.md) · [新片工作表](skills/hybrid-edit/WORKSHEET.md) · [《二十天后见》成片](https://lance-baba.github.io/all-movie/hybrid/)

物件细节和情绪特写优先用静态画面，行动与空间变化优先用三维镜头，路线与时间差可用动态示意图。根据故事逐镜判断，保留纯静态和纯动态两种选择。流程版本与 Studio 渲染器版本分别管理。

## 纯代码动态三维

[《再敲两下》三张静帧 · 手机审片](https://lance-baba.github.io/all-movie/twice/) · [三维工程与自审记录](lab/twice/)（V9.5.1 流程，试拍待审）

**[V9.5 制作流程](lib/v95/README.md)** · [固定版本](https://github.com/lance-baba/all-movie/tree/cinematic-v09.5/lib/v95) · [复验记录](lib/v95/TESTS.md) · [制作技能](skills/cinematic/SKILL.md)

新片从 `python lib/v95/movie.py verify` 开始。V09 是正式渲染基线。V9.5 固定开工模板、组件调用、粗剪与验收。V10 仍在研究。Studio 及混合剪辑独立编号。

[七号灯塔 · 主光带为什么看起来会拐弯](https://lance-baba.github.io/all-movie/fogbell/sunline/) · [光路对照与复查](lab/sunline/)（V10 候选，静帧试验）

[七号灯塔 × 北廊 · 云隙光和柱间透光对照](https://lance-baba.github.io/all-movie/fogbell/rays/) · [共用散射程序与复核](lab/sunbreak/) · [动态准备](lab/fogbell/)（V10 候选，第三轮静帧待审）

[七号灯塔 · 暴雨、云影与破云光的前后对照](https://lance-baba.github.io/all-movie/fogbell/weather/) · [原版静帧](https://lance-baba.github.io/all-movie/fogbell/stills/) · [海岬布景与天气试验](lab/headland/)（第二轮静帧复审）

[青岭站 · 檐下长镜头与《最后一班车》两版对比](https://lance-baba.github.io/all-movie/qingling/) · [纯代码工程与动态自审](lab/qingling/)（V10 候选试拍，动态待审）

[雨后的山间旧车站 · 五个机位与双天气对照](https://lance-baba.github.io/all-movie/summit/) · [北廊跨场景复用与自审](lab/summit/)（V10 候选静帧，已确认）

[北廊 · 雨后近看 · 六机位与日光、阴天对照](https://lance-baba.github.io/all-movie/understory/) · [近景实验与自审](lab/understory/)（独立研究，待审）

[雨停以后 · 北廊 · 三机位静帧与对照](https://lance-baba.github.io/all-movie/basalt/) · [渲染实验与原作研究](lab/basalt/)（独立研究，待审）

[三处光景 · 等体积运镜及模型对照](https://lance-baba.github.io/all-movie/fidelity/) · [技术记录与复查](lab/fidelity/)

[三处光景 · 第二轮新旧对照与运镜截帧](https://lance-baba.github.io/all-movie/patina/) · [纯代码布景与复核](lab/patina/)

[三处光景 · 第一轮静帧](https://lance-baba.github.io/all-movie/three/) · [工程及技术对照](lab/three/)

新片的纯代码写实路线以 [V09](lib/v09/README.md) 为正式基线。开工前从仓库根目录运行 `python lib/v09/verify.py`，先审关键帧再渲染动态。新三维工程须核对 [V08 与 V09 核心](lib/cinema/) 并执行 [静帧写实审核](skills/cinematic/REALISM.md)。

[《第七十三位乘客》三分钟全片审片版](https://lance-baba.github.io/all-movie/passenger73/) · [41 镜纯代码工程](films/passenger73/) · [技术复查](films/passenger73/REVIEW.md)

[澜川 · 晴日 V09 动态试拍](https://lance-baba.github.io/all-movie/daylight09/) · [动态实现与复查](films/daylight09/README.md)

[澜川 · 晴日 三张近景静帧](https://lance-baba.github.io/all-movie/daylight/) · [离线渲染实验与分项复查](lab/daylight/README.md)

[制作与验收 1.3](skills/cinematic/SKILL.md) · [Lightfield 08 共享候选模块](lib/lightfield08/README.md) · [《澜川》同机位复拍实验](films/lanchuan-08/README.md) · [新旧对照](https://lance-baba.github.io/all-movie/lanchuan-08/)

## [《等一分钟》完整镜头工程](films/one-minute/README.md)

[制作技能与验收标准](skills/one-minute/SKILL.md) · [角色和发型](films/one-minute/groom/README.md) · [素材来源](films/one-minute/NOTICE.md)

独立构建 188 秒的配乐字幕版，保留口型数据，未附原对白录音。

## 渡船共享库示例

从 Git 克隆后运行 `python build.py`，打开 `dist/index.html` 查看示例。执行 `python package.py` 生成包含离线预览和源码的压缩包。

| 归港 | 守夜 |
| --- | --- |
| ![黄昏归港](reference/return-3.png) | ![夜间灯塔](reference/watch-3.png) |

这是验证换片复用的技术样片。画风还在实验期。六张参考帧只用来发现退化，不能证明写实程度达到发行要求。

## 使用现有能力

解压后直接打开 index.html。两个无声镜头均为 6 秒，在同一时间切换可以对比同一资产在两种环境下的表现。需要支持 WebGL 2、浮点颜色缓冲和 import map 的浏览器。全部依赖随包分发。

在工程目录运行以下命令。打包只依赖 Python 3.10+ 标准库。按已有镜头创建新片段时只增加一份 JSON。相同编号拒绝覆盖。

```sh
python new.py fog 雾航 --base watch
python build.py --only fog
```

编辑 shows/fog.json 后重新构建。输出在 dist/fog.html。python build.py 会把所有分镜汇总到 dist/index.html。每次交付保存当时的配置、库、版本清单及单文件预览，旧片重建使用该版本的整套工程。

每个镜头用米和秒。path、camera 和 aim 分别为船、机位和视线目标的起止 XYZ，Y 轴向上，水面高度为零。船沿路径自动转向。fov 为垂直视场角。seconds 为时长。seed 固定布景随机细节。可选布景为 harbor 和 coast，可选光色为 dusk 和 blue。当前主体只支持 ferry，可添加 beacon 道具。仅支持直线运动、水面以上机位。没有承诺全题材适用。

## 复用和新增的边界

- ferry.js 来自《等一分钟》用到的 cinema/sea.js，含渡船、舷灯和水花。beacon.js、tools.js 从《海底公路》独立出灯塔和造型工具。
- lens.js 延续 identity/lens.inc 中的调色、景深与颗粒，统一以米计算。water.js 延续 cinema/sea.js 的镜像绘制，独立处理反射与波纹。harbor.js 提供两套试验布景。engine.js 以时间采样，和片名解耦。
- 新剧情优先从现有库找资产。缺少车辆、隧道、湿地或角色时，在新版本补独立模块。不要复制整部电影后按片名改渲染器。新模块至少进两个不同场景试验，确认材质、动作尺度和光照响应，再考虑转为可交付资产。
- 父女、发型、服装、声音脚本和长时间线见 films/one-minute，当前独立于渡船库。

## 变更与复查

0.2.0 保留原有渡船基准。version.json 锁定共享代码、预设、播放器、打包工具、原有两个基准分镜及六张参考帧的 SHA-256。新镜头放在 shows 下，不改基准镜头。普通构建发现共享内容发生变化会拒绝出包。

当前验证环境为 Linux Chromium、SwiftShader、Python、NumPy、Pillow 和 Playwright。执行 python verify.py，在断网浏览器抽取 0、3、6 秒，比较参考图并往返切换。测试输出在 dist。浏览器/GPU 差异可能引起像素偏差。平均通道差大于 1.5，或超过 1.2% 的通道差大于 18 时要复查。

新功能先保留旧包，在单独工作副本中运行 python verify.py --draft。草稿允许共享代码变化，不更新参考帧。检查完整运动及新旧参考帧，特别留意遮挡、倒影、连续性、船体吃水与构图。仅在接受改动后创建新版本，保留旧版本。若改变了基准视效，先在新版本中明确替换 reference 对应图片，记录原因。然后在新目录运行下面的命令，按实际版本改号，再用 python verify.py 复查。

```sh
python -c "from build import *; (root/'version.json').write_text(json.dumps(dict(version='0.2.0', files=manifest()),indent=2))"
```

共享库不自动给叙事、美感或新题材打分。每部片都保留最难的 3–6 秒动态试镜，通过后再做长时间线。若 HTML 实时预算不足，记录降级差异，避免把降级版当作成片基准。
