# 澜川 · 晴日 V09

[观看 15 秒动态实验](https://lance-baba.github.io/all-movie/daylight09/) · [镜头计划](WORKSHEET.md) · [复查](REVIEW.md) · [静态母版](../../lab/daylight/README.md)

本次只验证同一批纯代码近景资产能否拍成动态镜头。画幅 2:1，1280 × 640，24 fps。各镜 120 帧，单镜与全片共用编码。无音频。网页按需加载单镜，也能将发布片的中帧与缩至同尺寸的母版对齐。两者的风相位和采样不同。

## 复现

依赖与 [Daylight 静帧](../../lab/daylight/) 相同，另需 FFmpeg、ffprobe、libx264。预留 5 GB 临时空间。Debian 的 Embree 4 开发包提供头文件，指定其他目录时设置 CPLUS_INCLUDE_PATH。下面从本目录执行。

```bash
set -eu
export D=$(mktemp -d)
export OMP_NUM_THREADS=4
export STILLS="$D/stills"
mkdir -p "$STILLS"
for name in facade lake corner; do
  curl -fLsS "https://lance-baba.github.io/all-movie/daylight/$name.jpg" -o "$STILLS/$name.jpg"
done
manifest="$PWD/../../lab/daylight/SHA256SUMS"
(cd "$STILLS" && grep '\.jpg$' "$manifest" | sha256sum -c -)
bash shoot.sh
bash pass.sh
python controls.py
bash finish.sh
python mobile.py
python validate.py
```

静帧 JPEG 仅供网页对照，取景渲染本身可以离线完成。mobile.py 使用 Chromium 与 Playwright，在本地回环地址测试。复现会更新当前工作副本内的实验记录和摘要，不会推送。建议在独立分支上运行。CPU 指令、编译器及编码器可能影响逐字节结果。

## 动态实现

- [build.py](build.py) 在临时目录适配已经锁定的静帧源码。未修改旧场地。复用材质、曝光和镜头参数。相机、采样、几何运动和基线均列在 [lock.json](lock.json) 中。改动渲染依赖需要审查差异，重建锁后重拍受影响镜头。
- [camera.cpp](camera.cpp) 与 [rig.h](rig.h) 构造离线摄影机。三段轨道分别移动约 3.9、3.3、2.5 米。每镜第 60 帧回到母版位置。每帧真实求交，保留最近可见表面深度和分类，输出平方根编码的线性辐射量。每个场地只建一次加速结构。
- [wind.h](wind.h) 为近处树木与柳树生成 16 个时间位置，Embree 在相邻位置间插值。枝叶和枝干用连续空间函数形变，保留树干基部，参与可见性、反射和太阳遮挡。风为合成运动，未建植物力学。水面四组不同频率的噪声以不同相速移动，扰动反射法线。未计算流体动力学。
- [resolve.cpp](resolve.cpp) 在同一镜头内最多使用前后各 6 帧，将中心帧的可见点重投影至各机位。用深度衰减遮挡边缘贡献，近树用局部速度补偿。玻璃和水面缩短有效历史，最后做保边平滑。原片为每像素 2 个主样本加时域合成，静帧为每像素 49 个样本。两者不能视作同等精度。后处理版本另存 [摘要](review/post.sha256)。
- [pass.sh](pass.sh) 再拍独立开关图。风对照固定在 2.5 秒相位，水面依旧流动。反射对照仅替换水和玻璃等对应分支的环境反射。与时域处理分开比较。静帧复用验证不能代替跨影片验证。
- [encode.sh](encode.sh) 每镜独立编码，使用轻量降噪、BT.709 和 H.264。合片时直接拼接码流。[audit.py](audit.py) 从发布视频解码取样，检测剪辑、亮度、色彩、静音、帧数、分段与整片一致性。正式放行和资产入库仍需另审。

原始样本的 8 字节记录只用于本次离线合成。归档源码、版本和复查证据，避免将数 GB 的临时帧写入仓库。
