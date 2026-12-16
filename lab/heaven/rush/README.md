# 天阙 · 迎龙

**未获用户认可，仅作研发存档。** 正面近距离龙头失真，停止本版动态试拍。后续使用[《云桥掠龙》](../flight/)。下方技术复核记录仅用于复现实验。

本轮是第一人称静帧审片，按原时间轴 24 fps 取样。重点看桥作为尺度参照时，迎面逼近与向右下方避让能否读懂。[上一版横穿云桥](../flight/)

### 7.88 秒 · 桥上现身

![桥上现身](stills/189-hero.png)

### 9.25 秒 · 群鹤散开

![群鹤散开](stills/222-hero.png)

### 10.00 秒 · 迎面张口

![迎面张口](stills/240-hero.png)

### 10.29 秒 · 压近镜头

![压近镜头](stills/247-hero.png)

### 10.54 秒 · 右倾下潜

![右倾下潜](stills/253-hero.png)

### 10.75 秒 · 从须下穿过

![从须下穿过](stills/258-hero.png)

### 11.00 秒 · 仰见腹鳞

![仰见腹鳞](stills/264-hero.png)

### 11.46 秒 · 尾随身过

![尾随身过](stills/275-hero.png)

### 12.71 秒 · 视线回正

![视线回正](stills/305-hero.png)

### 13.50 秒 · 桥后还有桥

![桥后还有桥](stills/324-hero.png)

## 拍摄记录

- 原镜头最近龙脊线约 67.59 米。本镜头局部坐标放大至 1.68 倍并重新弯曲脊线，最近约 30.41 米。龙首根部在镜头前方的纵深从第 222 帧约 99 米到第 247 帧约 40 米。镜头向右最多偏移 12 米、向下最多偏移 13 米，侧倾后回正。使用原焦距和材质。
- 保留原桥及钟楼。增加两条高低错开的拱桥、两段廊道、近桥两座门楼和四处不同尺度的殿阁。正中留出航道。低雾按龙首到达各截面的时间向两侧推移，17 只近处的鹤分批散开。这是程序化近似，没有计算真实气流和羽毛受力。
- 第一个布局的后躯会穿山。修正后将远段脊线向上弯曲。第 165 至 325 帧沿脊线每隔两模型单位、14 个方向抽测，最低障碍读数 22.75 米。只覆盖该段，不保证须、尾、鹤群逐三角形无穿插。
- 第 247、253 帧拟作快速越过的瞬间。吻部细纹偏少、鬃毛仍有束感，不宜作定格特写。未验证整段动态、眩晕感及真实观看速度。未授权试拍、批量或正式收片。

## 复核

从仓库根目录执行。复拍用独立目录和新编译。如环境或源码变化，需重新验收。修改本研究不会覆盖旧镜头。

```bash
set -e
work=$(mktemp -d)
a=lab/heaven/rush
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4
bash lib/v10rc/start "$work/base"
cp -r "$work/base/base/preview" "$work/preview"
python -B "$a/shape.py" "$work/forms"
# 审核无光三视图后继续
python -B "$a/capture.py" "$work/ref" reference
mkdir "$work/clean"
git archive HEAD lab/heaven lab/sky-gate lab/daylight films/skyroad lib/v10/vendor | tar -xf - -C "$work/clean"
(cd "$work/clean" && python -B "$a/capture.py" "$work/replay" replay)
python -B lib/v10rc/studio.py screen "$a" --cache "$work"
python -B lib/v10rc/studio.py submit "$a" --cache "$work" --output "$work/out"
```

[技术记录](evidence.json) · [逐帧观察](internal.json)
