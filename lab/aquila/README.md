# 金雕 · A01 滑翔结构样片

## 建模前选片

只做真实金雕，冻结在滑翔的一瞬间。世界坐标 X 沿翼展，Y 向上，Z 向喙。以下照片已实际观察，均只供比对，不参与渲染。

- [Giles Laurent，翼下](https://commons.wikimedia.org/wiki/File:015_Wild_Golden_Eagle_in_flight_at_Pfyn-Finges_%28Switzerland%29_Photo_by_Giles_Laurent.jpg) 取连续宽内翼、外端指羽分离和尾扇的暗缘。舍弃转弯造成的远翼缩短作为长度依据。
- [La Cañada，翼背](https://commons.wikimedia.org/wiki/File:Aquila_chrysaetos_La_Canada_2012-01-14.jpg) 取后收的肘、前探的腕、棕金斑驳和短促颈线，不照搬背景及亮斑位置。
- [Richard Bartz，头部](https://commons.wikimedia.org/wiki/File:Steinadler_Aquila_chrysaetos_closeup2_Richard_Bartz.jpg) 取眉下深眼窝、蜡膜和弯钩，舍弃竖颈站姿。
- [屈腕瞬间](https://commons.wikimedia.org/wiki/File:Golden_Eagle_in_flight_-_5.jpg) 取前缘厚度与相互遮挡，不采用着陆的腿姿。

反例见 [上轮](../living/REFERENCES.md) 第 152 帧，重点排查梳齿、松果胸、飘带尾。先看纯轮廓与侧面，再看原视线、灰模、彩色、手机缩图。

## 内部静帧筛选 · 仅全身滑翔

![翼背](rgb0.jpg)
![翼下](rgb1.jpg)

两张为同一网格、同一滑翔姿势、两个视角。全程序生成，560508 个三角形，1280×720，每像素 24 次采样。使用 daylight 网格与 Embree 加速，研究专用正交相机、光照与程序化虚焦背景。没有导入外部模型、照片贴图或生成图。经验可复用，尚未绑定动画骨骼。

- 先检查六个角度的轮廓与灰模，另看侧面喙线和头颈特写。修正外翼根部台阶、独立眉杆、圆球状下颌。羽片末端加密采样，减少直线锯齿。内翼用封闭前缘支撑多层覆羽，飞羽在外翼逐渐缩窄；近远翼分别调整后掠量。
- 原片第 152 帧作为失败对照。全身原尺寸和 384 像素缩图中都能读出承重的内翼、分离的指羽和完整尾扇。翼下的足趾略简，尾扇边沿偏整齐。斜前方 5 的前缘像硬条，特写 4 的眼睑与喙部缺少细节，暂不展示。下轮先修这两处，再验收屈腕与拍翼。
- [斜视辅助参照](https://commons.wikimedia.org/wiki/File:Aquila_chrysaetos_3_%28Martin_Mecnarowski%29.jpg) 只比对外翼扭转，不复制收翼姿态。对照板从左至右为实拍、旧凤凰、灰模、彩色。实拍与板图仅供本地审核。详见 [内部记录](study.json)。
- V10 三景冷校准和 74+4 项测试通过。仅对入选图运行 visual_refs 材料校验。编号为研究视角，无原片机位合成，未做动态、双画幅或独立签核，正式状态 HOLD。

## 复现

Linux 需 g++、OpenMP、Embree 4 和 FFmpeg。在仓库根目录执行以下命令。

```bash
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash lab/aquila/check.sh
```

检查 D 中的 a.jpg、b.jpg 与 rgb*.jpg。手动将上文翼背、翼下、斜视三张参考图的副本分别置于 D 中的 13.jpg、0.jpg、19.jpg 后可运行 bash lab/aquila/board.sh。来源版本和编码器不同会改变摘要，重拍后需重新看图。禁止直接沿用内部结论签发影片。
