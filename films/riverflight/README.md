# 借一双翅膀

[横屏播放](https://lance-baba.github.io/all-movie/weightless/riverflight/) · [镜头计划](route.md)

60 秒、24 fps、896 × 504。虚构水乡，纯代码连续飞行。无素材视频、无图片贴片、无对白。原始环境由 C++ 和 Embree 生成。玻璃与水面追踪反射，稻穗与飞鸟使用几何模型。白鹭单独投影，检测主场景遮挡，没有参与水面倒影。模型、树冠、田块仍有程序化痕迹。

从 3c48da7 起步。依照 lib/v10/lock.json 校准，运行 python lib/v10/movie.py demo，54 帧摘要 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。新布景使用 lab/daylight 的几何、材质定义、幕墙和射线接口，光照、轨迹、双采样和声音为本片单独实现。独立作品试映，未走静帧艺术签核、正式收片或动作入库。

## 复现

在仓库根使用 Bash，需 V10 仓库依赖、G++、libembree4、FFmpeg、Python 3、NumPy 与 SciPy。播放器测试另用 Playwright 和系统 Chromium。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=films/riverflight
python lib/v10/movie.py doctor
python lib/v10/movie.py demo "$D/check"
python lib/v10/movie.py verify
bash "$d/build.sh"
bash "$d/grid.sh"
bash "$d/test.sh"
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor "$d/clearance.cpp" -l:libembree4.so.4 -o "$D/checkroute"
"$D/checkroute"
python "$d/sound.py"
bash "$d/render.sh"
bash "$d/finish.sh"
bash "$d/inspect.sh"
python "$d/audit.py"
python "$d/test.py"
```

影片、两段备用 MP4、封面与网页在 $D/site。每帧向 86 个方向检测到最近的静态表面，最小采样距离 1.130 米，出现在第 285 帧（从零开始）。audit.py 比对分段视频和整片的解码像素，音频分开从无损母带导出。test.py 测试模拟手机窗口的播放和跳转。
