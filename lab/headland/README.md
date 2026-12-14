# 七号灯塔 · 海岬天气复审

[同机位对看原版与新版](https://lance-baba.github.io/all-movie/fogbell/weather/) · [原版静帧](https://lance-baba.github.io/all-movie/fogbell/stills/) · [五项自审](REVIEW.md) · [时间取样](review/sun.json) · [布景及分镜](WORKSHEET.md)

这是青岭站之后的独立海岬布景。首版在[这个提交](https://github.com/lance-baba/all-movie/tree/589f3c5/lab/headland)。复审固定布景源码、取景、曝光、阳光方向、灯与波浪的时钟。两次编译的网格与间接光探针有微小偏差，见[重算记录](review/rebake.json)。五张对照均为同秒数、同行进位置、同采样量。另拍 4.55 秒的闪电和 21.45 秒的破云过程。固定机位用于观察天气，实际运镜另行审查。

## 改动

- 沿用 V09 的网格、Embree 求交和成像曲线，V08 光照体、北廊六向探针和线性光扩散，青岭站 Dolly 机位。塔、值班室和海岸保持原有 2,342,173 个基础三角形与 134 个透光面。系统字体 DejaVu Sans Bold 仅用于塔号，全程无外部图片、模型、实拍或生成底图。
- [云与空气](front.h)用三维密度与侵蚀噪声构造高低云。向天空沿视线累积吸收与散射，向太阳方向另采样云的自遮蔽。沿主光投影到 309 × 309 的透光率网格，网格间距 4.8 米。海面、塔身、日轮、湿地、空气都查询这片云。主视区每条天光射线最多 220 步，取景外反射用 23 步。主机位每次曝光重新计算，不沿用上一张底图。
- [斜雨](shutter.h)按落点的相机深度截断。[风浪和闪电](squall.h)按空间位置投影，叠加到线性光再做扩散。随浪相生成雾沫，堤面浅水另加[雨滴冲击的径向法线](marine.h)。雷光的亮度与分叉放电分开。远雨帘使用视线方向和时间的近似，海雾近处按距离消光。
- 仅检验这个布景。云影由实时取样得到，间接光仍在已有阴天和晴天探针之间插值，未逐时重烘。未做完整的大气多次散射或流体模拟。天气在 30 秒内压缩，所有图是试拍静帧。正式基线仍为 V09。

## 复现

从仓库根目录进入干净副本。需要 Linux、GCC 14、OpenMP、Embree 4.3.3、Node 24、Python 3.12、Pillow、NumPy 和系统 DejaVu 字体。复拍对照需要本地保留首版提交。工具链和处理器变化可能影响字节。原始证据保留在版本库，重打包请在独立副本中执行。

```bash
set -eu
python lib/v09/verify.py
python lib/cinema/verify.py
export D="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
cd lab/headland
python shoot.py stills
python review/suncheck.py
OPENBLAS_NUM_THREADS=1 python review/rebake.py
python review/pack.py
python review/compare.py
python ../../skills/cinematic/gate.py . stills
(cd "$D/weather" && sha256sum -c "$OLDPWD/SHA256SUMS")
```

仅核对库内证据可直接运行 stills 检查。仅重建几何与光照缓存用 `python shoot.py bake`。网页放在 fogbell/weather/，原图直接引用同一站点原有的 fogbell/stills/ 目录。两批文件分别有 [新版](SHA256SUMS)和[首版](review/first.sha256)摘要。

[拍摄表](review/jobs.txt)每行依次为宽度、每轴分层数、机位、轨迹进度、全片秒数、禁用位与文件名。每个控制组都取九个主样本。控制项选择写在 [profile.json](profile.json)。[时间检查](review/suncheck.py)只计算四处的直射透光率，复用同一份密度函数和投影计算，限制网格遍历范围以节约时间。它不会产生或签核动态画面。
