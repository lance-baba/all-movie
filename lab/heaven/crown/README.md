# 天阙 · 长阶金阙

30 秒连续机位设计，24 fps 时间轴。以下为 12 张静帧。[观看 30 秒无声动态试拍](https://lance-baba.github.io/all-movie/crown-flight/)

### 1.00 秒 · 入峡

![入峡](stills/024-hero.png)

### 3.67 秒 · 听瀑

![听瀑](stills/088-hero.png)

### 5.50 秒 · 过日门

![过日门](stills/132-hero.png)

### 8.92 秒 · 青龙侧掠

![青龙侧掠](stills/214-hero.png)

### 9.79 秒 · 低过桥面

![低过桥面](stills/235-hero.png)

### 13.33 秒 · 绕亭

![绕亭](stills/320-hero.png)

### 17.88 秒 · 望见浑仪

![望见浑仪](stills/429-hero.png)

### 19.12 秒 · 破雾

![破雾](stills/459-hero.png)

### 21.71 秒 · 鹤过天阶

![鹤过天阶](stills/521-hero.png)

### 24.58 秒 · 上院长阶

![上院长阶](stills/590-hero.png)

### 27.04 秒 · 显露群殿

![显露群殿](stills/649-hero.png)

### 29.96 秒 · 金树照山

![金树照山](stills/719-hero.png)

## 可复用资产和经验

- [布景](world.in)复用原桥、廊、宫、庭院、树和飞瀑生成器。河面延伸到远桥之后，避免在雾里出现截断线。月门石台外补岩壳、松林和垂藤，动态时重点检查第 399 帧附近底座是否还会外露。两翼山脊交错排布，主殿中轴留空。远景屋顶仍有重复，古树枝杈偏规则。
- [飞行路径](camera.in)起段压低视线看反射，中段沿用[上一版](../flight/)的侧掠青龙与材质。结尾从直冲屋檐改为横向偏移 184 米并抬升取景，给山峰、古树和殿群留空间。全程路径约 1020 米，净爬升约 490 米。第 165–325 帧的变换后龙脊最近约 67.59 米。全程旧诊断中的 24.82 米是变换前的参考值。
- [生物](life.in)在原鹤群外增加三组各 17 只，以近翼和远处小点衬托天阶。没有新增人形御剑修士。721 个路径点仅检查相机和原有探针，新增鹤群还需动态检查与镜头间距。未验证连续播放、闪烁和穿插。
- [验证数据](evidence.json)和[逐帧内审](internal.json)仅适用本次静帧。20 组无光造型，双编译各 12×8 张。本批已确认进入单镜头试拍，未开放批量或正式入库。

## 复拍

```bash
set -e
work=$(mktemp -d)
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4
a=lab/heaven/crown
bash lib/v10rc/start "$work/base"
cp -r "$work/base/base/preview" "$work/preview"
python -B "$a/shape.py" "$work/forms"
# 先核对三视图再继续
python -B "$a/capture.py" "$work/ref" reference
mkdir "$work/clean"
git archive HEAD lab/heaven lab/sky-gate lab/daylight films/skyroad lib/v10/vendor | tar -xf - -C "$work/clean"
(cd "$work/clean" && python -B "$a/capture.py" "$work/replay" replay)
python -B lib/v10rc/studio.py screen "$a" --cache "$work"
python -B lib/v10rc/studio.py submit "$a" --cache "$work" --output "$work/out"
```

## 30 秒动态试拍

用户确认静帧后连续渲染 0–719 帧。1600×900，24 fps，9 次主采样，无补帧、无剪切、无声。编译渲染及编码合计 2933 秒。核对[渲染摘要](trial.json)及[逐帧解码记录](metrics.json)，12 张主图的源像素一致，编码后对照帧的平均绝对误差均小于 2.62 / 255。新增鹤群中心距相机最小约 126 米，仅检查镜头间距。

内审通过用于观看试拍。上沿龙颌停留偏久，约 16.6 秒左侧石台仍有一段直边，结尾树冠分枝偏规则。全片解码、按秒抽帧和局部放大不能排除细微闪烁。正式收片未通过，等待动态审片。沿用前述工作目录执行以下命令。

```bash
python -B lib/v10rc/studio.py pilot "$a" --cache "$work" --trials "$work/run" --shot 0
python -B "$a/flock_check.py" "$work/run/track.csv"
python -B lib/v10rc/studio.py check "$a" --cache "$work" --trials "$work/run" --shot 0
```

## [《问天》配乐试拍](https://lance-baba.github.io/all-movie/crown-score/)

保留已选 720 帧 H.264 码流，另存有声版。前段沿用《问天》24 秒版的峡谷主题、山门打击乐和右向左移动的龙吟。16.2 秒新增 5.4 秒上行过渡，21.6 秒起铜管与弦乐再现，27 秒落钟，筝音收尾。增写鹤翼与高空风声。48 kHz AAC 双声道。乐器来自 [VSCO 2 CE 单音与程序合成](../score/README.md)，无现场乐团录音。独听分轨分别调过响度，直接叠加不能还原总混。

[声音检查](sound-review.json) · [音符与采样记录](notes.json) · [无声版](https://lance-baba.github.io/all-movie/crown-flight/)

在前述试拍工作目录中重建。另需 SciPy。旧配乐入口默认仍导出八组分轨。

```bash
python -B lab/heaven/score/fetch.py "$work/bank"
python -B "$a/score.py" "$work/bank" "$work/mix"
python -B "$a/mix.py" "$work/run/crown.mp4" "$work/mix" "$work/scored"
```
