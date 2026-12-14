# Cinematic 1.7 双轨制作手册

[技能](../../skills/cinematic/SKILL.md) · [调度器](dual.py) · [《六岁》实测](../../films/six/) · [历史 RC](README.md)

先看同一套场景、摄影和动作能不能讲清楚故事。粗剪改好，再花时间精拍。正式母版、用户确认与技术入库仍由原有流程独立控制。

|用途|帧率|每像素主采样|判断标准|
|---|---|---|---|
|Preview|12|1 → 4|剧情、构图、声音、切点|
|Production|默认 24，可选 30、48、60|4 → 9 → 16 → 25 → 36 → 49|全部预览项，加动态细节、原速动作与时间稳定性|
|原版母版|按原工程锁定|7×7|原 [studio](../v10rc/) 与 [archive](../actions/) 门禁|

## 使用方法

当前完整双轨适配器是青岭站。车辆和海燕号保留 1.7 RC 的独立试拍逻辑，不能套用青岭站的误差范围。其他场景须移植时间、采样、测量和原有艺术门禁，做独立机位与时间测试。身份、接触和未知风险会被拦截，回到原档复核。接新片无需改动旧片。

1. 使用 [profile.json](../../films/six/profile.json) 的字段，保持双轨共用一份档案。tickRate 指一秒多少刻度。cuts 以刻度表示闭区间，peak 为镜内秒数，box 为归一化左上右下坐标。首帧为 0。不能在目标帧率精确落帧时停机，先改切点。不得变速、补帧或丢帧来凑时长。
2. 青岭站编译依赖原项目的已审缓存，见[原版复拍](../../lab/qingling/)。保留原材料、机位、针脚、空场光照体与搪瓷光学。每帧以 (帧号 + 0.5) / fps 计算物体时间，按总帧数确定机位进度。每像素分层发射主光线，保留原有次级射线、茶杯局部补光、遮挡判断和运动重建。光照体、网格和程序摘要一致才能复用。切镜或升档时重建时间窗口。
3. 开工前预检，先出计划，绑定好的缓存记为 Q，输出路径必须是新的。以下从仓库根执行。

```bash
python lib/v95/movie.py verify
python lib/v10rc/regression.py
python lib/actions/archive.py list
P=films/six/profile.json
D=$(mktemp -d)
python lib/c17/station/build.py "$Q" "$D/bin"
python lib/c17/dual.py "$P" preview
python lib/c17/dual.py "$P" production --fps 24
python lib/c17/dual.py "$P" preview --bin "$D/bin" --out "$D/prev"
python lib/c17/dual.py "$P" preview --check "$D/prev"
```

4. 剪出带声预览。逐镜确认构图、角色与信号、相邻剪辑点和观众理解。先试拍最难的短镜并复查原速。单独试拍用独立计划，不能复用整片批准或反过来签字。确认后再执行以下命令，随后复审全片、走原有放行与入库。不将技术检测当作艺术许可。

```bash
python lib/c17/dual.py "$P" production --fps 24 --bin "$D/bin" --out "$D/prod"
python lib/c17/dual.py "$P" production --fps 24 --check "$D/prod"
```

## 自动检查与局限

- 每镜从本轨最低档开始，保留首、中、尾、风险时刻的同时间 49 次采样探测点。以每隔 8 像素一点的 RGB 数据，在扩散和颗粒前比较全幅和局部。预览全幅及局部 PSNR 下限为 20、18 dB，平均绝对误差上限为 16、21。Production 对应 25、23 dB 与 8、10。此为青岭站的初筛值，稀疏网格会漏掉细线。49 档与自身比较无独立证明力，必须复看动态和高分辨率参考。
- 为保留时间邻居，青岭站每次连同整镜输出一起测量。任一帧或区域越界，自动重拍该镜，既有合格镜头不跟着重拍。最高档失败报 HOLD。异常退出后保留修复依据。物理接触、模型质量、过度柔化、轻微闪烁和故事吸引力仍需目检。曝光变化、低帧差与异常跳帧是提示，不替代人工判断。
- 每档保留失败决策和实测时间。检查帧率、每帧时间戳、分辨率、时长、帧数、最差探测值、运动和成品摘要。--check 对实际文件和测量点复核，离线档案只能重放记录。仅在最后封装时允许有意的定格字卡。媒体交付按每部片的播放器和音轨独立测试。
- 原始参考、编译、重拍、封装和审查分别记录。不能把小样或低分辨率试拍的速度外推到整片，也不能把不同场地当成同一速度基准。

```bash
python lib/c17/test_dual.py
python lib/c17/test_gate.py
python lib/tiers/test_tiers.py
python lib/c17/check.py films/three-horns
python films/six/verify.py
```
