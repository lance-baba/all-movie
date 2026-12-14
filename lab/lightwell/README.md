# 北廊 · 柱间透光

[同机位对照](https://lance-baba.github.io/all-movie/fogbell/rays/#stone) · [自审](REVIEW.md) · [复拍步骤](../sunbreak/README.md)

独立验证近距离的阳光散射。沿用[北廊原场景](../understory/)与环境光。主机位和侧机位都使用海岬的 [sunpath.h](../sunbreak/sunpath.h)，遮挡来自本地[太阳方向深度图](roof.h)。保留原算法、关散射、去遮挡和四项基础开关。未使用灯塔的天气时钟。

本次用 PINNED=1 核对原网格与光照体、方向探针、体积配置的摘要，并以新程序重新导出网格和配置逐一验证后沿用缓存。没有这些文件时用默认命令重烘。两处静帧一起打包和复核。仍待本轮视觉确认及动态验证。
