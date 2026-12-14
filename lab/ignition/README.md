# 雨停之前

[手机播放](https://lance-baba.github.io/all-movie/ignition/) · [静帧对照](https://lance-baba.github.io/all-movie/carriage/) · [镜头表](WORKSHEET.md) · [内审](REVIEW.md) · [动作候选](action-takes/ignition-coupe-v1/)

本片是验证同款双门车运动的三维试验。制作方内审范围限于技术预览。保留 V9.5.1 正式线，未授予 V10、正式资产或成片资格。两张静帧获用户整体认可，分项说明由制作方整理。没有独立观众原速签核。

## 实际渲染规格

- 每帧新建视线，移动真实三角网格、法线、文字与前灯，用 Embree 重求可见性、阴影、漆层和玻璃反射。启动前先按原版导出网格对照，再去掉车辆烘焙静态光场，避免车影粘地。空场光照体不提供车辆运动造成的多次漫反射更新。
- [时间和机位](camera.cpp)以车身和四个独立车轮的局部坐标为基础。阿克曼转向与后轴路径按弧长积分。动力只描述平地低速，俯仰和回弹是解析曲线。驾驶位在两个宽机位中使用三维剪影，未制作表演。车身上水珠随车移动，没有模拟沿漆面流淌。
- [渲染接入](build.py)在临时目录展开原锁版头文件，加入车轮、灯光、局部材质坐标和湿地函数。水花从四个轮胎触地点按湿区、速度、重力计算并做深度测试。没有体积流体求解。雨水和车轮运动的复用范围分开记录。
- 静帧的 1600 × 800 和 7 × 7 采样是原参照，保存在 profile 的 width、strata。动态预览的有效设置在 experiment。每帧原生 896 × 448，每像素一次带抖动的主射线，含次级照明射线。前后各最多七帧投影回对应运动部件，剔除深度跳变，在线性空间重建并按运动向量模拟快门。切镜时清空历史。成片编码放大到 1280 × 640，24 fps。没有使用静图或生成底图。
- 原版 studio 只会移动静态机位。本试验由 [shoot.py](shoot.py) 引用 studio.plan、samples、window、evidence、video 与 clearance。使用另一个包含运动程序哈希的检验键，按实际动态分辨率检查，开关对照为 512 × 256，2 × 2 采样。运动试拍与整批预览走片内 pilot、check、batch。不能把它们当成原版 49 spp 正式批次。未改变原版入口及其限制。

## 复拍方式

要求使用[原静态工程](../carriage/)的完整构建缓存，原版镜头二进制、字形和光照文件摘要都要一致。下列命令从此目录执行。渲染使用全新工作目录。本地临时光线缓存不得跨改动沿用。已归档的签核不应用于新批次。

```bash
set -eu
export STATIC=/absolute/path/to/carriage-cache
export MOTION=$(mktemp -d)
export OMP_NUM_THREADS=4
cp "$STATIC"/{tracer.h,diffuse.inc,letters} "$MOTION"
python build.py "$MOTION"
bake=$(realpath ../../lib/cinema/bake.mjs)
for i in 2 3; do
  shot=$((i==2 ? 0 : 4))
  mkdir "$MOTION/$i"
  (cd "$MOTION/$i"
   ../run "$shot" baseline
   cmp mesh.bin "$STATIC/$i/mesh.bin"
   cmp volume.cfg "$STATIC/$i/volume.cfg"
   ../run "$shot" empty
   node "$bake")
done
python verify_motion.py "$MOTION"
python shoot.py pilot 0 1 2 3 4 5 6
python shoot.py rough
```

在新批次按[逐镜规范](../../lib/v10rc/)检查首中末、风险帧、单项开关与 1× 试拍、粗剪，记录本次意见。抽帧和解码与人类签核分列。复审后方可执行以下步骤。原始中间帧、光线缓存和临时媒体不在仓库中。关键图、测量表、源摘要与意见保存在 [review](review/) 下，公开播放文件在 gh-pages 分支。

```bash
python shoot.py check
python shoot.py batch 0 1 2 3 4 5 6
bash finish.sh
python review/qa.py "$MOTION"
python review/play.py
python review/probes.py "$MOTION"
```

[运动组件](action-takes/ignition-coupe-v1/)的测试程序只输出变换。源组件重新制作时用 review/collect.py 收集样段并分配新 ID，保留既有候选及原片记录。
