# All Movie · V9.5 纯代码制作流程

[版本快照](https://github.com/lance-baba/all-movie/tree/cinematic-v09.5) · [制作技能](../../skills/cinematic/SKILL.md) · [验收方法](../../skills/cinematic/REALISM.md) · [复验记录](TESTS.md) · [锁定清单](release.json)

2026-12-14 发布。新片按 V9.5 组织制作，写实渲染沿用 V09 和 V08 间接光。V10 保持研发状态。V9.5 固定开工、组件、镜头粗剪、证据与回退方式。新场景仍要建模、打光和试拍。已发布的单片沿用自己的锁版。

## 下一部片从这里开始

在完整的 Git 工作副本根目录执行。保留符号链接，先看目录标记的验证范围。

```bash
python lib/v95/movie.py verify
python lib/v95/movie.py list
python lib/v95/movie.py new lab/pier-01 雨后码头
```

1. 写好生成的 WORKSHEET.md，先想清开头三秒、最难景别、每个切点由什么动作、物件或声音引出，以及最后如何回收。先从已有片段剪一小段。没有可用片段时先排切点，静帧通过后拍短段。
2. 把 scene.h 的柱廊校验台换成故事布景，调整 camera.h 机位和 profile.json 采样。画质参照[澜川](https://lance-baba.github.io/all-movie/daylight09/)，室内参照[浴场](../cinema/v08/)。核对近中远三层、尺度、接地、主光、反射和遮挡。保留替换原因。使用未改动的校验台时只能做技术检查。
3. 拍摄后审看 review 里的主图、手机缩图、侧机位和四项开关，填写 REVIEW.md。控制项无响应时排查取景和渲染路径。旧版留档，变更后在新目录重拍。

```bash
python lib/v95/movie.py lock lab/pier-01
python lib/v95/movie.py stills lab/pier-01 --keep-bake /tmp/pier-01-bake
python lib/v95/movie.py check lab/pier-01 stills
```

缓存目录须为新路径。省略 `--keep-bake` 会清理中间文件。完整母版保留缓存便于动态复用。程序没有美术批准命令。获得针对本批图的明确意见后，按[写实审核](../../skills/cinematic/REALISM.md)登记，运行 `python lib/v95/movie.py check lab/pier-01 art`。

## 直接调用的组件

|组件|入口与范围|
|---|---|
|渲染|[V09](../v09/) 的材质、反射、遮挡和成像，[V08](../cinema/) 的几何导出与体积间接光。启动器核对生成的 tracer.h。相同布景仍要在几何、太阳或材质变化时重烘。|
|材质和水面|[materials.h](template/materials.h) 暴露 finish 命名空间的 bronze、steel、limestone、slate、ash、concrete、window、pool 及 water(centre,width,length)。水面从 V09 着色器取得波纹法线与倒影，实际积水边界、洼地和岸线由布景提供。|
|环境|[scene.h](template/scene.h) 负责日光方向、曝光、几何和初始种子，Y 轴向上，单位米。[植被](../../lab/daylight/green.h) 可调用 tree、bush、tuft。借鉴[北廊](../../lab/understory/)的密度分区、苔斑、积垢和结构性破损。|
|摄影|[camera.h](template/camera.h) 复用[青岭站](../../lab/qingling/camera.cpp)的 Dolly。起止位置、目标、水平视角、弧线偏移和缓动控制取景。默认主图 t=0.5，侧机位 t=0。静帧入口使用针孔相机，焦距过渡和时域处理在动态工程验证。|
|光路|[axis.py](axis.py) 用本机位的太阳方向投影。把同一条光束上至少三个点的原图像素坐标写为 JSON 数组，例如 [[500,200],[540,230],[580,260]]。运行 `python lib/v95/movie.py axis lab/pier-01 hero points.json`。原点在左上，太阳在相机后方时改用合适机位。结合[七号灯塔对照](https://lance-baba.github.io/all-movie/fogbell/sunline/)判断，禁止套用单片阈值。|
|实验|[海岬](../../lab/headland/)、[光路修正](../../lab/sunline/)与[北廊透光](../../lab/lightwell/)各自保留完整工程。暴雨、海浪、闪电、动态云层和散射使用独立试验目录，不随模板启用。|

日光模板只处理一处静态布景。它提供稳定的起点。室内、夜景、多布景及天气试验在独立目录采用[组合工程](../../lab/three/)一类专用适配，先按原技能审静帧。成熟能力、场景适配和新实验可按 80%、15%、5% 规划工时，不是验收比例。

## 可播放的粗剪

[青岭站 A、B](https://lance-baba.github.io/all-movie/qingling/) 可直接作为测试片源。以下例子使用库内两份已有的纯代码视频。也可以把第二个参数换成持有源片的目录。

```bash
mkdir -p /tmp/qingling-source
for clip in a b; do
  curl -fSL "https://lance-baba.github.io/all-movie/qingling/$clip.mp4" -o "/tmp/qingling-source/$clip.mp4"
done
python lib/v95/movie.py rough lib/v95/qingling.json /tmp/qingling-source /tmp/qingling-cut
```

复制[剪辑单](qingling.json)换入自己的片段。每个来源提供 SHA-256，使用恒定 24 fps、零起点、含入点不含出点的帧号。cue 写出承接依据。输出 960 × 480 H.264/AAC 审片副本和 rough.json，保留原音，无声片段补静音。示例刻意插入两秒无声檐下镜头供检验节奏，不能默认用在成片中。记录首版、返工耗时和原速观察，关对白复述因果。禁止用抽帧或自动解码代签观感。

## 动态、正式放行与入库

沿用[动态工程](../../lab/qingling/)和[时域实现](../../films/daylight09/)作开发参考。布景、人物动作及动态适配仍由单片工程实现。V9.5 的开工模板不自动生成整部电影。

- 动态项目按原技能提供 profile.json 和 lock.json，二者都声明 `"workflow":"V9.5"`。lock.release 填入 release.json 的 SHA-256，lock.proof 绑定获准静帧的 proof.json，lock.core 和各头文件等沿用原规则。自定义多布景静帧可沿用原组合工程协议。使用 V9.5 校验台协议的静帧，动态项目必须继续声明 V9.5。
- 先跑 `python lib/v95/movie.py check 运动目录 plan`。运动二进制反向导出并按场景名分目录保存 mesh.bin、volume.bin、volume.cfg，执行 `python lib/v95/movie.py match 运动目录 导出目录`。保留真实导出，禁止用静帧文件冒充。把生成的 review/geometry.json 记在 review/results.json 的 technical.geometry。可参考[读取同版网格](../../lab/fogbell/geometry.h)，其中排除的玻璃、叶片、水面须独立复核。
- 试拍最难的 3–6 秒，查看开关和切点。沿用原 gate 的 preview、release、library 检查。release 另需 technical.rough 指向实看后填写 speed 为 1 和 observations 的粗剪报告，normal_speed_review 和 art_direction 各自的 digest 与交付摘要相同。报告和检查都不能替代人的判断。
- library 只处理非空的新增技术。每项复用文件由 results.reuse 指向，JSON 记录 feature、digest 和 sets。每个被采样的布景记录 mesh（网格摘要）、speed（1）、reviewer、feedback、passed。须包含至少两套不同网格且艺术上独立的布景。换种子导致摘要不同也不算独立布景。保留同机位开关和明确入库意见。单布景仅试用，待另建多布景验收工程复核。历史签核不追改。

## 环境与回退

Linux、Python 3.12、Pillow（WebP）、NumPy、Node 24。编译还需 GCC 14、OpenMP、Embree 4 头文件及 libembree4.so.4、Noto CJK 字体。粗剪需要 FFmpeg、ffprobe、libx264 和 AAC。建议设置 OMP_NUM_THREADS=4。安装路径非标准时配置 CPLUS_INCLUDE_PATH。只运行可信的工程源码。

在空目录另行检出 `cinematic-v09.5` 可复现整套流程。回看 V09 原版使用 `cinematic-v09`。两者均可用 `git worktree add --detach 新目录 标签名`，不用覆盖当前工程。模板不会自动修改发布清单。更改共享实现须另建版本并重跑测试。V10 在跨布景动态复验及明确入库意见齐备前继续保留为研究候选。
