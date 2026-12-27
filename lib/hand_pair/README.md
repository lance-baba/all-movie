# BP-001 · 左手扶瓶，右手拧开红盖

解压后先看 BP-001.json，包含 24 fps 的 216 帧动作。使用前保留 CREDITS.md 署名。代码需 Python 3.11+ 和 NumPy，基础使用无需下载原始文件。

```python
from lib.hand_pair import pose
frame = pose(2.0)  # 试片秒数，范围 0 至 9
print(frame["cap"], frame["angle"], frame["right"]["joints"][0,3])
```

- 坐标单位为毫米，Y 朝上，台面为 Y=0，角度为度。左右手各 5 指 × 4 点，次序为拇、食、中、无名、小，世界坐标。arm 含肩、肘、腕和两处关节角。左手 basis 带镜像，不能直接当作纯旋转四元数。右手使用正交旋转。
- bottle 是圆柱主体中心，cap 是瓶盖中心。angle 包含 160 度拧开动作和离开瓶口后随手再转的 9 度。动画用五次 32 度转动，每次上升 1.5 毫米。沿用 76 毫米直径的瓶身，拟合直径 60 毫米、高 37 毫米的盖子。更改尺寸或角色比例后要重做接触检查。
- sourceTime 是原记录时间。glove 为左右手各 241 个触觉点平滑后的读数之和。触觉点有方向差异，读数之和不能解释为净力或扭矩。drive 是模拟形变输入，loosen 控制手指张开幅度。leftSecure 和 rightSecure 是编排的握持区间。渲染实际贴合情况单独采样检查。
- 原始双手数据经重定时。第 6 号记录中，右手掌姿态变化与指尖施力并非一一对应。使用两手触觉与右食指近端指间关节弯曲的峰值确定五段操作时机。左右食指、两手掌高度和掌间距离辅助调整换握、掌位和指腹。左手延后松开。肩、肘、螺纹与握姿为项目适配。没有把原手套直接套在角色骨骼上。
- 只覆盖本组左手扶、右手转的动作。尚未测试反手、不同摩擦力、双人递接、刀具和完整身体碰撞。此版本为研发试用。

## 复现

```bash
python -m pip install numpy scipy pandas mcap
python -m unittest lib.hand_pair.test_pair
python -m lib.hand_pair --out test.json
```

要重做原始分析，从 CREDITS.md 的任务目录取编号 000000、000001、000006 的同名 .mcap 与 .json 文件放入一个目录。共约 530 MB。执行 `python lib/hand_pair/research/extract.py 原始记录目录`，然后执行 `OPENBLAS_NUM_THREADS=1 python -m lib.hand_pair.research.fit_cap`。重建会覆盖两个衍生文件，宜在副本运行。使用源注释内的 SHA256 校验 MCAP，按 ROS 2 小端 CDR 提取 42 个关节、两组触觉与世界掌位，100 Hz 重采样，70 毫秒高斯平滑。三段传感器完整性和时段记录在 research/selection.json，保留第 6 段 5.5 至 17 秒的衍生通道。

另查阅了 [KINE-ADL BE-UJI v4](https://data.mendeley.com/datasets/8mf4y2srgh/4) 的双手厨房任务，公开页面标注 CC BY 4.0。下载接口返回 403，未纳入本版本。
