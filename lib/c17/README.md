# Cinematic 1.7 · 双轨制作

[新片从这里开始](DUAL.md) · [《六岁》实测](../../films/six/)

以下为历史候选版的接口和案例，保留原锁。

## Cinematic 1.7 RC · 按镜头自动升档

[制作技能](../../skills/cinematic/SKILL.md) · [试映《三声》](https://lance-baba.github.io/all-movie/three-horns/) · [逐镜记录](../../films/three-horns/) · [1.6 分档](../tiers/)

本模块给纯代码试拍加上实际重算循环。原版 studio 和 1.6 的试剪建议仍可独立使用。RC 不改原档、不签字、不写 release 或 library。当前接入汽车和海燕号两种渲染程序，登记了一个完整案例。未支持的项目执行旧版。仅用 Python 3.11+ 与 NumPy 可测试调度器。影片复核还需要 FFmpeg、Node 和原工程依赖。

## 运行

在仓库根目录执行。离线检查复算测量表的判断和绑定，不重画原帧。指定视频时还会核对本次发布文件并完整解码。

```bash
python lib/c17/test_gate.py
python lib/tiers/test_tiers.py
python lib/c17/check.py films/three-horns
curl -fL https://lance-baba.github.io/all-movie/three-horns/three.mp4 -o /tmp/three-horns.mp4
python lib/c17/check.py films/three-horns --video /tmp/three-horns.mp4
```

[从头生成渲染批次](../../films/three-horns/reproduce.sh)另需原工程构建物。复拍报告保存在新的临时目录，不改历史记录。复验入口核对原锁、动作回收、测量顺序、最差点、动态指标、内审记录和播放数据。摘要用于发现漂移，不能证明一份自制记录的真实性。

## 新渲染器怎样接入

先固定本片计划、可选档与测量办法。对照 [car.py](../../films/three-horns/car.py) 或 [ship.py](../../films/three-horns/ship.py) 编写独立适配。不同类别的误差规模不同，应先校准。人物身份和接触、无参照或未接入的镜头保留原版。正式母版仍要求原有逐镜流程。

```python
attempts, movie = climb(levels, probe, finish, limits, frames, trajectory)
```

1. 每个镜头单独调用。按从便宜到保守的顺序给出 levels。probe(level) 真实渲染，返回以镜内帧号为键的四项分数。必须覆盖 frames 中每个首中尾与风险帧。用 metric(reference, test, box, stride) 比较同一机位、时刻、色域的 RGB 数据。分数顺序是全幅 PSNR、全幅平均绝对差、重点区 PSNR、重点区平均绝对差。PSNR 越高越好，差值越低越好。limits 按相同顺序传入。禁止用均值掩盖单个坏帧。
2. 当探测不过时不必算该档余帧。通过才调用 finish(level) 返回完整视频，trajectory(movie) 解码全部画面并返回统计字典和问题列表。字典至少含相邻帧亮度变化的 min、median、max。非空问题列表触发下一档。空间或时间都要检查。证据缺失、错误格式、程序异常、中间文件漂移应立即停止，不能当成画质问题跳过。最后一档失败抛出 HOLD。
3. 同一机位、同一采样布局可在本批复用光线。改采样密度、输入或镜头后须清掉失效数据。渲染计时须包含所有失败尝试，探测单独重放时不能把重放时间当原渲染时间。
4. 保存 attempts 和输出摘要，使用 verify_attempts 及片内动态规则从原始分数复核每次选择。记录复核与重新解码分开。新增案例需登记适配器、正反例、内审和播放器检查。审核发现画面问题仍可退回，自动升档不能修复错误建模或错位的剧情。
