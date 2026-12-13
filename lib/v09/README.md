# V09 · 纯代码写实制作基线

2026-12-13 正式固定。适用于新片的环境布景、静帧选景、三维取景、时域合成与动态验收。采用本库维护者指定的视觉标准。原试拍和当时的预览记录保留，基线确认发生在试拍交付之后。

- [静态母版](../../lab/daylight)与[动态实现](../../films/daylight09)固定在 [54b5140](https://github.com/lance-baba/all-movie/tree/54b514080e441d0c106245f986da902731883f80)。分别用工程里的 lock.json 约束依赖。重建时先运行本目录的 verify.py。
- [三段 1 倍速样片与同机位对比](https://lance-baba.github.io/all-movie/daylight09/)是室外目标。制片人看过样片后确认运动保留静态质感，明确要求固定 V09。无人街景不证明人群、动作、长篇叙事或其他题材已经通过。室内仍参照 [V08 浴场](https://github.com/lance-baba/all-movie/tree/8ea895edf49f36720f4792c62f1f6598ebcdf90a/lab/lightfield)。
- 保持清晰通透的光色和有尺度的模型。先写剧情和逐镜表，先看关键帧，再试难切点和相邻帧。几何、光向、曝光、种子、时长与音轨锁定后再批量出片。每个镜头的摄影机、遮挡和引起叙事变化的动作从三维求解。禁止用静帧平移替代动态。声画按 [制作技能](../../skills/cinematic/SKILL.md) 复验。
- 锁定资产和验收方法，允许新场地适配。对太阳、材质、景深、采样和临时加速策略逐项说明继承与替换。不同景深、色彩或动效不得无条件复制。新技术在片内隔离，两个不同布景同机位开关与正常速度复验后，才能另行请求升级基线。保留原锁与链接。

## 证据与适用范围

|模块|验证场地|采用范围与限制|
|---|---|---|
|环境反射|[玻璃](../../films/daylight09/review/031-r.webp)、[湖面](../../films/daylight09/review/151-r.webp)|近景逐视角反射，远楼可简化。不能直接推到室内镜面|
|几何风场|[柳岸](../../films/daylight09/review/151-w.webp)、[街角](../../films/daylight09/review/271-w.webp)|保留根部约束和时变遮挡。水面只有波纹法线|
|时域处理|[建筑](../../films/daylight09/review/031-t.webp)、[街角](../../films/daylight09/review/271-t.webp)|对齐深度并隔离切点。薄结构有软化，需逐镜看|

[复查与成本](../../films/daylight09/REVIEW.md) · [连续正常速度播放记录](../../films/daylight09/review/playback.txt) · [原始指标](../../films/daylight09/review/switches.json)。制片人确认针对三镜整体观感，未逐项声称人工测量或指定设备与倍速。正式基线与单片技术预览分别管理，不追改历史签核，后续影片不自动获得艺术放行。
