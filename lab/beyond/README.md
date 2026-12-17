# 一剑凌霄Ⅱ · 天外有天

[剑羽与山城 · 三组同机位对比](https://lance-baba.github.io/all-movie/sky-phoenix/) · [首轮四幅静帧](https://lance-baba.github.io/all-movie/sky-beyond/) · [第一部基准](../ascentfilm/)

原摄影轨迹保持不变。少年从殿檐下御剑而来，万剑聚成朱凤，越过悬桥、逆流与灯阵，转过云鲲的额头。最后拉远，观众才看清自己出发的城池坐落在哪里。静帧对比选择第 87、194、888 帧。第一轮的巨眼近景沿用原设计，本轮未重验该帧。

## 本轮可复用的做法

- 用体积和轮廓解释法术。spell 用三次贝塞尔曲线生成剑羽中线，沿切线法向铺开两片不同颜色的羽面。三层飞羽错开纵深，翼尖跟随时间摆动。金色集中在羽轴，朱红留给羽面，火星和飞剑分布在世界空间里。小屏上若头颈融进逆光，先压发光量和调整背景，再考虑增加粒子。
- 用同一目标串联空间。天门到倒悬天河共用同一只朱凤。天河两边由有垂度的悬桥连接，桥边的灯与人物提供尺度。远景在云层和山体之间增加鹤群。新增山城按方位分布，留出尾鳍与主角的轮廓。
- 试拍淘汰过整片高亮的羽色和与尾部重叠的两根浮峰。比较版本时保持相机、时间、画幅、采样及曝光一致。页面按键只切换两份原图。原版见提交 a3eb8f7。
- 朱凤由剑羽与光带构形，散剑目前各有轨迹。尚未逐剑绑定到羽轴。动态试拍重点看合形、穿门净距、水雾遮挡、火星闪烁与引导视线的效果。

## 仅静帧

- world.in 定义空间、曲线、御剑少年、鹤群、悬山、剑阵和云鲲。局部修改在临时目录编译，未改第一部资产。
- skin.in 在光线击中三维表面后计算皮肤斑纹、沟褶、角膜反光、瞳孔收缩和水丝。build.py 在体积网格里加入水雾与金辉。水流的高度相位和雾密度随时间变化，没有解算流体。
- 以 24 Hz 从零积分衣料，按 1600×900 每像素 9 采样输出正片视图。889 个轨迹点覆盖 0 至 37 秒，检查镜头与人物原点周围 1.6 米内的静态遮挡。这个检测不覆盖袖摆、羽翼、动态剑阵或水花。
- 对比正片、灰模、偏移灰模、侧视、去雾与小屏视图。只有选中且写过逐项内审的画面可导出。没有授权批量渲染或发行。
- 动态前需补验尾鳍与背部呼吸、瀑布逆行方向、人物转身与航向、鹤群和剑阵净距，检查逆光高频细线闪烁和侧绕速度。当前躯体为固定姿态。本轮已撤掉门环及尾段光环。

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
