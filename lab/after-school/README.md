# 放学以后 · 地点与演员试镜
[图册](https://lance-baba.github.io/all-movie/sunny-home/after-school/) · [角色与选题](public.md) · [工作表](WORKSHEET.md) · [检查记录](REVIEW.md)

本目录的造型、摄影机和道具在本项目内使用。全部为有厚度或曲面的三维几何，文字是场内标牌。沿用自有四号晴窗家外景系列风格。无商品授权或实测含义。图册可选场景和造型，尚未做影片动态放行。

## 调用与落点
沿用单编译单元 main.cpp 和影院核心，米制，Y 向上，正面朝 +Z。所有场景地面主站位 y=0。camera.h 中 cast() 可以单独撤下。kids::student(编号, 脚间点, 身体偏航, 头部相对偏航, 服装) 取弧度。编号 0 果果、1 阿禾、2 小满、3 林川。服装 0 日常背包、1 短袖、2 帽子围巾与手套、3 户外夹克。只检验过图册搭配。人物沿用上一片的面部曲面与五官，手臂和腿为静态曲线。身高为设计值，发型、帽子有额外高度。不能将静态网格直接当成已绑定的行走、说话或手持动作。

|ID|地点|复用与动作前检查|
|---|---|---|
|0|school|desk() 用地面中心，台面 0.765。正中间过道两侧最内桌心 X=±0.987。笔袋在桌面，待拆盖与拉链再拍开袋。|
|1|mall|books() 底部在原点。门口书台 X=±1.765，顶面约 0.801。去掉书堆后另放要拿的书。仅店门及局部商场。|
|2|sea|parasol() 定位伞杆根部。桶心 X=0.612，Z=0.196。桶中有沙和露出沙面的铲柄。近岸只适合定景。|
|3|dunes|路牌 X=0.929，Z=-0.516。落地袋与水壶同组。后景沙丘有坡度，只在前景平地安排站位。|
|4|snow|雪人底面中心 (0.653,0,-0.218)，窗户为透光色块，木屋外立面。雪地外套是加帽围巾的试装。|
|5|stop|牌面中心 X=-1.342，长椅坐面约 0.469。16 路和 12 路为虚构支线，路线图下方小格无站名。候车区未接入车辆。|

## 复现
依赖项目的原始目录和固定核心、Noto Sans CJK、Python 3、Pillow、NumPy、g++17、Embree 4、Node、OpenMP。先验证上游，再在独立副本内复拍，头文件目录按需配置 CPLUS_INCLUDE_PATH。控制机位 0/1 横幅，2 至 5 竖幅。全景 1920×960，空镜 1552×776，竖幅 540×960。负例与复验见上游流程。

```bash
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/after-school stills
cd lab/after-school
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash run.sh
python pack.py
sha256sum -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
# 复拍一张带人物的海边竖图
(cd "$D/2" && ../lens 2 540 4 repeat.ppm 0 2)
# 空镜使用独立几何与光照
(cd "$D/2e" && EMPTY=1 ../lens 2 540 4 empty-vert.ppm 0 2)
```

修改道具或人物后重新烘焙。单独试景可在全新目录用 bash run.sh 0 1，只产生小尺寸试图，不能直接打包。角色函数位于 pupils.h，城市场景在 town.h，户外地貌在 away.h。绘制用字形只作为现场物件标记。镜头内取景随位置改变，片中不同场景不能直接拼成连续地理空间。
