# 最后一班轮渡 · 跳板

[在线试拍](https://lance-baba.github.io/all-movie/ferry-pilot/)　[带声 MP4](action-takes/haiyan-ramp-v1/preview.mp4)　[静帧原图](../haiyan/review/haiyan-hero.webp)　[内审意见](review/review.json)　[测量](review/audit.json)

本次拍的是[原计划](../../films/ferry/timeline.json)镜头 4 的前 3 秒（16 至 19 秒，384–455 帧）。用户认可新版轮渡静帧并要求试拍。单镜制作方内审通过，未替用户确认动态版，未放行整片。新版船的镜头与旧版场景仍须分开。岸站人物只做原有两种姿态复拍，不加戏。

## 画面和声音

- 以原图为起点。船和海面起始网格、光照方向配置与存档逐字节相同。雨丝改为各自拥有连续轨迹。首帧原始 RGB 和静帧的平均绝对差为 0.66 / 255。
- 逐帧重建浪面、船体和跳板，按镜头位姿重新追踪。1600 × 800，每像素 7 × 7 个样本，24 fps。首、中、尾、风险帧与开关校验见[记录](review/record.json)。没有补帧、图生视频、静态移图或外部画面。
- 2.32 秒金属限位，2.50 秒绿灯可见。原计时声轨截取对应区间，叠加程序合成的液压声和钢板声。带声版直接复制试拍视频流。[声音和检查程序](../../films/ferry/pilot/)
- 两根支杆取自运动后的三角面。按[列序](../../films/ferry/pilot/contact.cpp)保存帧号、弧度、支杆总长（米）、端点最大偏差和外筒长度漂移（毫米）。[实测](review/contact.txt)只验几何，未模拟流体动力或结构负荷。
- [原速粗剪](review/rough.json)是无声的单镜全长检查，另审带声 MP4。[浏览器数据](review/browser.json)为 Chromium 本机 1× 解码，序列是来源和播放统计。审片页两行另在统计前记录宽高。统计为时长、倍率、累计解码帧、丢帧、错误。直接打开无声视频时浏览器先自动播放，再回零计数，实际文件均为 72 帧。未用 iPhone 真机实测。
- 固定间接光场，船体小幅按曲线起伏。水面高光有细碎感，云层没有独立演化。只认可当前全景。岸桥、装载、近景水花、人物连续动作和跨镜节奏均不在此次结论内。

## 复拍

从根目录执行。S 是按[静帧环境](../haiyan/README.md)重建的原始 master 缓存，包含 lens、letters、tracer.h、diffuse.inc 和 5 号布景。完整检出符号链接。使用同一版编译器、CPU 指令集、字体和依赖，程序或输入不同需要另开批次。保留原锁，禁止为通过校验直接覆盖。首次建立新批次才用 shoot.py 写锁。

```bash
set -eu
export OMP_NUM_THREADS=4
m=lab/haiyan-motion
d=$(mktemp -d)
python lib/v95/movie.py verify
python lib/actions/archive.py list
python lib/v10rc/regression.py
python lib/v10rc/quality/replay.py
python lib/v10rc/studio.py screen lab/haiyan
python skills/cinematic/gate.py lab/haiyan art
python skills/cinematic/gate.py "$m" plan
python "$m/build.py" "$d/D" "$S"
bash films/ferry/pilot/contact.sh "$d/D" > "$d/contact.txt"
python lib/v10rc/studio.py pilot lab/haiyan --plan "$m/profile.json" --cache "$d/D" --trials "$d/trials" --shot 0
bash films/ferry/pilot/prepare.sh "$d"
python lib/actions/archive.py check "$m"
```

临时缓存中有全长无损帧、开关对照、试拍和粗剪。仓库保留带声版、证据摘要和审核记录。新复拍须按[原速审片步骤](../../lib/v10rc/README.md)重新检查，写入本次独立意见后执行下列命令。任何历史意见均不能自动移用。

```bash
python lib/v10rc/studio.py check lab/haiyan --plan "$m/profile.json" --cache "$d/D" --trials "$d/trials"
```

[跳板动作](action-takes/haiyan-ramp-v1/)仅为候选。独立导出轨道与实际网格的杆长误差小于 0.001 毫米。未做另两种道具和第二套布景验证，尚不能正式入库。
