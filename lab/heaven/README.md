# 天阙 · 《一剑凌霄》云上段

**当前选用 [《云桥掠龙》](flight/)** · [观看 24 帧试拍](https://lance-baba.github.io/all-movie/cloud-bridge/?v=a7d5cf1)

后续沿用 `4457c61` 的龙体比例、侧向掠过、机位和原桥谷布景。用户认为《迎龙》正面龙头失真，不采用该版近距离迎面构图。新增建筑也暂不混入。此选择仅确定制作基准，正式收片仍待验收。

[第十一轮 · 鳞面反射、粗糙度与发丝光照](ROUND11.md)

[第十轮 · 鳞片排列、搭覆检查与表面表现](ROUND10.md)

[第九轮 · 独立排鳞、腕掌与背鬃](ROUND9.md)

[第八轮 · 龙肩的连续网格、鳞片与鬃毛](ROUND8.md) · [研究资产与复拍方式](assets/river-dragon/README.md)

**HOLD，研发分支。** [24 秒新版与旧版对照](https://lance-baba.github.io/all-movie/weightless/heaven-audio/)只有声音与高度示意。这里研究山门到内殿的一个连续段落。旧版全片未替换。原始照片和私人角色数据不参与本研究。第三轮改为主观飞行，全程不画第三人称角色。没有静帧签核、动态样片、可入库动作或发布母版。

[天阙行旅图](https://lance-baba.github.io/all-movie/weightless/heaven-route/?v=flight3) 可在声音时间轴上查看本轮机位、俯仰、高度和朝向。[第二轮记录](ROUND2.md)列出摄影、地标与重复建筑同机位对照。

[《问天》配乐工程](score/)可独立重建配乐与分轨。试听页默认播放新版，旧混音保留作对照。

[第三轮记录](ROUND3.md)列出近景、地貌和生物的同机位复查与未解决项。

[第七轮记录](ROUND7.md)覆盖固定环境、龙的造型和七个补拍位置。[第六轮记录](ROUND6.md)与[第六轮计时](timing.json)覆盖间接光、软阴影、龙头和渲染效率。[第五轮记录](ROUND5.md)保存岩层和植被复查。[第四轮记录](ROUND4.md)保留近瀑、龙肩和上次计时。完成环境校准后可用以下命令替代下方 A、B 两套渲染与检查。两个命令正常完成都返回 3（HOLD）。

```bash
bash lab/heaven/bench "$work/diagnostic"
python -B lab/heaven/check_research.py "$work/diagnostic/ref" "$work/diagnostic/fast"
```

## 调度

同一个世界，一条三维曲线。视线跟随原相机，旧角色轨迹仅作为安全距离对照。没有按时间替换场景，近处的树、山门和飞檐会真实遮挡远处物体。t=24 是曲线末端检查点，若将来做 24 fps 动态，对应帧号为 0 至 575。

|时间|画面意图|听觉线索|
|---|---|---|
|0–6 秒|贴近峡壁树冠，鹤群在头顶横切，远处只能看见山门|长笛与筝声对答，3.6 秒换成短弓和鼓|
|6–8 秒|镜头侧倾，约 7.21 秒从铜日纹下方穿过山门|先抽空声音，7.18 秒响钟|
|8–13 秒|青龙先从右侧横过，从钟楼方向经过云桥上方。镜头倾斜绕向桥头|龙吟在左右声道间移动，留出尾声|
|13–20 秒|侧掠长桥，约 14.55 秒开始陡升，露出主殿上层|竖琴下行、长笛上扬，16.2 秒转入大调|
|20–24 秒|看清观星台、阶梯山城和主殿上方的金叶神树|管弦齐奏、第二次钟声和筝声|

## 从干净目录复核

在含 8685860 和本目录检查工具的完整研发分支运行。使用 Linux x86-64、GCC 14、Embree 4、OpenMP、Python 3、NumPy、Pillow、SciPy、FFmpeg。注意 -march=native，跨处理器不承诺二进制或像素相同。原版源文件保留，build 在临时目录装配已有天空、材质与动植物。换基础库要重新检查文本补丁和所有样张。

```bash
work=$(mktemp -d)
bash lib/v10rc/start "$work/base-check"
python -B lab/heaven/test_heaven.py
python -B lab/heaven/forms.py "$work/objects"
git worktree add --detach "$work/replay" HEAD
# 以下四步预期均返回 3 表示仍须内审。其他非零退出都应停下来查原因。
python -B lab/heaven/review.py "$work/A"
(cd "$work/replay" && python -B lab/heaven/review.py "$work/B")
python -B lab/heaven/screen.py "$work/A" "$work/B"
python -B lab/heaven/check_research.py "$work/A" "$work/B"
python -B lab/heaven/continuity.py "$work/A" "$work/B"
# 只生成本地音频和试听页
mkdir -p "$work/heaven-route"
bash lab/heaven/listen "$work/heaven-audio"
python -B lab/heaven/score/fetch.py "$work/vsco"
python -B lab/heaven/score/tianque.py "$work/vsco" "$work/take"
python -B lab/heaven/score/master.py "$work/take" "$work/heaven-audio"
python lab/heaven/page.py "$work/A/track.csv" > "$work/heaven-audio/index.html"
python lab/heaven/chart.py "$work/A/track.csv" > "$work/heaven-route/index.html"
# 另需旧提交的完整历史
python lab/heaven/visibility.py "$work/visibility.json"
cmp "$work/visibility.json" lab/heaven/visibility.json
```

- 两个目录各渲染十一个离散位置。每处含 1600×900 九采样主图、三个灰模角度、无体积雾、有雾、侧机位和手机尺寸，每套 88 份。screen 重读 RGB 并比较两次结果，检查雾、视差、亮部和尺寸漂移。输出的通关信息仅供技术诊断。严禁改用旧版签核。
- 577 处采样检查相机方向与位移、相机到旧角色头部参考点的静态遮挡及周围 20 个方向的短射线。近处六群鹤用鸟身中心，龙用每半米的脊线，比对相机和参考点。报告中的 path_m 与 climb_m 沿用旧角色的参考轨迹，实际机位里程与爬升由 continuity.py 单独计算。没有检测每一根羽毛、龙须、远方鸟群、动物与建筑之间的穿插或帧间连续碰撞。
- 管弦乐采用 CC0 单音录音，筝声和环境音在本地合成。事件依据上表手工定时，尚未按每条路径自动重算。试听页只用飞行高度数据。试听分轨分别调过增益。重混时使用未做母带处理的 WAV。
- 研发动作清单含御剑侧倾、掠门、龙身波动、群鹤振翅、越桥爬升。尚缺原速、接触和换道具验证。转入正式流程时按仓库 AGENTS.md 另建批次，完成新场景造型与保护清单、studio 适配、独立内审、用户艺术确认，再试拍。禁止用此目录导出影片。

## 第一轮制作方否决记录（69e60a0）

|帧号|判断|
|---|---|
|015|右下瀑布有空隙和线束感，右侧岩壁缺少小尺度侵蚀。|
|124|山门能读出，左侧松枝有锯形色块，灯笼近看发光均匀。|
|214|龙身与塔的尺度清楚，吻部像拼接硬壳，眼神和口腔仍需重塑。|
|312|桥与翼楼有前后关系，上方水流缺少汇水地形和飞沫。|
|429|右上峰顶切面过大，左侧整齐重复的圆饰削弱主殿的独特性。|
|556|神树与殿宇有明确大小关系，左边孤峰和远端塔基的地形结合仍然生硬。|

下轮优先在无雾灰模中解决近景，再回到同一机位对照。不要试图用采样数或雾量掩盖几何问题。
