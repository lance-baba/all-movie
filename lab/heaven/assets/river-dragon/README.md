# 天阙 · 江龙研究资产 08

纯代码资产，未做正式入库签核。生成源为 [riverDragon](../../creatures.h)，第 235 帧是按 24 fps 取样的屈臂姿态。两个文件解压后都以颈部 spineAt(t,0) 为原点，Y 朝上，比例相同。

* river-dragon-235.obj.gz 是躯干至四腕的共享网格，12,320 个使用中的点。分组只区分选区，勿按组拆点。颈尾各开放一圈，手掌、指爪、头部单独生成。适合改轮廓和做变形测试。
* river-dragon-235.glb.gz 是带顶点色与法线的整龙静态快照，760,112 个非退化三角形。保留鳞片、角、鬃毛、口腔、指爪等几何。为方便交换，颜色限幅至 0–1，统一双面材质，不含影片着色器、灯光、骨骼或动作。用它查看形体，复拍用原渲染器。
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
c1239bb11b018cf862ac291d600f0e0b22b4b6eeab91fe502b93d8481b2d2296  river-dragon-235.obj
778fc17202b42e8d74e5effd38e751b5fdbeab16a21e5bc7eeab806f909c1c00  river-dragon-235.glb
```
