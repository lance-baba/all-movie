# 手部动作 0.2 · 从指尖到手肘

在解压目录或项目根目录运行，需 Python 3.11+ 与 NumPy。完整测试另需 SciPy 与 pandas。动作数据沿用 0.1 的 40 条真人右手记录。原始分段、来源、筛选统计和已有动作说明位于 lib/hand_motion/。左手通过镜像得到。

```bash
python -m pip install numpy
python -m lib.hand_contact HM-008 --out slice.json
python -m lib.hand_contact HM-006 --side left --out cup.json
python -m lib.hand_contact HM-002 --fps 30 --seconds 4 --out fruit.json
```

三件道具为 70 × 7 毫米圆片、直径 76 毫米高 112 毫米的杯子和直径 64 毫米的球。每帧包括世界坐标的肩、肘、腕、五指四点、道具中心、掌心朝向与五个指腹的模拟形变量。位置用毫米，角度用度，末帧包含时间终点。JSON 提供骨架与驱动量。表皮三角网格由项目里的 C++ 渲染器按帧生成。

- 现有角色接入时，以 `lib.hand_contact.solve(shoulder, wrist, forward, upper=315, lower=265)` 求肘。upper 和 lower 是上臂和前臂长度。pole 在世界坐标中偏置肘部朝向。目标过远、过近、完全伸直或朝向不确定时会报错，调用方需调整站位。
- `place(action, fraction, center, basis, shoulder, load=0.8)` 把已校准动作放在指定位置。basis 的三列为小指侧、掌面方向、指尖方向，需正交且右手定向。左手传 side='left'，同时调整场景朝向。示例见 lib/hand_contact/__main__.py。scale 仅等比缩放手和道具，臂长另传。
- `press` 根据每个指腹到道具的间隙和 0 到 1 的负载参数给出毫米级输入。指腹局部增厚、接触面贴合与边缘外扩由 surface.h 实现。该输入是艺术控制量，无法据此推算压力或物重。肩膀和手臂动作也由几何估算。
- 示例导出使用简化的直线举放。影片用原来的厨房手腕路线、停顿和旋转，精确的 288 帧轨迹另附 kitchen.json。三个试片动作均为右手，C++ 研究模型目前只适配右手原尺寸。仍需逐项复核角色肩高、腕部转角、相邻指缝和道具尺寸。
- 复用动捕衍生数据时请保留 CREDITS.md 的作者、许可、改动说明和出处。适用许可仅覆盖动捕数据。项目脚本、角色、场景和画面沿用各自的权属。

```bash
python -m pip install scipy pandas
python -m unittest lib.hand_motion.test_hand lib.hand_contact.test_contact
```
