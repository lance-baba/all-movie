# 不许松手

[播放 27 秒试拍](https://lance-baba.github.io/all-movie/weightless/catch/) · [省流版](https://lance-baba.github.io/all-movie/weightless/catch/frames.html) · [对照旧版](https://lance-baba.github.io/all-movie/weightless/soar/) · [分镜意图](plan.md)

《失重一刻》的独立叙事试拍。第一次飞行的女儿让爸爸答应别松手。雷暴里爸爸先掉了下去。开头、扑空和抓住用相似的手套特写，让观众自己判断距离。女儿俯冲进云，穿出云底后海面逐渐逼近，给追赶加上时限。最后两镜交换领飞位置，回应开头的承诺。

## 这次实际做了什么

- 13 镜，540×960，24 fps。人物每帧重新建姿并追踪光线，每像素 3×3 采样。远景从程序生成的雪线、海岛、低空海湾与落日云顶重新烘焙辐射和距离，用有限视差重投影。风暴、粒子、近海波纹与倒影随时间计算。未贴旧视频或外部风景图。远景缓存仅适合短距离运镜。
- [镜头时间线](shots.h)驱动[人物姿势](rig.h)，用肩肘腕联动保持牵手。手套仍缺少细致的手指抓握，翻滚为手工运动曲线，脸部表情没有单独演出。约 22 秒从海湾到云顶用亮场跳过爬升，时间压缩很明显。
- [对白](talk.py)使用通用 Kokoro 合成声音，风、雷、心跳和配乐由[混音脚本](score.py)合成。父亲短促的“好”在雷声前较轻。主版内嵌 H.264 和 AAC，备用版用 270×480 的 324 张画面跟随音轨播放。
- 基于 36421e8 和原有 cinema-08-09。复核了既有 V10 校准与旧布景。本片有独立的光照和法线扩展，未走正式 V10 成片签核。未修改核心锁或将新动作直接升入公共库。

## 复查

[本次编码与动作检查](audit.json)覆盖解码后全部 648 帧。13.396 秒扑空时手套中心最近相距 12.26 厘米。17.35 秒后 232 帧的中心距按日志精度均为 4.8 厘米。18–22.5 秒每个三角面取第一个顶点，相对名义海平面的最小高度为 1.146 米。中心距无法证明手指没有互穿，水面抽查也没有模拟波峰碰撞。缩图逐帧差异只检查重复帧。

[播放记录](mobile.json)来自 390×844 的 Chromium 触屏模拟。主版原速完整播放，备用版跳到救援段和片尾，两版均验证重新播放。未用 iPhone 实机测试。此次四线程 roll 阶段计时 179.48 秒，另需场景烘焙、配音和后期时间。

## 本地重做

在仓库根运行，沿用[原布景环境](../environment/README.md)和 Embree 4，需要 Python 3.11+、NumPy、SciPy、Pillow、sherpa-onnx、Node、GCC、FFmpeg（libass、libx264）、Noto Sans CJK SC。预先把 sherpa-onnx 的 kokoro-multi-lang-v1_1 模型目录设为 KOKORO。播放器测试另需 Playwright 与 /usr/bin/chromium。临时目录请留数 GiB。编码文件散列只标记这一次输出。

```bash
set -eu
: "${KOKORO:?set the Kokoro model directory}"
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
export CPLUS_INCLUDE_PATH="$PWD/lib/v10/vendor"
T=$(mktemp -d)
F="$PWD/films/weightless/catch"
B="$T/render"
python lib/cinema/verify.py
python lib/v10rc/regression.py
for L in wildflight weightless; do
  export D="$T/$L"
  python "lab/$L/shoot.py" prep
  if [ "$L" = wildflight ]; then ids="2 4"; else ids=5; fi
  for i in $ids; do
    mkdir "$D/$i"
    (cd "$D/$i" && "$D/lens" "$i" && node "$OLDPWD/lib/cinema/bake.mjs")
  done
done
python "$F/build.py" "$B" "$T/weightless" cache
"$B/cache" 2 "$T/wildflight/2/volume.bin" "$B/bg2"
"$B/cache" 5 "$T/weightless/5/volume.bin" "$B/bg5"
"$B/cache" 4 "$T/wildflight/4/volume.bin" "$B/bg4"
"$B/cache" 4 "$T/wildflight/4/volume.bin" "$B/bg6" low
python "$F/build.py" "$B" "$T/weightless" film
bash "$F/roll.sh" "$B"
D="$B" python "$F/talk.py"
bash "$F/finish.sh" "$B"
python "$F/audit.py" "$B"
python "$F/mobile.py" "$B"
```
