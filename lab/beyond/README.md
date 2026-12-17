# 一剑凌霄Ⅱ · 天外有天

[四幅关键静帧](https://lance-baba.github.io/all-movie/sky-beyond/) · [第一部基准](../ascentfilm/)

同一片山河，同一条摄影轨迹。沿着剑光穿过天门，越过正立与倒悬的殿宇，再沿云鲲的额头向眼侧转弯。金色环纹在眼底重现。末段拉开，观众才看清天门、林带和城池的位置。主角始终是随摄影运动放置的三维角色。镜头与人物的相对距离随时间变化。

## 仅静帧

- world.in 定义空间、曲线、御剑少年、鹤群、悬山、剑阵和云鲲。局部修改在临时目录编译，未改第一部资产。
- skin.in 在光线击中三维表面后计算皮肤斑纹、沟褶、角膜反光、瞳孔收缩和水丝。build.py 在体积网格里加入水雾与金辉。水流的高度相位和雾密度随时间变化，没有解算流体。
- 以 24 Hz 从零积分衣料，按 1600×900 每像素 9 采样输出正片视图。889 个轨迹点覆盖 0 至 37 秒，检查镜头与人物原点周围 1.6 米内的静态遮挡。这个检测不覆盖袖摆、羽翼、动态剑阵或水花。
- 对比正片、灰模、偏移灰模、侧视、去雾与小屏视图。检查帧包含备选构图，只有选中且写过逐项内审的画面可导出。没有授权批量渲染或发行。
- 动态前需补验尾鳍与背部呼吸、瀑布逆行方向、人物转身与航向、鹤群和剑阵净距，检查逆光高频细线闪烁和侧绕速度。当前躯体为固定姿态。末段的返回环是门阵的侧向呼应，避免从侧面把原环看成直线。

## 复拍

完整检出本项目，工具与第一部相同。在仓库根目录用 Bash 执行。

```bash
set -eu
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=$(mktemp -d)
bash lib/v10rc/start "$d/base"
python -B lib/v10kit/verify.py --render
python -B lab/ascentfilm/verify_final.py --render
python -B lab/beyond/capture.py "$d/ref"
mkdir "$d/clean"
git archive HEAD lab/beyond lab/daylight lab/heaven lab/sky-gate films/skyroad lib/v10/vendor | tar -xf - -C "$d/clean"
(cd "$d/clean" && python -B lab/beyond/capture.py "$d/replay")
python -B lib/v10rc/studio.py screen lab/beyond --cache "$d"
python -B lib/v10rc/studio.py submit lab/beyond --cache "$d" --output "$d/stills"
```

静帧技术摘要与内审绑定于当前帧和工具链。变更布景或模型后应重新审核，不能继承本片的通过记录。
