# 雨停以后 · 北廊

[看三张静帧与滑动对照](https://lance-baba.github.io/all-movie/basalt/) · [中庭原图](https://lance-baba.github.io/all-movie/basalt/nave.jpg) · [侧廊原图](https://lance-baba.github.io/all-movie/basalt/nave-hdside.jpg) · [石阶原图](https://lance-baba.github.io/all-movie/basalt/nave-hddetail.jpg)

[公开参照研究](RESEARCH.md) · [开工表](WORKSHEET.md) · [自审与单项对照](REVIEW.md) · [本库原核心](../../lib/cinema/)

![雨后修道院中庭，树冠、圆窗和积水](review/nave-hero.webp)

本目录是一个独立的纯代码静帧实验。北廊为虚构遗址。三个机位使用同一座建筑、同一株树、同一片水面和同一个太阳。未使用 Blender、外部模型、照片材质、生成式底图或原项目源码。图像在 CPU 上离线生成，静态网页只负责展示。没有变更 V08、V09、正式技能或以往项目。尚无动态或跨布景验证。

## 可替换的四层

1. **布景**　[stone.h](stone.h) 负责轮廓与砌筑，[botany.h](botany.h) 和 [grove.h](grove.h) 生成叶片、树根和多级分枝，[court.h](court.h) 组装台阶、池底、外部林地与三个相机。本次提交给 Embree 的网格约 837 万个三角形。水面下有独立几何。镜头不参与生成场景。
2. **间接照明**　[main.cpp](main.cpp) 共用本库导出入口、V08 传递与 V09 的求交和采样基础。先算 80 × 56 × 88 的 V08 场。[field.h](field.h) 再在 64 × 39 × 78 个位置各发出 144 条射线，将可见天空和打到表面返回的漫反射分开，分别积入六个朝向。受光点按法线与相邻八个位置插值。首个命中点的间接照明及最终着色都引用 V08，混合系数是近似值。光场间距 36.6 厘米，不能精确描述狭缝或逐叶传输。
3. **表面和介质**　[patina.h](patina.h) 按位置、朝向和离水高度计算污痕、粗糙起伏、潮湿和苔藓。[light.h](light.h) 从水面向上追踪一次反射，向下折射到池底并按路径衰减。在太阳方向独立生成可见深度图，每个像素沿视线积分 128 个位置。日照阴影另作几何求交。这里只有近似单次散射，反射路径含距离雾，未二次积分光束。水波来自连续高度场，未做流体求解。
4. **成像与证据**　实验入口 `expose` 使用线性光、分层采样、亮部扩散和色调映射。旧入口 `render` 通过掩码 64 单独运行。两边使用同网格和相机。正式库的 `tracer.h` 摘要可证明基线依赖一致，不能证明实验图经过旧版完整成像。实验源文件另锁在 [lock.json](lock.json)。[shoot.py](shoot.py) 逐次保存摘要，[pack.py](pack.py) 从原始帧编码网页和审核样本。无外部图像输入。

## 复现

在完整仓库的独立工作副本中执行。会重写本目录下的静帧证据。测试环境为 Linux x86-64、GCC 14.2、OpenMP、Embree 4.3.3 头文件与运行库、Node 24、Python 3.12、Pillow 和 NumPy。字体工具沿用日光基线，需安装 Noto CJK 的 Sans 和 Serif Bold 字体。需要可写空目录，渲染器由本库脚本按本机 CPU 编译。

```bash
python lib/cinema/verify.py
cd lab/basalt
export D="$(mktemp -d)"
bash go
(cd "$D/site" && python -m http.server 8080 --bind 127.0.0.1)
```

- 主图 2560 × 1280，每像素 25 次采样。两个附加机位 1920 × 960，每像素 16 次。对照 960 × 480，每像素 9 次。[profile.json](profile.json) 定义尺寸与开关。网页展示压缩预览，数值核验使用仓库中的无损对照和原始 PPM 摘要。
- `$D/5` 内含几何导出、体积分布、六向光场和各次输出。几何、材质或太阳变更后须重新烘焙。更改源码时原锁会拒绝拍摄，应另立实验保存原证据。
- 本轮用第二个空缓存重新编译、导出并烘焙，逐字节比较 `mesh.bin`、`volume.cfg`、`volume.bin`、`direction.bin`、`on.ppm` 均一致。未承诺跨处理器、编译器或编码器得到同一摘要。
- 静帧技术检查通过。人工审片尚未签核，`art` 应返回 HOLD。现有动态重放脚本不认识新增方向场，本实验用上面的入口独立复现。
