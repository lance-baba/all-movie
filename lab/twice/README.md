# 再敲两下 · 纯代码静帧试拍 01

[手机审片](https://lance-baba.github.io/all-movie/twice/) · [杯口](review/cup-hero.webp) · [街口](review/street-hero.webp) · [缝口](review/gap-hero.webp) · [工作表](WORKSHEET.md) · [自审](REVIEW.md)

虚构短片，规划约 45 秒。三张图先检验道具、空间和光线。此批不含运动、声音或真人表演。主图保留 1600 × 800 无损 WebP，手机图 390 × 195。网页使用小图，点击看高质量 JPEG。素材由本仓库代码直接计算，无导入图像、图片生成模型或外部网格。

## 拍摄依据

从 V9.5.1 开工表出发，按 V9.5 手册中的多布景组合工程实施。采用 [V09 核心与 V08 烘焙](../../lib/cinema/)，保留固定构建器生成的 tracer.h，每条主射线命中后调用 shade。复用北廊世界空间噪声、薄透镜分层取样及高亮扩散。新增工作灯照度、光源遮挡与沿视线的尘雾积分。保留单片扩展，不改正式引擎。确定性网格建模，表面损耗以米制场景坐标取样。

- cup 局部道具按五倍几何尺度生成，底圈、把手、铆点、滚边和碎屑有独立几何，掉漆取决于位置。锐焦在靠近杯口一侧。未调用震动组件，留到动作试拍。
- street 以倾斜楼板和残留的隔墙交代坍塌方向。太阳与车辆反射进入积水。外楼窗格、雨篷、空调、管线和碎料按场地放置。结构破坏为美术构造。
- gap 共用救援车代码，贴近地面看出去。重搭外墙、车位、灯和外露楼板。灯架、尾灯、侧面补光按遮挡计算。外部辅助灯位于画外。切换旗标 32 关闭局部照度和相应散射，保留灯具本身和静态烘焙。
- 三个搭景属于一个故事地点。机位、天色和比例不同，不能算三次跨场景复用。下一步如获批准，先验证黄昏至夜间的时间交代、车辆朝向和声源对应关系。

## 复核

在仓库根目录运行。原版快照不写入新记录。

```bash
python lib/v95/movie.py verify
python lib/actions/archive.py list
python lib/v95/movie.py check lab/twice stills
```

重拍需 Python 3.12、Pillow、NumPy、Node、Noto CJK 字体、g++、Embree 4 与 OpenMP。使用相同层级的新目录，保留原图和锁。D 与 SITE 必须尚不存在。按实际安装设置 Embree 头文件搜索路径。

```bash
mkdir lab/twice-replay
cp lab/twice/*.{py,cpp,h,html} lab/twice/{WORKSHEET.md,REVIEW.md,profile.json,lock.json} lab/twice-replay/
cd lab/twice-replay
export D="$PWD/../twice-cache" SITE="$PWD/../twice-site"
python shoot.py capture
```

拍摄前先校验布景锁。D 保存本机临时网格、字形、体积和 PPM。仓库保存源文件、渲染摘要、无损审片图和网页文件摘要。用 [proof](review/proof.json) 绑定本批结果。控制组仅做单变量检查，每镜另有侧机位。未写入视觉批准，未放行动画或技术入库。
