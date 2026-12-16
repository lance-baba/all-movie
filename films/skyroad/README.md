> 当前分支为[国风动画头部试拍](JADE.md)，线上原片未改。

> 上轮为[开源头颈网格与表情试验](hm/README.md)，尚未用于正式影片。

> 上轮为[皮肤、视线与发束研究](IRIS.md)，线上影片保持原样。

> 本次[人物与山林造型研究](GROVE.md)基于 b50bda7。仅用于内部检验，不代表线上版本。

> 本分支为[人物与物件研究](STUDY.md)，未发布新成片。以下播放链接及历史验收资料对应旧版 4b5b74f。若要复现该片，请先切回 film/skyroad。

# 一剑凌霄 · 踏风

[横屏观看](https://lance-baba.github.io/all-movie/weightless/skyroad/) · [下载 MP4](https://raw.githubusercontent.com/lance-baba/all-movie/gh-pages/weightless/skyroad/skyroad.mp4) · [上一版](https://lance-baba.github.io/all-movie/weightless/ascend/)

前三次他都落回了地上。第四次，脚下多了一把剑。

102 秒，1280 × 640，24 fps，2,448 帧。五段连续跟拍，分章表示七年流逝。动画、配乐和拟音均由代码生成。没有使用参考网页的模型、纹理、音乐或录屏。

| 秒 | 章节 | 镜头设计 | 实现 |
|---|---|---|---|
| 0–24 | 凡骨 | 三跳跨木障与土墙，峰高 0.71、1.46、2.48 米。16.73 秒蹬地，镜头摆向侧后方，19 秒青剑接脚，屈膝后加速 | home.h、runner.h |
| 24–40 | 筑基 | 从高处压低到莲池，随曲线侧倾过月门，从竹林拔升 | lotus.h |
| 40–60 | 金丹 | 向右绕浮塔，再反向压坡俯冲，从龙身旁掠过 | cloud.h、palace.h |
| 60–74 | 渡劫 | 65.22 秒跃离青剑，旧剑坠落，金剑从前方靠拢，67.63 秒接脚 | storm.h |
| 74–102 | 剑尊 | 冲出云层，穿双门，列剑让路。少年落地收势，抬臂时两侧剑阵向他俯首 | summit.h |

## 画面与声音

沿用 film/ascend 的公共场景接口和 lab/daylight，保留上一版的独立页面。借鉴《烟柳》的逆光、垂柳和雾中多层殿宇。村口增加动态遮光，近景增加环境遮挡，远山加入多尺度起伏。主殿单独生成三重挑檐、瓦脊、窗格、柱头和灯笼。runner.h 让鞋、膝、腰、衣摆和剑分别运动。score.py 合成脚步、笛声、弦乐、雷声和接剑声。edit.py 在完整跟拍结束后做章节衔接，两次接剑都保留原镜头。

本片为重制试映。三景技术校准 54 帧摘要为 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。没有申请 V10 艺术验收或资产入库。每像素仍采样两次，细枝瓦线会有闪烁，山岛形状存在重复，衣袍由函数驱动。自投影只在村路近景开启。camera.txt 记录每帧用 86 条射线估算的相机与静态场景间距和最大视轴变化，不能证明全身接触和动态遮挡都正确。

## 从仓库根目录复现

使用 Bash、G++、OpenMP、Embree 4、仓库内头文件、FFmpeg、Noto Serif CJK、Pillow、NumPy 和 SciPy。手机模拟测试依赖 Python Playwright 与 /usr/bin/chromium。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=films/skyroad
python lib/v10/movie.py doctor
python lib/v10/movie.py demo "$D/cal"
python lib/v10/movie.py verify
bash "$d/build.sh"
bash "$d/compile-probe.sh"
for i in 0 1 2 3 4; do "$D/probe" "$i";done
for i in 0 1 2 3 4;do
  rows=(6 4 5 4 7)
  bash "$d/grid.sh" "$i" "${rows[$i]}"
done
for i in 0 1 2 3 4;do bash "$d/render.sh" "$i";done
python "$d/score.py"
bash "$d/edit.sh"
cp "$d/index.html" "$D/site/"
python "$d/audit.py"
python "$d/test.py"
```

输出在 $D/site。audit.json 保存发布文件摘要。audit.py 对四个分段和完整影片逐帧核对，独立解码全部音轨。player.json 来自 390 像素宽的 Chromium 模拟手机窗口，验证六处选段和重播。未用 iPhone 真机测试。
