# 出门前的十分钟 · 原创物件 01

[手机选图](https://lance-baba.github.io/all-movie/sunny-home/kit/?v=gh02) · [GitHub 图册](https://github.com/lance-baba/all-movie/tree/gh-pages/sunny-home/kit) · [家庭和外景计划](PLAN.md) · [户型坐标](../sunny-home/README.md) · [静物复核](REVIEW.md)

先按镜头选单件，不必带全屋。所有尺寸是布景尺寸，单位米，Y 向上，偏航用弧度，正面局部 +Z。拍同一物件保留本表参数和材质。光场按几何状态分别烘焙。已完成静景，不涉及授权商品或外部模型。

| 编号 | 源文件及入口 | 尺寸、落点和状态 | 复用边界 |
| --- | --- | --- | --- |
| CAT-01 | [companion.h](companion.h) · kit::sitting(at,yaw,look,pitch) | 坐姿约高 0.43。原点在躯干正下方，头部转角相对身体。窗边抬头 (-0.22,-0.17)，转头低看 (-0.84,0.405) | 脸、毛色、耳和须沿用 [《就抱一下》](../../films/one-hug-final/cat.h)，新坐姿附眼窝、耳根、弯尾和支撑。转耳、跳跃、抱起需另做动作 |
| PLANT-01 | [botanics.h](botanics.h) · kit::wheat(base,yaw,37) | 托盘底心，直径 0.158。种子 37 固定 224 片叶的高低和方向 | 同一盆不改种子。干湿土、浇水、咬叶另验 |
| CUP-01 | [carry.h](carry.h) · kit::flask(at,yaw,capped,spare) | 杯底，主体直径 0.072，提环顶高 0.254。杯身可握的高度约 0.06 至 0.14。spare 为取下的杯盖底心 | 杯盖连提环一起移动。当前上盖两态为固定摆位。水面、液体、螺纹运动另做 |
| BOX-01 | [carry.h](carry.h) · kit::lunch(at,yaw,sealed,spare) | 盒底，盖板约 0.206 × 0.139，总高约 0.09。两扣轴在盖底上方 0.007，局部 z=±0.069。spare 为盒盖底心 | 闭合和打开两态。开扣后预留活动空间。下层未做可拆内胆 |
| CLOTH-01 | [carry.h](carry.h) · kit::gingham(p,yaw) | 0.408 × 0.268。原点取桌面中心落点，固定织纹与收边 | 不能缩放冒充野餐垫。移走橘子用 [原件](../../lib/home/objects.h) 的果心坐标。拿布、风吹另做形变 |

### 换一次景

按 [main.cpp](main.cpp) 的包含顺序使用厨房造型、材质和家庭织物库。companion.h 已包含原猫组件，同一单元勿再 include cat.h。每次环境重建在建模前调用一次 home::begin()。组件内部恢复父变换。下列点位来自 [variants.h](variants.h)，同一时刻杯子只保留一个实例。

```cpp
// 原点是世界坐标。下述两行二选一
kit::flask({-3.262,.75,-.549},.33,true,{});  // 餐厅
// kit::flask({3.362,.759,.018},.29,true,{});  // 书桌
kit::wheat({-4.128,0,.356},.25);
kit::sitting({-4.508,0,.474},-2.82,-.22,-.17);
```

| TAKE | 画面 | 镜头号 |
| --- | --- | --- |
| 0 | 餐桌收好，猫抬头 | 0 主图，1 反角，3 窗边，4 竖猫，7 麦苗，9 竖杯，10 俯拍 |
| 1 | 杯与盒打开，猫低头 | 3、4、10 对应上一行同镜位 |
| 2 | 书桌放杯，沙发旁摆猫和麦苗 | 6 竖杯，8 大环境 |
| 3 | 留打包餐桌，撤下猫和麦苗 | 用 0、9 或 10 单独试桌面 |

制作锁在独立副本重建，lock.py 从原屋 social.h 只替换摆桌调用，产物在 D，不改原屋。依赖同晴窗家，另需原片 cat.h。运行时在项目根目录先检查两个核心。在样片目录选择一种工作方式。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd lab/day-out-kit
export D="$(mktemp -d)"
# 快速看开盖与猫的视线。换 TAKE 重新运行，不能混用缓存
TAKE=1 bash sample.sh 10 3 4
# 在独立副本完整重建
export D="$(mktemp -d)"
bash build.sh
```

完整构建后可在 D/3、D/state1、D/state2 里按对应 TAKE 单换相机。例：在 D/state1 执行 TAKE=1 ../lens 3 720 4 new.ppm 0 4。大图目录 views，原始几何与光场校验值在 review/angles.json。脚本每次完整编译用同一台机器约数秒至十余秒，取景成本受采样、画幅和演员数量影响。本次三组各 20 个家庭材质槽，含猫和麦苗约 279 万三角面，撤下后约 237 万。后者不拍猫更合适。手持镜头另撤掉静态副本并重烘，不直接沿用桌上的盖子。
