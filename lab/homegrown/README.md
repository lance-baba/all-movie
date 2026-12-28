# 外婆的菜篮 · 老家小院及返程装车

[选景](public.md) · [设定](WORKSHEET.md) · [复核](REVIEW.md) · [项目复用与选题](PLAN.md)

**适用范围** 主要为院中家庭戏、果蔬打包和临行返程。一个新院落和同户门前的独立车道机位。用房门、檐柱和车尾形成空间联系，没有搭连续行车动线。屋内和行车不在当前范围。

## 三维资产调用

采用项目 V08/09 核心和晴窗家的米制局部坐标，Y 向上，镜头一般朝 −Z。所有人为虚构造型。保留旧工程，拷贝本目录到新镜头时需带上 lock.json 列出的依赖。操控动作前应撤下静态副本并重烘光照。

- family.h 的 granny::actor(p) 用脚间地面作定位点。外婆约 1.6 米，灰发髻，细框眼镜，枣红衫和围裙。脸沿用系列的眼部曲面，扩了双颊，重做发型、眼角和姿态。手停在身前，未作握持。visiting.h 是上一批果果抬头看人的局部变体，保留双马尾、背包和黄外套。祖孙关系只用于本提案。
- yard.h 的 farm::dwelling、garden、furniture 可分拆重用。菜畦、辣椒串、藤架、桌凳各自成组。桌面高 0.735 米，右凳高 0.4035 米。屋檐、窗和砖墙用于背景。搪瓷杯是远景道具。改拍握杯或倒水时调用既有 lib/home 近景杯。
- harvest.h 的 farm::basket(p,yaw) 底面中心为 p，局部提耳大致相对 p 在 X=±0.25 米、Y=0.252 米。程序化编织，筐和青菜、西红柿为固定摆法。farm::pot(p) 以陶盆底面为原点。仿制商品前须实测大小、提手、托盆和承重。换姿态和路面需要单独验证运动。
- 0 号院子。菜篮中心 (-0.128,0.735,0.432)，葱盆 (1.463,0.4035,0.337)。EMPTY=1 时撤掉演员与篮子，保留盆作为伏笔。1 号车道。沿用 lab/parking 停稳的 SUV，尾门全开。菜篮 (-0.219,0.674,0.147)，葱盆 (0.244,0.674,0.169)。EMPTY=1 只撤下花盆。车里只展示静置，行车前需实际固定并检查关门间隙。
- 水平机位 0 全景，1 审核侧角。竖屏 2 主镜，3–6 局部。命名对照见 public.md。四种布置独立烘焙。主图和竖屏均按成品尺寸出图。脚本记录了图像、几何、光源与锁定摘要。

## 复现

用项目副本和独立缓存。需要 Linux、Python 3、Pillow、NumPy、Node、g++17、OpenMP、Embree 4。按安装位置指定 CPLUS_INCLUDE_PATH。

```bash
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/homegrown stills
cd lab/homegrown
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash run.sh
python pack.py
sha256sum -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
(cd "$D/1e" && EMPTY=1 ../lens 1 720 3 repeat.ppm 0 2)
```

试拍用全新缓存执行 bash run.sh 0 1，不能作正式证据。静态场景审阅与动态开拍分开。造型和布景批准之后再排搬菜、开合尾门、递物和口型。
