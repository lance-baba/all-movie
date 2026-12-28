# 家庭物件库 · 晴窗版

[手机看 11 组同机位对照及换场试拍](https://lance-baba.github.io/all-movie/sunroom-detail/) · [完整调用示例](../../lab/sunroom-detail/)

本项目原创程序化网格与材质，按本仓库 Cinema 08/09 单编译单元方式组织，无外部商品模型或贴图。可单独选件，也可整套摆放。尺寸以米计，Y 向上，偏航用弧度，正角把 +Z 转向 +X。坐标相对于当前父坐标系。

|文件|入口和定位点|可调整内容|
|---|---|---|
|objects.h|mug、coaster、fruitBowl、peelStrip 用底面中心，mandarin 用果心|杯子位置、转角、液面高度、釉色，橘子半径和外观编号|
|paper.h|book、journal、remote 用底部中心|位置、转角、封面色，内页图案仅为排版示意|
|tabletop.h|top 用台板底部，arrangement 用上表面中心，planter 用盆底|整组随父级移动，台板厚 49 毫米。单用物件时按需调用|
|linen.h|pad 用中心和半尺寸，scatter 用枕心，blanket 用扶手中心下方地面|坐痕深度、靠枕转角与条纹，毯子适配约 70 厘米高的扶手|
|entry.h|tote 用挂钩，catchall、slide 用底面，outlet 用墙面点和线尾点|朝向、鞋色、线尾位置。鞋面向局部 +Z|
|surface.h|begin 和 bind 保存本次建模的局部坐标|木板、釉面、果皮、纸、织物、仿皮和塑料等表面|

### 在新场景使用

复用 [main.cpp](../../lab/sunroom-detail/main.cpp) 的包含顺序。engine.h 后加载 [materials.h](../../lab/sunroom-detail/materials.h) 及其 shapes.h，再包含 tabletop.h 或 entry.h。若已有自己的 surfaces 函数，保留本地着色逻辑，在入口加入下方转发。材质编号 32 到 59 给本库，60 起由文字系统使用。

```cpp
// 在 surfaces(int &k,V &c,V &n,V p) 的开头
if(k>=32 && k<60){ home::surface(k,c,n,p); return; }

// 每次完整场景重建开始时一次，先于任何 home 调用
home::begin();
// 以下假设 a 和 b 是两处水平桌面的世界坐标，当前父变换为单位阵
home::coaster(a);
home::mug(a+Y*.0066,-.58,.074,0x297972);
home::mug(b,.78,0,0xb65732);
```

装液高度为 0 时空杯，正值限制在 29 至 84 毫米。转动整组时用 pose 并恢复 F，禁止只改网格而不改材质坐标。当前每次构建有 28 个纹理坐标槽，整套日常场景已用满。新增物件先移除出画的组合，或在同一父级内共享同类织物的槽。不要在已有几何中途清空绑定。近景网格成本较高，整屋约 164 万三角面。

新工程将实际使用的头文件加入制作锁，复现旧镜头使用当时的提交。静物变动后重新烘焙。若道具需要被拿起，将静态副本从布景和烘焙中移除，单独建运动实例，复核抓握、阴影、液体和碰撞。软包、毛毯、挂包和线缆均为固定造型。

### 整屋布景

拍同一户人家先看[晴窗家选景和机位表](../../lab/sunny-home/README.md)与[俯视图](../../lab/sunny-home/views/map.jpg)。七个区域共用同一住宅坐标。厨房和旧客厅的局部坐标不能直接当全屋坐标。集内固定生活物件与日照，临时取走的东西须从环境里撤下后再烘焙。当前为静态试景。

### 宠物、盆栽和随身物件

优先查[物件尺寸、调用参数与机位](../../lab/day-out-kit/README.md)，再看[选景计划](../../lab/day-out-kit/PLAN.md)和[手机对照图](https://lance-baba.github.io/all-movie/sunny-home/kit/?v=gh02)。CAT-01 白猫、PLANT-01 陶盆麦苗、CUP-01 随行杯、BOX-01 分格饭盒、CLOTH-01 格纹布巾均可单独调用。拍桌面可用 TAKE=3 撤下猫和麦苗。新件单独放在 lab/day-out-kit，不修改旧片的材质库和模型锁。

### 楼下的树荫

[外景 01 的坐标、摆法与机位号](../../lab/courtyard/README.md) · [手机看三种摆法和五个方向](https://lance-baba.github.io/all-movie/sunny-home/courtyard/?v=courtyard01)。BENCH-01、PATH-01、TREE-01 共用同一场地。TAKE=1 是空椅，TAKE=0 是放杯和饭盒，TAKE=2 是铺餐巾和带橘子的状态。选一套复拍。室内到室外以剪辑衔接。

### 车尾这一米

[外景 02 的车位、后备箱摆法与机位](../../lab/parking/README.md) · [手机对照尾门与装载](https://lance-baba.github.io/all-movie/sunny-home/parking/)。家用 SUV 停稳时使用。机位 0 看门开度，机位 2 对照空箱、买菜、出游、取走行李箱，机位 7 从车内看人。行车和人物搬运动作须另拍。

### 桥边的午餐

[外景 03 的坐位、物品与机位](../../lab/picnic/README.md) · [手机切换野餐摆法](https://lance-baba.github.io/all-movie/sunny-home/picnic/)。从车里带来的绿色提袋可按 TAKE=3、4、0 依次取景。机位 0 交代公园，机位 2 对照物品，机位 7 回望步道。野餐垫和小餐巾是两件独立物品。
