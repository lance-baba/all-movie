# 《失重一刻》环境实验

[修订版 29 秒](https://lance-baba.github.io/all-movie/weightless/soar/) · [中段 15 秒动态对照](https://lance-baba.github.io/all-movie/weightless/soar/compare.html) · [复拍说明](#动态复拍)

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

### 动态复拍

本段只记录《失重一刻》的环境修订。以制作库 cinematic-v10-rc1 a736c64 为基础，原片 a75cc00，三景静帧 5acd98c。收到整批静帧[认可](../../../lab/wildflight/review/approval.json)后，用同环境的原版校准输出再执行 `python lib/v10/movie.py check lib/v10/trial.json preview --out "$work/base/preview"`，54 帧 RGB 摘要与[首次实拍校准](../calibration.json)一致。没有把校准影片接入本片。

**如何观看**　[新版全片](https://lance-baba.github.io/all-movie/weightless/soar/)含原声。第 6、11、16 秒分别切入雪山、沙海、群岛。点章节可跳转。[同步对照](https://lance-baba.github.io/all-movie/weightless/soar/compare.html)截取中段并给声音加首尾淡化，默认左旧右新，播放和暂停时都能左右拖动。另有[低流量备用](https://lance-baba.github.io/all-movie/weightless/soar/frames.html)。对照和备用画幅分别为 324×576、270×480，观察细节请用全片 540×960 或[静帧](https://lance-baba.github.io/all-movie/weightless/landscapes/)。

**哪些条件相同**　原片与本批共用 12 fps 曝光中心时钟、人物、运动轨迹、横滚、构图、剪点和完整 AAC 音轨。保留原来森林和云顶共 168 帧的原始图像，重拍中段 180 帧。整片重新编码，压缩后切点周围像素可能略有变化。原版每像素 4 次主采样，新版同时改变布景和采样，不能单凭两版之差估算其中一项的收益。

**怎样保住静帧**　动态构建经 studio.plan 核对签核和缓存。树冠在不同编译单元有微小坐标差异，先验材质与距离，再恢复本批认可网格的坐标。开拍前逐项比对导出网格。海面用单独的解析平面，细波在空间中移动，模拟折射时保留海床坐标。山地与沙丘沿用原有的排水或风积建模和光照预计算。场景静态部分每镜仅构建一次，逐帧更新身体和摄影机。

**怎样选档**　每镜有一秒单采样试验和六种控制图。另在原轨迹指定风险时刻的连续三帧用 448×224 片门，同一时刻计算各档和 49 次参考。对原片的四次起点逐档检查，按全图与局部最差项选档，保留静帧档位作为下限。群岛额外验证依视角分配采样，俯角大且远离强反光方向的区域取 16，其余保持 49。取景方向不是物体分类。每景再在试拍片门 1088×544 独立渲染三帧 49 次参考，复核后才合成。仅抽检九帧，局部框固定，无法证明每个运动像素都已达标，也无法推断全分辨率的最低档。

| 镜头 · 全片时间 | 静帧测试档 | 本次动态使用 | 448 片门上一次未过的位置 |
|---|---:|---:|---|
| S03 雪山 · 6–11 秒 | 9 | 36 | 25 次时人物框的帧间误差变化 2.3042 |
| S04 沙海 · 11–16 秒 | 4 | 9 | 4 次时人物框的亮度误差第 99 百分位 16.8816 |
| S05 群岛 · 16–21 秒 | 49 | 16 或 49 | 全图统一 36 次时树冠框平均误差 4.0254 |

[试拍数据和文件摘要](motion-report.json) · [手机布局播放记录](motion-playback.json)。阈值沿用静帧实验，第三项在运动时生效。采样检查衡量与参考渲染的偏差，无法证明环境的真实感。V10 RC1 标准机位之外的扩展，使用专用运动入口。未执行正式版 studio.pilot、batch、动作归档或发布母版，用户尚未签核本批动态效果。

#### 同环境重新试拍

先按[原片说明](../README.md)重建首版含声音的试拍，保存原始 `trial0` 至 `trial6` 在 `$work/motion`。再按上方静帧说明重建三景，将 D 指向新版缓存。使用同一软件、编译参数与硬件，以下命令分段执行，保留独立目录。首版原始图像或声音摘要不匹配时停止合成，另开实验记录差异。脚本不会替代人工审片。

```bash
F=films/weightless/environment
M=$(mktemp -d)
python "$F/motion_build.py" "$M/build"
python "$F/probe.py" "$M/build" "$M/probes"
python "$F/roll.py" "$M/build" "$M/probes" "$M/takes" controls 2 3 4
python "$F/roll.py" "$M/build" "$M/probes" "$M/takes" adaptive 4
# 逐镜看单采样试拍、同机位控制图和分区差值
python "$F/roll.py" "$M/build" "$M/probes" "$M/takes" trial 3 2 4
python "$F/spot.py" "$M/build" "$M/probes" "$M/takes" "$M/reference"
python "$F/deliver.py" "$M/build" "$M/probes" "$M/takes" "$M/reference" "$work/motion" "$work/music.m4a" "$M/site"
python "$F/review_player.py" "$M/site"
# 仅在复核本次发布的同一批文件时执行，末尾参数是原版视频
python "$F/audit_motion.py" "$M/site" "$work/fly/flight.mp4"
```

#### 本机实测与审片意见

四线程，雪山 193.226 秒、沙海 83.393 秒、群岛 401.080 秒。三镜主渲染合计约 11 分 18 秒，包含装载、预计算和与抽检任务共用处理器的时间。前期建景、试验、合成、网页和上线另计。原片其余四镜没有重拍，不据此估算整部正式版的工时。

- S03 第 6 至 11 秒，右上雪峰层次与下方背光山谷可以分开辨认。暗部仍有规律相近的岩层。人物远离摄影机后，衣带有些细节在小屏不易读。
- S04 第 11 至 16 秒，近坡和远脊移动速度有明显区别。转弯时躯干先转，双腿角度变化太小。为保持机位和姿态可比，本轮没有重做表演。
- S05 第 16 至 21 秒，浅滩颜色跟随海床，细波有独立运动。最后一秒抬起机位，远处岛峰轮廓仍显重复。视角适合高空远景，近岸浪花和俯冲贴地都没有验证。海岛关闭间接光的平均通道变化仅 0.032625，仍不能以此证明反弹光充足。
- S04 转 S05 第 16 秒，风声连贯。红衣从中间偏右切到左侧，刚好掠过深绿岛岸。需要重新定位人物。下一步优先调整切点前后的人物位置，维持入镜方向，再处理腿部随动。不要靠全片增加采样解决剪辑问题。
- 解码复核覆盖全部 348 帧，未检测到重复缩略亮度图或整秒静音。两个版本各 180 个对照页面图块分别与两部 MP4 对应时间的缩略亮度检查，最差单帧平均绝对偏差为原版 1.161、新版 1.128，备用全片为 1.420。AAC 有效载荷与原版一致。Chromium 390×844 手机视口有声、静音均以原速到达结尾，主播放器报告 348 帧、掉帧 0。检查了暂停、拖动分界、切换版本、分章跳转和备用重播。没有在实体 iPhone 上验证。
