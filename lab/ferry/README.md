# 最后一班轮渡 · 静帧研究

> 第 04 张原海燕号已被退回。本页是首版复拍记录，按下列旧步骤运行会在 screen 停止。现行审阅和导出见[海燕号第二版](../haiyan/)。

[五张原图与声音](https://lance-baba.github.io/all-movie/ferry/)　[剪接与风险表](WORKSHEET.md)　[内审](REVIEW.md)　[准备工程](../../films/ferry/)

纯代码原创虚构。车身、岸站、渡轮和纪念碑均为三维网格，无外部生成图。沿用 V08 的光照体和 V09 的锁定成像基线，继承轿跑的车轮、灯具、部分饰面和薄透镜。货车重新生成驾驶室、货厢、轮拱和车架。海面是程序化高度场和分层反射，近岸白沫依船体距离计算。雨丝依三维位置、场景明暗和遮挡投影。船和码头是分开的摄影布景，没有验证靠泊碰撞或水动力。两组公路仍属一条路线，码头与船的不同角度不自动构成跨片复用。

## 从空目录复拍

依赖见[三场景说明](../triad/README.md)。Bash，仓库根目录，完整检出。Python 3.12、NumPy、Pillow、Node、FFmpeg、Noto CJK、g++、Embree 4。跨平台请重新检验浮点输出。使用本机 4 个 OpenMP 线程。两个构建分别生成光照体，不用之前的 mesh.bin 或 volume.bin。

```bash
set -eu
python lib/v95/movie.py verify
python lib/v10rc/regression.py
export OMP_NUM_THREADS=4
d=$(mktemp -d)
lab=$(mktemp -d lab/.ferry-XXXXXXXX)
cp lab/ferry/{*.h,*.py,main.cpp,profile.json,lock.json,WORKSHEET.md,REVIEW.md} "$lab/"
(
 cd "$lab"
 D="$d/master" SITE="$d/private" python shoot.py capture
 D="$d/new" W=1600 S=7 python shoot.py test coast truck quay ferry memorial
)
python lib/v10rc/studio.py stills "$lab"
python lib/v10rc/studio.py screen "$lab"
python lib/v10rc/repeat.py "$d/master" "$d/new" "$lab"
python lib/v10rc/repeat.py "$d/master" "$d/new" lab/ferry
```

最后一行把本次复拍的输出与存档比对。摘要通过只说明确定性。若改动需要锁新版本，先在新目录按更改范围复核，再运行 python shoot.py lock。不要复制旧审片意见。自动检查后核对三种尺寸和单项控制图。提交静帧前执行独立的制作方目检。本站使用以下导出方式，只展示通过 submit 的原始主图。临时音轨的生成方式见声音工程。

```bash
python lib/v10rc/studio.py submit lab/ferry --output "$d/gallery"
cp films/ferry/gallery.html "$d/gallery/index.html"
cp films/ferry/sound.m4a "$d/gallery/sound.m4a"
```

没有动态开拍批准，不能用静帧记录或静帧音轨替代逐镜动态审核。V9.5.1 正式制作线保持不变。
