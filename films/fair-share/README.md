# 一克都不差

[手机看预览](https://lance-baba.github.io/all-movie/fair-share/) · [分镜](WORKSHEET.md) · [复核](REVIEW.md)

复用 lab/kitchen 的已核准布景，在独立目录导出 3 号景、烘焙环境光。脚本使用留存的八句本地合成语音。cast.py 仅用于备选试音。厨房秤与水果是三维几何，读数随动作演绎，不能用于计量。项目内需 Python、Pillow、SciPy、NumPy、Playwright、Chromium、FFmpeg、Node、g++、Embree 4 和项目字体。

从仓库根目录运行，头文件按需配置 CPLUS_INCLUDE_PATH。

```bash
export D="$(mktemp -d)" OMP_NUM_THREADS=4
export B="$D/build"
mkdir -p "$B/3/frames" "$D/3"
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
root=$PWD
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$root/lib/cinema/bake.mjs")
cd films/fair-share
python sound.py
python plan.py
python shoot.py 0 11 19 38 72 88 96 105 124 168 193 213 225
# 关键帧检查后运行
python shoot.py
python encode.py
python check.py
python playback.py
```
