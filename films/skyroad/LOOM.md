# 踏风 · 衣料四版

[同机位对照](https://lance-baba.github.io/all-movie/weightless/loom/) · [第三版](CHIFFON.md)

试验问题是手腕停下来后，袖口能否继续运动，迎风展开和负手时的轮廓是否跟着改变。镜头、动作时间、脸、围巾、发型、音乐与第三版一致。对照同时改了裁片、着色和求解方式，无法从这组画面单独推断每项改动的贡献。

## 文献与实现的关系

- [Wang、O’Brien、Ramamoorthi，2011](https://graphics.berkeley.edu/papers/Wang-DDE-2011-08/Wang-DDE-2011-08.pdf) 把拉伸、弯曲和方向性分开研究。本次给经纬、斜向和跨两点的弦长不同约束。弦长只近似弯曲，参数按试拍调整，未使用实测丝绸样本。
- [Macklin 等，2016，XPBD](https://matthias-research.github.io/pages/publications/XPBD.pdf) 参考式 16–18，以柔度除以步长平方，累积每个约束在一个子步内的乘子。袖筒和后摆保留上一步的位置和速度。
- [Macklin 等，2019，Small Steps](https://matthias-research.github.io/pages/publications/smallsteps.pdf) 参考将显示帧细分的办法。每秒 24 帧，每帧 12 个子步，每步 4 轮松弛。这里使用多轮以压低局部误差，并未复刻论文的单轮实验。
- [Irawan、Marschner，2012，作者摘要](https://www.cs.cornell.edu/~srm/publications/TOG12-cloth.html) 解释纤维、纱线与观察方向的关系。插值布面纵向切线，沿两个方向设置不同宽度的高光。该简化光照没有逐根模拟纤维。

## 边界

仅两只袖子和两片后摆使用布网。胸襟保留原有参数曲面，改用有方向的高光。风力按布面法线和相对风速估算。碰撞使用上臂、前臂胶囊和后摆限位，缺少全身与层间自碰撞。辅助牵引和最大偏移限制用于避免大幅动作翻袖。快速动作和接缝处可能产生局部拉伸。为保持连续状态，必须从头顺序模拟。抽帧模式只跳过绘制。

## 运动记忆对照

固定肩膀，同一阵风、时间和衣袖，一组平举不动，一组用 12 帧抬起约 24 度再返回。两组之前完全相同。回到同姿势当帧，袖口最低裁片标记的距离为 63.83 mm，第 4 帧 88.27 mm，第 12 帧 30.29 mm，第 16 帧 12.30 mm。持续来风下第 24 帧又到 50.97 mm。这个实验只能说明运动历史影响后续形状，不能证明材料已经符合真实丝绸。

## 复拍

本次使用 V10 三景校准，输出摘要 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。旧版默认不开 LOOM。依赖见原片说明。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v10/movie.py demo "$D/cal"
bash films/skyroad/loom-memory.sh
bash films/skyroad/loom.sh
bash films/skyroad/loom-compare.sh /path/to/third/take.mp4
```

对照为第 4 到第 11 秒的相同裁切，640 × 640，无声。主片 12 秒，800 × 400，24 fps，4 采样。将 loom.html 作为 index.html 与 take.mp4、poster.jpg、compare.mp4 和 both.jpg 放在同一目录。

## 本次测量与局限

- 288 帧的时间、镜头编号、投影脸宽与下颌宽、环境遮挡记录与第三版相同。七秒对照解码为 168 帧。
- 每帧每片衣料先对至少一端可动的经纬边求长度绝对相对误差均值，再跨帧跨左右平均。袖筒 1.62%，后摆 1.97%。不含对角线、弯曲约束与两端均固定的边。
- 峰值复查通过同序重算，四片衣料共 1152 行采样日志一致。视频 7.50 秒，右侧袖网（side=1）节点 551 到 552 的边由静长 16.328 mm 拉至 30.685 mm，局部误差 87.93%。后摆单边最大误差 18.93%。收臂及肘弯附近的形变仍不适合作物理量测或超近景标准。应继续处理约束集中处的应力和层间碰撞。
