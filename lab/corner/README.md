# 晴窗家 06 · 街角的两位熟人

[手机看图](https://lance-baba.github.io/all-movie/sunny-home/corner/) · [英文店招](https://lance-baba.github.io/all-movie/sunny-home/corner/?lang=en#fruit) · [图目](public.md) · [开工表](WORKSHEET.md) · [复核](REVIEW.md)

为《先别费劲》接出两间街坊小店。两幕是独立的时间点，店与店之间可以剪切。小车在各自的镜头里作载物道具。若在连续剧情中让两人共用同一辆，先交代借用，或给第二辆改色。没有新增家庭成员。图库只公开静帧、说明和看图页面。

## 可调用的角色与物件

|对象|位置和状态|复用提示|
|---|---|---|
|周叔 Zhou|人物 0，站左侧，眼高约 1.64 米。短胡须、浅色发绺、蓝制服和胸牌|平时在驿站帮忙搬东西，出门买菜常被米拉多塞点。在驿站托箱向人看，在果铺低头看橙子。|
|米拉 Mira|人物 1，站右侧，眼高约 1.51 米。卷发高髻、黄发带、金耳环、绿围裙|看见带车来的人就给他多装些。取件时低头，回店后端着一筐橙子抬眼笑。|
|驿站|shop.h 的 post、stand、pane、placard 和 street::route|取件柜、编码货架、柜台、台秤、包裹和吊灯。面单为绘制的条纹，未嵌地址或真实物流数据。|
|果铺|shop.h 的 kiosk、planter，stock.h 的 fruit、tray|遮阳棚、窗框、双侧陈列，三种水果按排轮换。近景橙子单独细分。陈列签按果种选取。|
|手持件|stock.h 的 parcel 和 tray。两件外廓各 340 × 263 毫米。箱高 178 毫米，筐框高 102 毫米|手指托底，拇指扶侧。people.h 中 carry 以底面为基准，换宽度要同步调腕位。|
|手拉车|stock.h 的 cart，手柄中心离地 0.986 或 1.043 米。袋口净宽约 366 毫米、净深约 284 毫米|单件水平放入有尺寸余量。此处停在空车握持。未模拟动态放入、爬楼、承重。两种高度是造型设置。|
|文字|letters.py 与 word 函数|中文和英文各一套，分区号不变。EN=1 切换文字层。镜头正面有中文或英文环境，不能据此宣称在特定国家拍摄。|

## 机位与复现

相机表在 camera.h，米制三维空间，Y 朝上。0 为 2 比 1 的全景，1 留作反侧复核。2 至 7 依次为双人、周叔、米拉、托物、轮组或货架、车把。EMPTY=1 同时撤掉两人及随身物件，再重烘。横幅和竖幅独立取景。机位 0 和 2 均有中英同构图和无人的中文净景。手机看图页可切换两种界面语言。

在含 Embree 4、g++、Node、Pillow、NumPy、Noto CJK 的环境中运行。以下命令会重写本目录的图片与证据。复看当前版本时仅运行 gate 和 replay 即可。新镜头复制到独立工程，勿覆盖已用版本。

```sh
export D=/workspace/scratch/corner-rebuild
export OMP_NUM_THREADS=4
bash run.sh
python pack.py
sha256sum -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
python ../../lib/cinema/replay.py .
```

## Blender 4.3 排戏副本

在完整渲染缓存上运行以下步骤。tools/extract.py 使用原本的几何生成函数，在部件交界插入导出点。导出的场景保留两名演员、各自的头部、手中物品和车子。用人物的 origin 对象整体移动身体和头部，道具要另动。可单独关掉文字集合，中文和英文层互斥。使用材质或渲染视图看透明店招，实体模式会把文字面片显示成实心块。相机 00 和 01 须用横幅 2 比 1，其他用竖幅 9 比 16。使用顶点色、简化材质和原始太阳方向。正片仍用项目光照与表面。无骨骼和关键帧。

```sh
python tools/extract.py
for name in parcel fruit
do
  blender -b --factory-startup --python-exit-code 1 --python tools/studio.py -- "$name"
  blender -b "$D/interchange/$name.blend" --python-exit-code 1 --python tools/check_blend.py
done
```
