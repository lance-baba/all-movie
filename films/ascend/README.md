# 一剑凌霄

[在线看](https://lance-baba.github.io/all-movie/weightless/ascend/) · [下载 MP4](https://raw.githubusercontent.com/lance-baba/all-movie/gh-pages/weightless/ascend/ascend.mp4)

少年十六岁出村，二十三岁登上凌霄宗。88 秒，960 × 480，24 fps，2,112 帧。五段御剑长镜头通过雾、云和雷光衔接。无旁白。画面与声音由程序生成。

| 秒 | 章节 | 镜头设计 | 实现 |
|---|---|---|---|
| 0–16 | 凡骨 | 巨鲲掠过旱村。剑尖失衡擦地，青光亮起时越过土墙 | home.h、life.h |
| 16–32 | 筑基 | 贴水顺着莲花和萤火穿过月门，抬头冲出竹林 | lotus.h |
| 32–48 | 金丹 | 云下爬升，苍龙先从塔间探头，再从镜头上方横穿 | cloud.h、palace.h |
| 48–60 | 渡劫 | 雷声切进剑阵，剑光熄灭后转金，穿过三道阵门 | storm.h |
| 60–88 | 剑尊 | 过山门，列剑分开。抬升后从第一人称拉至人物身后，两侧剑阵俯首 | summit.h |

## 画面与声音

以 62863ed 为起点，复用 lab/daylight 几何、颜色、静态场景和光线查询接口。core.h 管理静态环境与逐帧更新的运动几何、天空、反射和雾。main.cpp 每像素两次采样，在线性空间中计算高光扩散。score.py 合成拨弦、笛声、鼓、风雷、兽鸣及剑声。edit.py 用思源宋体对应的 Noto Serif CJK 字体绘制章节与朱印。

本片为风格化试映。三景技术校准 54 帧摘要为 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。新场景未申请 V10 艺术验收或资产入库。人物只在结尾以背影出现。远山、龙鳞和楼阁仍有重复造型。运动物体参与视线和水面反射，太阳遮挡只查询静态环境。

## 从仓库根目录复现

使用 Bash、G++、OpenMP、Embree 4、仓库内头文件、FFmpeg、Noto Serif CJK、Pillow、NumPy 和 SciPy。手机模拟测试依赖 Python Playwright 与 /usr/bin/chromium。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=films/ascend
python lib/v10/movie.py doctor
python lib/v10/movie.py demo "$D/cal"
python lib/v10/movie.py verify
bash "$d/build.sh"
for i in 0 1 2 3 4;do
  rows=4
  if [ "$i" = 3 ];then rows=3;fi
  if [ "$i" = 4 ];then rows=7;fi
  bash "$d/grid.sh" "$i" "$rows"
done
for i in 0 1 2 3 4;do bash "$d/render.sh" "$i";done
python "$d/score.py"
bash "$d/edit.sh"
cp "$d/index.html" "$D/site/"
python "$d/audit.py"
python "$d/test.py"
```

输出在 $D/site。audit.json 保存发布文件摘要。audit.py 对三个分段和完整影片逐帧核对，独立解码全部音轨。player.json 来自 390 像素宽的 Chromium 模拟手机窗口，验证五处选段和重播。未用 iPhone 真机测试。
