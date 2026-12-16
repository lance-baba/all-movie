# 天阙 · 云桥掠龙

原镜头第 7.21 至 12.58 秒，按时间抽取 10 张原图。只评中远景，等用户确认构图后再试拍。

### 7.21 秒 · 檐下初见

![檐下初见](stills/173-hero.png)

### 7.92 秒 · 穿过塔前

![穿过塔前](stills/190-hero.png)

### 8.92 秒 · 横过楼阁

![横过楼阁](stills/214-hero.png)

### 9.38 秒 · 俯冲

![俯冲](stills/225-hero.png)

### 9.79 秒 · 低掠桥面

![低掠桥面](stills/235-hero.png)

### 10.17 秒 · 转向

![转向](stills/244-hero.png)

### 10.58 秒 · 抬头

![抬头](stills/254-hero.png)

### 11.13 秒 · 从左上方掠过

![从左上方掠过](stills/267-hero.png)

### 11.79 秒 · 下颌仍在上沿，需原速检查

![下颌仍在上沿，需原速检查](stills/283-hero.png)

### 12.58 秒 · 视线回到峡谷

![视线回到峡谷](stills/302-hero.png)

## 复用记录

保留相机、环境光和龙的材质，改变龙的飞行位置。用屋檐遮住首次入画的部分龙身，以塔、桥和飞鸟交代比例。不要把此结果外推至鳞片和鬃毛特写。

原路径日志中的 24.82 米是旧龙脊线与镜头最近距离。新路径在第 165–325 帧测得最近约 67.59 米。初版桥面余量不足，抬高后沿脊线每隔 2 米向 14 个方向探测，最小读数约 18.07 米。抽样不能排除须、爪穿插。原速需看第 267–283 帧离场是否拖沓、毛发闪烁和前爪运动。

[技术记录](evidence.json) · [逐帧内审](internal.json) · [飞行路径](route.cpp.in)

两次独立编译各出 10 组、每组 8 张，逐像素吻合。这里仅发布主机位。当前入口仅接受静帧，未签发动态或入库许可。

### 同环境复核

从仓库根目录运行，先检查无光造型，再继续拍摄。更换源码、工具链或画面导致记录不同，需重新审查。

```bash
work=$(mktemp -d)
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
bash lib/v10rc/start "$work/cal"
python -B lab/heaven/forms.py "$work/forms"
# 检查造型后继续
cp -r "$work/cal/base/preview" "$work/preview"
python -B lab/heaven/flight/capture.py "$work/ref" reference
mkdir "$work/clean"
git archive HEAD lab/heaven lab/sky-gate lab/daylight films/skyroad lib/v10/vendor | tar -xf - -C "$work/clean"
(cd "$work/clean" && python -B lab/heaven/flight/capture.py "$work/replay" replay)
python -B lib/v10rc/studio.py screen lab/heaven/flight --cache "$work"
python -B lib/v10rc/studio.py submit lab/heaven/flight --cache "$work" --output "$work/out"
```
