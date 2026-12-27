# 手部动作库 0.1 · 研究版

在包含 lib 的目录运行。只看演示时，在解压目录执行 `python -m http.server 8000 --bind 127.0.0.1`，浏览器打开 <http://127.0.0.1:8000/preview/>。可直接打开 preview/demo.mp4。仓库内的页面在 lab/hand-motion/。页面轨迹统一以 4 秒演示，刻意缩短实验等待。视频保留原伸手与收手时长，调整持物时长。

## 第一次使用

运行库需要 Python 3.11+ 和 NumPy。导出的 JSON 包含五指各四点、估算的手腕偏移、指节半径、时间、动作阶段及数据出处。骨架和距离单位均为毫米。摄像机、手臂、握持后的整体运动由使用方控制。

```bash
python -m pip install numpy
python -m lib.hand_motion
python -m lib.hand_motion HM-008 --contact --side right --fps 24 --seconds 4 --out slice.json
python -m lib.hand_motion HM-006 --variant p2 --side left --out glass.json
```

|调用编号|动作|真人样本数|已校准道具（默认记录，比例 1）|
|---|---|---:|---|
|HM-001|握杆|66|待校准|
|HM-002|抓球|74|直径 64 mm|
|HM-003|捏螺丝|76|待校准，未含拧转|
|HM-004|抓盒|359|待校准，含固定盒练习组|
|HM-005|握刀柄|67|待校准，未含切割|
|HM-006|握杯|74|直径 76 mm，高 112 mm 的圆柱|
|HM-007|拿组合件|71|待校准，标签依作者字段表 assembly|
|HM-008|捏圆片|72|直径 70 mm，厚 7 mm|

每个编号有 p1 至 p5 各一条代表记录，默认选最接近跨人中位形状的一条。目录中的“样本数”指通过筛选的次数，随包分发 40 条。每个道具额外提供一套手工设计的接近路线和约束求解后的定姿，只有对应默认记录能使用。动作跨地区可用，厨房道具造型需按故事场地另配。别把手套信号当作手指表面或承重测量。

```python
from lib.hand_motion import sample
pose = sample("HM-008", .5, contact=True, side="right")
# 把道具中心放在世界原点，手腕在接触前后分别靠近和退回。
wrist = pose["wrist"] - pose["prop"]["center"]
points = pose["joints"] + wrist
# 将 joints 的本地坐标变到已有右手坐标系，单位米，食、中、无名、小、拇。
local_rbf = pose["joints"][[1,2,3,4,0]] * [-.001,-.001,.001]
```

- `sample(id, fraction)` 的 fraction 为 0 至 1 的时间比例。默认按三阶段的实际时长取样。缩放用 scale，手和校准道具等比改变。自定义 bones 为五行三列指节长度，只适用于无道具版本。左手已镜像，绑定时避免再翻一次。
- 数组次序为拇、食、中、无名、小，每指四点按记录的 1 至 4 通道排列。拇指根的命名沿用采集设备，角色骨骼需重新对应。右手正 X 指向小指，正 Y 指向掌心，正 Z 指向中指伸直方向。腕心由基准点偏移估算。取 `prop["attached"]` 为真的区间移动物件和手，`closed` 表示已经合拢。其余时间让物体留在支撑面。具体示例见仓库 lab/hand-motion/shoot.py。
- 支持 JSON 末帧在时间终点，4 秒 24 fps 导出 97 个样本，渲染半开区间取前 96 个。界面关节连线仅辅助观察。道具校准只覆盖上述几何形状，未覆盖全身、皮肤、袖口和所有环境碰撞，也没有记录左手、儿童或双手配合。

## 复现实验

```bash
python -m pip install numpy scipy pandas
python -m unittest lib.hand_motion.test_hand
python lib/hand_motion/research/download.py /tmp/hand-source
python lib/hand_motion/research/extract.py /tmp/hand-source
OPENBLAS_NUM_THREADS=1 python -m lib.hand_motion.research.fit
```

下载步骤需要约 1 GB。提取和拟合会重写衍生数据，建议在独立工作副本运行。使用前请阅读 [署名与改编说明](CREDITS.md) 和 [研究记录](research/NOTES.md)。数据遵循 CC BY 4.0，保留作者、链接、许可和改动说明，公开发布再复核项目其他资产的权限。
