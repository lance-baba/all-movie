# 《失重一刻》环境实验

[手机拖动前后对照](https://lance-baba.github.io/all-movie/weightless/landscapes/) · [三景研究工程](../../../lab/wildflight/) · [首次试拍](../)

### 本轮结论

从 a75cc00 的《失重一刻》继续。V10 RC1 校准、渲染和送审沿用完整制作库。在同一环境复核此前由 `lib/v10/movie.py demo` 实际构建的三景，运行 doctor、check 和 verify。54 帧 RGB 摘要与 calibration 一致，开头为 526fddf61484。新布景是 cinema-08-09 上的候选扩展，未修改锁定核心。没有把这三个新环境写成 V10 已认证场景。

原版与新版都用同一份 main.cpp、walker.h、1600×800 片门、7×7 主采样、同一灯位和曝光。两批均来自 studio.submit。页面只转正为 800×1600，逐像素验证转正后的 WebP，网页居中展示 9:16，点全图可看完整片门。两版相同的 33,258 面人物在最终单独编译时，有 343、202、210 个坐标分量的浮点尾数不同，各景最大值 1.1920929e-7 米。重新核验三轴外形与剪影相同。原角色只适合这个远景，未重新设计动作。新地形不借用旧影片的艺术签核。

- 山地与海岛使用同一套八邻域排水和河槽下切。积雪跟随坡向、高度和汇水。地层仍用程序近似，远景更可信，阴影区层纹有些整齐。
- 沙丘的主脊、次脊、坡尖圆化和局部平滑在建模时完成。低太阳下逐交点检查半影。未模拟逐粒吹沙，背光面稍干净。
- 群岛沿地形生成 27,067 棵带根部坐标和枝冠的树，冠层允许光线穿过空隙。水下射线由空气到水的折射率折转，按海底距离和三个通道的衰减计算浅滩颜色。水面仍以平面和变化法线近似，白沫随水深变化，没有做流体动力学。海岛的间接光关闭测试只影响小面积，不能宣称全岛达到室内多次反弹的精度。
- 雪山与沙漠共用体积云采样、透射和云影。海岛主图朝下，主要看反射和浅海。树冠和海水仍只在群岛一处验证，不够入库。
- [路线复查](preflight.txt)在三段原轨迹各测 121 个位置，增加了相机横滚。全部顶点检查构图，每 13 个面抽一点测视线和连续位移。不能凭它判定动作自然或不闪。

### 在同一台机器复核

从仓库根开始。使用同版 Debian 环境、Embree 4、GCC、Node、Pillow、NumPy、FFmpeg，命令和原版的校准说明见 [V10](../../../lib/v10/)。缓存需要约 1 GiB，使用独立目录。所有指令都不触发对外发布。

```bash
set -eu
export CPLUS_INCLUDE_PATH="$PWD/lib/v10/vendor" OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
L=lab/wildflight
F=films/weightless/environment
T=$(mktemp -d)
export D="$T/cache"
python lib/cinema/verify.py
python lib/v10rc/regression.py
python "$F/check.py"
python "$L/shoot.py" prep
python "$L/shoot.py" mesh
python lib/v10rc/quality/form.py "$L"
python "$F/path_check.py" > "$T/path"
cmp "$T/path" "$F/preflight.txt"
python lib/v10rc/studio.py screen "$L"
python lib/v10rc/studio.py submit "$L" --output "$T/new"
python lib/v10rc/studio.py submit lab/weightless --output "$T/old"
python "$F/gallery.py" "$T/old" "$T/new" "$T/gallery"
python "$F/mobile.py" "$T/gallery"
python "$F/meter.py" --cache "$D" --out "$T/samples"
cmp "$F/static-report.json" "$T/samples/static-report.json"
```

重做布景时，另起研究目录，只复制源文件、工作表和评审模板，重建缓存，执行 shoot.py cfg、lock、quality/form.py --mesh-cache。人工重新验形后执行 shoot.py capture、quality/replay.py --study 和 studio.py screen，逐张复审后再提交。不得沿用本批主体、静帧或动作反馈。海岸、超大地形要在新布景中重新设定三角面范围和物理尺度。请勿在旧目录重写锁版文件。

### 采样检查的用途

[本批分区实测](static-report.json)比较同一时刻和机位下的有符号亮度差，按全图与局部最差表现逐级选档。每个数组记录平均绝对误差、绝对误差第 99 百分位、相邻帧误差变化的平均绝对值。静帧第三项固定为零。本次试用 8 位亮度的 1.55、11、2.0 作为上限，仅用于发现差异，不代表人眼真实度。

|场景|本机位最低保留档|限制区域|
|---|---:|---|
|雪山|9|4 次时受光岩壁均差 1.881，超过上限|
|沙丘|4|近沙、山脊、人物和天空都在限值内|
|群岛|49|25 次树冠已在限值内，36 次时反光区均差仍为 3.3121|

49 档取同一张母样，误差为零是保守回退，不能证明 49 次才有写实感。未将静帧档位直接用作影片生产档。固定框只适用这几个机位，移动镜头需额外跟随主体和反光区域，遇到新风险回原档人工复核。

[时序检测实验](temporal.json)用旧试拍的三个镜头单独重算 29、30、31 三帧，片门 448×224。对每帧参考的副本交替加减 1.3 级亮度，单帧均差与第 99 百分位仍低于限值，帧间残差变成 2.6，三景均应升档。此故障注入只验证检测器。使用旧片已绑定的构建目录与旧版三维缓存，可用 `D=旧缓存 python films/weightless/environment/temporal_test.py 旧试拍构建目录 新输出目录` 复核。不得把旧片实测当作新场景动态通过。新布景需先取得本批认可，重新做运动适配与连续帧试拍，复查海面闪点、沙丘半影和雪线，再评估技术入库。
