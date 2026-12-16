# 晴窗厨房 · 可复用室内资产 0.2

[手机选景与清洁前后对照](https://lance-baba.github.io/all-movie/kitchen-v2/) · [复核范围](REVIEW.md)

![厨房全景](views/kitchen.jpg)

在 film/quick-fix-motion 分支复用。长度单位米，Y 向上，Z 向房内。台面高 0.908，主墙瓷砖正面约 z=-1.9665，单元 300 × 150 毫米。擦拭中心约 (-0.144,1.24,-1.9665)。灶具与红锅属于独立 hob() 组。拍清洁时可移走锅具并重新烘焙，保留操作距离。场景采用晴窗客厅同套家庭物件和配色，独立空间与光场，未连接客厅门洞。

| 组件 | 可调整内容 |
|---|---|
| kitchen.h | 灶区、吊柜、水槽、冰箱、台面与窗外。厨房主体入口 kitchen() |
| joinery.h | 两块圆角砧板与刀痕、分层陶罐、木匙、硅胶铲与钢丝打蛋器 |
| breakfast.h | 可独立摆放的咖啡机、杯盘、柜体和挂画 |
| lived.h | 洗涤瓶、沥水架、盘碟、毛巾与挂杆 |
| finish.h | 石材、木皮、柜漆、釉面。grime() 预留连续遮罩替换位置 |
| lens.h、main.cpp | V10 RC1 静态相机适配及机位表。保留透镜分层采样、轻微边缘衰减与稳定随机种子。未调用 V10 动态历史恢复 |
| shapes.h、furniture.h、garden.h | 指向 ../sunroom-detail 的相对链接，连同 lib/home 一起保留 |

复用 V08 室内间接光、V09 Embree 可见性与材质。V10 相机来源为 [c769425](https://github.com/lance-baba/all-movie/blob/c769425ec37828fa41a893532049b2489b4c64e0/lib/v10rc/camera.h)。静态预览，非整片签核。旧 CPU 缓存依赖客厅几何分区，厨房没有启用。

## 复拍

按晴窗客厅环境安装 Embree 4、G++、Node、Python、Pillow、NumPy 和 Noto CJK。先在根目录跑 V09 与 cinema 的 verify.py，再进入此目录。用全新 D，避免覆盖其他项目产物。

```bash
export D=$(mktemp -d)
export OMP_NUM_THREADS=4
bash build.sh
(cd "$D/3" && ../lens 3 1600 3 test.ppm 0 9 1)
```

最后两个数字为机位与状态。0 全景、1 反侧、2 灶区、3 近景、4 洗涤、5 备菜、6 正立面、8 早餐角、9 擦拭。状态 0 油膜、1 擦开、2 洗净、3 油膜上滴酱汁。当前四态用于找反差，拍动作时需改由布或刷头实际接触路径驱动。展示文件为本目录 index.html 及 views/，放在同一目录。

## 第二轮选景

[保留第一版](https://lance-baba.github.io/all-movie/kitchen/)。按住对照图可回看第一版全景。精修版相机在色调映射前按最亮通道压缩强光，保留朝阳的暖色。灶台的红色锅具使用独立珐琅材质。咖啡机补了压力表和旋钮包边，水槽加不锈钢翻边并让开柜体内部。擦拭测试沿局部路径计算布纹、力度变化与收尾残留。备菜特写重新调整了构图与曝光，其他对照用全景固定机位。
