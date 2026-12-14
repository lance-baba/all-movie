# 七号灯塔 · 海岬天气试拍

[手机看同机位天气和分镜](https://lance-baba.github.io/all-movie/fogbell/stills/) · [分镜与机位](WORKSHEET.md) · [静帧审查](REVIEW.md) · [技术证据](review/metrics.json)

这是青岭站之后的新布景。检验那套摄影机、光照和成像方法在海上逆光、快速天气变化时是否还管用。网页上的曝光与机位固定，取 4.16、16.20、19.90、22.14 和 28.15 秒。灯、云、海面和雨都按时间取样。单项归因看无损对照，五张叙事图有多个变量。

- 渲染沿用 V09 的网格、Embree 求交和成像曲线，V08 光照体、北廊六向探针和线性光扩散，青岭站 Dolly 机位。海面的求交、含水材质、信号灯和大气由本场代码处理。锁定引擎不代表整条着色路径沿用旧代码。
- 2,342,173 个基础三角形，另有 134 个透光面所在组。逐段构造岩堤、灯室、同编号塔身与海岸。海面另算。无外部图像、模型、实拍、生成底图、Blender 或后期替天。系统 DejaVu Sans Bold 只生成塔号。
- 这是单一场地的研发试验。需单独记录本批静帧意见才能整片拍摄。天气变化没有通过两地动态验证。正式基线仍为 V09。

## 复现

从仓库根目录进入干净的副本。Linux、GCC 14、OpenMP、Embree 4.3.3、Python 3.12、Pillow、NumPy、Node 24。工具链、字体与处理器差异可能影响摘要。保留审核证据，重打包应在副本中进行。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
export D="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
cd lab/headland
python shoot.py stills
python review/pack.py
python ../../skills/cinematic/gate.py . stills
(cd "$D/stills" && sha256sum -c "$OLDPWD/SHA256SUMS")
```

[拍摄表](review/jobs.txt)每行依次为宽度、每轴分层数、机位、轨迹进度、全片秒数、禁用项位掩码和文件名。对照组每像素九个主样本。仅重建光照体可用 `python shoot.py bake`。只复核库内证据可直接运行上述 stills 检查。
