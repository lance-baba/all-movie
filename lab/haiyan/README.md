# 海燕 07 · 第二版

[新船原图](https://lance-baba.github.io/all-movie/ferry/ferry.webp?v=2) · [五张静帧与音轨](https://lance-baba.github.io/all-movie/ferry/?v=2#haiyan) · [审片记录](REVIEW.md) · [镜头计划](WORKSHEET.md)

原第 04 张未获认可。旧工程保留供复拍溯源，原图已在 [首版逐图记录](../ferry/review/internal.json) 登记。原批次仍可复现，整包重新送审会被拦截。用户已认可新版第 04 张静帧。见[资产保护与复拍结果](../../lib/v10rc/quality/)。后续已获单镜试拍请求，见[动态试拍与内审](../haiyan-motion/)。未放行整片或正式入库。

- [船壳与跳板](structure.h)用不同高度的水线围出曲面。甲板长约 36 米，最大宽约 12.3 米。以米为单位，甲板高度为零。
- [上层结构](bridge.h)由敞开车道、侧梯、救生设备和退后的驾驶室组成。[布景](strait.h)提供岸吊、岛脊和海面网格。
- [反射与浪花](spray.h)从同一个高度场估计法线，结合灯位、遮挡及到船边的距离。[材质](maritime.h)处理钢板、锈蚀、水线与玻璃。
- [车道与铆钉检查](main.cpp)随正式静帧构建执行。单独的[反例测试](../../films/ferry/test_haiyan.py)用两份临时错误模型核对能否发现安装偏移和通道障碍。

## 独立复拍

按[环境说明](../triad/README.md)配齐工具，完整检出后在根目录执行。不要把临时文件夹中的试图上传。只有制作方针对该批证据目检后才能使用 submit 导出。

```bash
set -eu
python lib/v95/movie.py verify
python lib/v10rc/regression.py
export OMP_NUM_THREADS=4
d=$(mktemp -d)
lab=$(mktemp -d lab/.haiyan-XXXXXXXX)
cp lab/haiyan/{*.h,*.py,main.cpp,profile.json,lock.json,WORKSHEET.md,REVIEW.md} "$lab/"
(
 cd "$lab"
 D="$d/master" SITE="$d/private" python shoot.py capture
 D="$d/new" W=1600 S=7 python shoot.py test haiyan
)
python lib/v10rc/studio.py stills "$lab"
python lib/v10rc/quality/capture.py "$lab" "$d/master"
python lib/v10rc/quality/replay.py --study "$lab"
python lib/v10rc/studio.py screen "$lab"
python lib/v10rc/repeat.py "$d/master" "$d/new" "$lab"
python lib/v10rc/repeat.py "$d/master" "$d/new" lab/haiyan
python films/ferry/test_haiyan.py "$d/master"
python lib/v10rc/studio.py submit lab/haiyan --output "$d/gallery"
```

最后一条命令针对已内审的存档，仅导出海燕号这一张图及查看页。正式审片页只用其中的 haiyan.webp 替换 ferry/ferry.webp，索引使用 [gallery.html](../../films/ferry/gallery.html)，另外四张与声音沿用上一次已导出的文件。
