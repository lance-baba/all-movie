# 晴窗客厅 · 物件近看

[打开对照图集](https://lance-baba.github.io/all-movie/sunroom-detail/) · [物件库与用法](../../lib/home/) · [原客厅](../sunroom/) · [复核范围](REVIEW.md)

![茶几](views/new5.jpg)

同一间房，沿用原版灯光方向和相机，分别烘焙间接光。0 为全景，4 与 5 为入口和茶几。11 至 18 是为对照新增的局部机位，19 为换色、换角度、去掉饮料的空杯试拍。日常版与原版均可独立使用，旧影片与原环视未替换。

## 复现

使用仓库 Cinema 构建环境，需 Embree 4、G++、Node、Python、Pillow、NumPy 及 ImageMagick。保留相邻 sunroom 原场景和其 views、review。使用全新绝对路径作为缓存，避免重用过期原版对照。完整拍摄命令如下。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd lab/sunroom-detail
export D=$(mktemp -d)
bash scripts/render.sh
```

局部试拍在单独工作副本中运行，先创建缓存子目录 mkdir -p "$D/3"，再运行 bash test.sh 11 14 16。试拍会按当前代码重建制作锁和光场，画面留在缓存。正式复核前须重新生成全套证据。静态部署复制 index.html、views 和 thumb。对照模式左边原版，右边精修。手机可点大图放大。
