# 天阙 · 江龙研究资产 10

纯代码资产，未做正式入库签核。生成源为 [riverDragon](../../creatures.h)，第 235 帧是按 24 fps 取样的屈臂姿态。两个文件解压后都以颈部 spineAt(t,0) 为原点，Y 朝上，比例相同。

* river-dragon-235.obj.gz 是躯干至四处掌根的共享网格，12,768 个使用中的点。分组只区分选区，勿按组拆点。颈尾各开放一圈，指爪、头部单独生成。适合改轮廓和做变形测试。
* river-dragon-235.glb.gz 是带顶点色与法线的整龙静态快照，1,186,455 个非退化三角形。保留鳞片、角、鬃毛、口腔、指爪等几何。为方便交换，颜色限幅至 0–1，统一双面材质，不含影片着色器、灯光、骨骼或动作。用它查看形体，复拍用原渲染器。
* [topology.json](topology.json) 保存每个姿态最差的一对邻面转角。检查范围限共享网格，不覆盖非相邻面穿插和毛发碰撞。

## 复用

在包含这版源码的仓库根目录运行。需要原项目编译环境、Python 3 与 NumPy。使用普通 Python，禁止 -O 禁用检查。

```bash
a=lab/heaven/assets/river-dragon
tmp=$(mktemp -d)
python -B "$a/build.py" "$tmp/export"
python -B "$a/sweep.py" "$tmp/export" > "$tmp/net.json"
diff -u "$a/topology.json" "$tmp/net.json"
python -B "$a/pack.py" "$tmp/export" 235 "$tmp/assets"
gzip -dk "$tmp/assets/"*.gz
```

pack 支持 201 至 244 帧。检查连续性时把新姿态代入 sweep，再看最弯的一帧与离镜头最近的一帧。跨平台编译产生的末位误差需核对。新片若改横截面点数、环数或开口，必须同步更新 audit 的边界规则。OBJ 和 GLB 是生成结果，修改源模型后需再导出。

第 235 帧未压缩内容 SHA-256

```
2b44ebb2d7fc36f6fa3f73a53c69a0f82bf54937922d1785f6285ad84cc9d2a8  river-dragon-235.obj
b7242ddd286c7b1c52e15c0cf145bec2eca1baca7a5b2e06e4531a3fbdc2aea4  river-dragon-235.glb
```

## 第十轮复查

第八轮仍可从提交 1e7c6de 取回。第九轮保留在 aa24ea8。本轮另需 SciPy 检查落点。固定第 221 帧作为排鳞参考，修改参考姿态会改变全身排列。换片时先固定生长位置，再动曲线。导出器临时插入只读记录逻辑，影片渲染时不写文件。

```bash
python -B "$a/test_net.py" "$tmp/export"
python -B "$a/bindings.py" "$tmp/export" > "$tmp/bindings.json"
diff -u "$a/bindings.json" "$tmp/bindings.json"
python -B "$a/check_snapshot.py" "$a"
```

bindings.json 中每帧三个数分别为最近邻根距除以局部期望间距后的最小值、第 1 百分位和中位数。它只能检测根部拥挤，无法判断鳞缘穿插。check_snapshot.py 检查两份压缩文件的原始摘要、网格索引范围、GLB 数据长度和法线。

## 检查薄鳞搭覆

```bash
python -B "$a/lap.py" "$tmp/export" > "$tmp/lap.json"
diff -u "$a/lap.json" "$tmp/lap.json"
```

独立导出器第二个参数为 2 时记录每片鳞的 15 个真实顶点和皮肤法线。lap.py 在前 125 圈的主体区域，按 48 条主列的生成顺序取连续两片，从前片自由缘中点沿皮肤法线向内投射，和后片 16 个三角面求交。above 是探针落在后片上方的数量，below 是中心压到后片以下或齐平，miss 是投影落在后片外。一个中心点不能代表整片鳞，不能外推到四肢、尾尖或其他模型。切换列数、排布或曲面采样时也要更新分列和探针索引。

## 第十一轮 · 反光材质

保留第十轮 GLB 与 OBJ 作为形体基准。GLB 的统一粗糙度只用于通用查看器。影片实际效果需用 [keratin.h](../../keratin.h) 与原渲染器，安装方式参见 [build](../../build)。没有把光影烤进顶点色。新编译器路径重导出 GLB 可能有浮点末位差异，check_snapshot 校验的是已归档原件。

* [coat-235.npy](coat-235.npy) 为第 235 帧 16,700 × 9 个 float32。按程序生成的鳞片顺序排列。列名见 [coat.json](coat.json)。panel 从 0 起，指向原始网格 cells 的面序号，u、w 是双线性坐标。不是 GLB 的顶点索引。最后三列为该姿态下的世界空间生长方向，移动时必须重算。
* 前六列与姿态无关。基础粗糙度在鳞片内部还会按鳞脊、边缘和局部纹理调整。一个主片 15 个顶点，按五道截线、每道三点排序。变动布局后要同步更新插值与检查。毛发着色需要每个三角形的第二到第三顶点沿发丝，不适用于任意重排的三角网格。
* 先按前文创建 tmp 并编译导出器。光学探针直接编译实际材质函数，在固定灯光和可切换遮挡的测试环境中运行。使用 g++ 默认断言，不加 -DNDEBUG。

```bash
g++ -std=c++17 -O2 -Ilab/heaven -Ilab/daylight -Ilib/v10/vendor "$a/probe.cpp" -o "$tmp/probe"
"$tmp/probe"
python -B "$a/materials.py" "$tmp/export" "$tmp/coat" > "$tmp/coat.json"
diff -u "$a/coat.json" "$tmp/coat.json"
cmp "$a/coat-235.npy" "$tmp/coat/coat-235.npy"
```
