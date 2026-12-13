# 夜班之后 · AM-05.1 写实场景制作标准

[手机放映室](https://lance-baba.github.io/all-movie/atlas/) · [6 秒无声联映](https://lance-baba.github.io/all-movie/atlas/reel.webp) · [复用手册](REUSE.md) · [逐镜审片单](REVIEW.md) · [制作技能](../../skills/cinematic/SKILL.md) · [镜头表](example.json)

Studio 0.5 研发候选，面向环境推动剧情的 3–4 分钟短片。本次用三处不同布景验证同一套构件、材质、间接光和摄影流程。放映室中点主镜头可关反弹光、湿面和光束，点特写可关老化。实时页支持同一秒切机位、切单项效果并保存当前画面。需要 WebGL 2、浮点渲染目标和现代浏览器。首页只请求缩略图和选中的预览。

| 场景与实时版 | 主镜头 | 特写 | 高清原帧 |
| --- | --- | --- | --- |
| [末班站台](https://lance-baba.github.io/all-movie/atlas/rail.html) | ![站钟、窗格、钢架和倒影](review/rail-main.webp) | ![旧箱与长椅](review/rail-close.webp) | [站台逆光](https://lance-baba.github.io/all-movie/atlas/rail-1920.png) |
| [雨线以北](https://lance-baba.github.io/all-movie/atlas/fuel.html) | ![雨夜加油站](review/fuel-main.webp) | ![油泵和汽车](review/fuel-close.webp) | [雨棚与积水](https://lance-baba.github.io/all-movie/atlas/fuel-1920.png) |
| [负三层](https://lance-baba.github.io/all-movie/atlas/works.html) | ![备用照明下的设备层](review/works-main.webp) | ![光束照亮法兰和阀门](review/works-close.webp) | [阀门近景](https://lance-baba.github.io/all-movie/atlas/works-1920.png) |

## 固定什么，允许改变什么

延续 [AM-04.1 的参考画面分析与叙事标准](../studio/README.md)。[Afterlight 演示](https://x.com/dimillian/status/2131676819099361417) 用来观察光源、遮挡、材质和空间层次。项目独立编写布景和渲染逻辑，未纳入参考影片、截图或其源码。

| 环节 | 所有镜头共用 | 每个场景重新决定 |
| --- | --- | --- |
| 故事 | 观众在前 72 帧看见具体异常。每次切镜给出新证据或行动后果。静音也能读出因果 | 先写结尾和伏笔，再写开头。尽量减少解释性台词与复杂肢体动作。表演需另做接触、比例和视线验收 |
| 空间 | 米制、Y 向上、固定种子。远看轮廓，中景看用途，近景看连接和使用痕迹 | 站台有窗框、铆接钢架、站钟、时刻牌、座椅和箱子。雨棚有灯槽、泵机、软管、货架和防撞柱。设备层有电柜、线缆、法兰、阀轮和表盘 |
| 材料 | 底色、法线、粗糙度和边缘损伤分别控制。世界坐标控制接缝、重力方向和潮线 | 木边磨白，漆层脱落露出金属，螺栓下方有流痕。加油站清洁程度高于旧站台。局部湿度、渗漏源和地面分缝随现场改变 |
| 光照 | 同一套静态几何导出遮挡，保留直射阴影、两次漫反射估计、接触遮蔽与湿面镜像。空间感应在关闭雾之后仍成立 | 窗外日光、雨棚冷光与店内暖光、检修灯及手电的方向、亮度和开关分别设计。检查主视角、特写和反打 |
| 摄影 | 2∶1、24 fps、180° 快门，统一沿用镜头后期。镜头由绝对时间采样，按帧剪辑 | 视点、目标、焦距感、挡景和运动幅度由叙事决定。原帧从镜头表导出，预览片单独取样 |
| 交付 | 源文件、授权、版本锁、镜头表、原始对照和审片单一起留档。旧片留在原版本 | 先交手机可见的图和分场景 HTML。需要成片时再分段导出。正式入库前复验两处不同物理环境 |

## 使用已有片场

从此分支克隆整个仓库。播放器复用父目录的纹理、车模、镜头后期和 Three.js。常规构建使用 Python 3.10+ 标准库和现成的光照缓存。

```sh
cd lab/atlas
python film.py example.json --test
python build.py
```

打开仓库根目录下 dist/atlas 中的 rail.html、fuel.html 或 works.html。每个文件可独立离线打开。新片复制 [example.json](example.json)，保留 [profile.json](profile.json) 和 [lock.json](lock.json)。用 film.py 校验时间线和锁。新增场景、材料或灯光先按 [复用手册](REUSE.md) 创立独立版本。

- 示例为 study 类型，共 288 帧、12 秒，练习六镜剪辑。首页动图另取 6 段各 1 秒，每秒 10 帧。实时页每条机位轨迹为 6 秒。三者用途不同。
- 每镜登记独立 id、场景、主镜头或特写或反打、源起点 in、长度 frames、事件 beat 和连续性 continuity。short 类型限定 4,320 至 5,760 帧。默认先在第 0–71 帧内声明一次钩子，吸引力由观众审片判断。
- 校验器拒绝时间越界、镜内擅加参数、钩子太迟、重复编号、非法机位、锁不符和短片长度不合要求。切镜前后的快门采样始终位于当前镜头范围内。复用三套布景不自动产生新的事件或动作。
- 实时页桌面 960 × 480，窄屏 720 × 360。三张 1920 × 960 原帧取自示例第 0、121、266 帧，分别用两个时间样本合成。没有渲染整部短片。逐帧输出保留采样时间、浏览器、锁和 PNG 摘要。

## 光照与物理检查

[烘焙器](bake.py) 从 [同一布景](sets.js) 导出三角网格。在每个体积的 18 × 9 × 30 个位置各发出 192 条分层方向射线。命中后计算带遮挡的直接光和一条余弦分布的次级路径，按六个有符号轴存储。地面参与和其余路径各存一组系数。运行时插值后按法线混合。每景缓存约 171 KiB。

| 布景 | 构件实例数 | 烘焙三角形 | 反照率降至 8% | 基准 | 解除光源遮挡 | 二次贡献 | 缓存平均误差 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 站台 | 6,574 | 183,416 | 0.054570 | 0.074492 | 0.285490 | 0.005825 | 0.000424 |
| 雨棚 | 1,038 | 14,564 | 0.016527 | 0.028168 | 0.044780 | 0.001638 | 0.000206 |
| 设备层 | 2,235 | 82,436 | 0.009652 | 0.014296 | 0.069047 | 0.001741 | 0.000178 |

表中光照量是静态网格、方向和 RGB 通道的均值，不代表屏幕亮度或真实照度单位。只降低地面反照率，或只取消从命中点到主光和局部灯的遮挡，分别重新追踪。三景结果方向符合预期，原配置重烘焙均复现了缓存字节。缓存误差比较降低反照率后的插值前系数与未量化参考。[光线实测](review/ray-check.json) · [程序采样与独立数值插值比较](review/sampler.json)

1. 每景在同一位置放置向下的虚拟灰卡和不接收反弹的参考带，独立渲染，保持生产光场不变。对比开、关、复采、暗地面开和暗地面关。读取后期前的线性值和画面固定区域。至少一通道下降 0.005，接收区开关及干预前后响应差均值至少 3 个 8 位色阶，参考区漂移不超过 0.6。分别给暗地面帧、复采帧整体加 14 的两个反例应被拒绝。
2. 另在每景 480 × 240 的特写中心做同样五次测量。只读间接光通道，不放灰卡。记录线性值、机位和可测响应，检查至少两处随地面变化且复采稳定。[特写中心证据](review/receivers.json)。
3. 校验 [9 条相机路径](review/paths.json)，每条含起终点共 145 个姿态，每个姿态测六个方向和 45 条视野射线。另用 [车辆外壳](review/vehicle.json) 的 172,832 个三角形单独测三条机位，四轮最大离地差 1.4 mm，两侧加油岛底座横向余量至少约 0.66 m。仅覆盖当前静态姿态和采样网格。

## 验收与复查

- [逐项报告](review/results.json) 覆盖三景各 27 张 960 × 480 原图。包含五种校准状态、主镜头、特写、反打、15 项开关、定时复采、起点、终点和相邻时刻。对照时间固定在 2.64 秒。老化和倒角看特写，其余看主镜头。手电在设备层关闭，其他两处打开。验证程序读取原始 PNG，页面 WebP 只用于观感。
- 单项覆盖要求画面绝对平均差大于 0.0005 个 8 位色阶，且超过同帧复采差的三倍。阈值只用于本机判断程序是否产生响应，无法衡量观感。15 项中有 14 项在三处都可测。设备层的阀门特写切换圆角箱体时差值为零，倒角只计入站台和雨棚。零响应保留在报告内。微粒和附属陈设在部分画面的影响很小。
- [独立进程复采](review/crossrun.json) 比对站台两次采集的 PNG 和像素差。27 张文件的 SHA-256 全部一致。首轮记录脚本在保存 PNG 后写汇总失败，修复后重新运行，首轮仅作为交叉检查。改变 GPU、系统字体或浏览器后应重新测噪声。
- [静帧盲看](https://lance-baba.github.io/all-movie/atlas/compare.html) 把反弹光、湿面、光束和老化分成三景共 12 组。同机位随机换序，均可选看不出。记录在浏览器内存中，刷新前可选择复制。它比较同版本开关，无法给出 0.4 与 0.5 的偏好。独立审片人还要按 [审片表](REVIEW.md) 评估正常速度的镜头。
- [站台数据](review/rail.json) · [雨棚数据](review/fuel.json) · [设备层数据](review/works.json) · [站台原始 PNG 包](https://lance-baba.github.io/all-movie/atlas/rail-proof.zip) · [雨棚原始 PNG 包](https://lance-baba.github.io/all-movie/atlas/fuel-proof.zip) · [设备层原始 PNG 包](https://lance-baba.github.io/all-movie/atlas/works-proof.zip)。

### 完整复现

本次环境为 Python 3.12、Node 24、Chromium 156 和 Playwright。浏览器路径见 shoot.py。相关包版本见 [requirements.txt](requirements.txt)。建议在隔离环境安装。使用原缓存时无需重写任何受锁文件。check_rays.py 会独立重算验证。仅在新的制作副本修改结构后运行 bake.py 生成新缓存。

```sh
python -m pip install -r requirements.txt
python build.py
python film.py example.json --test
python check_rays.py
python continuity.py
python vehicle_test.py
python audit.py
python proof.py
python receivers.py
python match.py
python motion.py
python phone.py
python film.py example.json --start 0 --count 1 --width 1920 --samples 2
python film.py example.json --start 121 --count 1 --width 1920 --samples 2
python film.py example.json --start 266 --count 1 --width 1920 --samples 2
python release.py
python gallery_test.py
```

跨进程复验时，在仓库之外保存第一次采集的 proof 目录，再执行 `python audit.py rail` 和 `python match.py --previous 第一次的proof目录`。在干净的输出目录运行。release.py 汇总校验，生成 dist/atlas/site 和 dist/atlas/review。它不会发布或改写已提交证据。审片和应用到其他片场的结论写入新项目自己的记录。

### 适用边界

- 站台逆光和阀门近景最能检查材质层次。雨棚的远楼窗格、便利店货架重复感较强。自然破损仍以材料响应为主，大面积断裂、破洞和独有道具要按镜头单独建模。没有依据宣称达到参考作品的完整写实程度。
- 烘焙用静态代理网格，忽略玻璃、发光件、车身和最大边长小于 8.4 厘米的零件。圆角箱体用直角代理。局部灯采用近似辐射分布，间接光不随手电、灯光闪动或车辆实时重烘焙。探针插值可能在薄墙两边漏光。反射、湿度、空气光束、接触遮蔽和水波均为近似，无法描述复杂多层反射或流体冲击。
- 车身只验证了雨棚下的静态位置，当前捕获一次环境反射。移动车辆使用 [0.4 的道路版本](../studio/README.md)。未经两处验证的资产保留试用状态。
- 已做 Chromium 触控视口交互和离线功能复查。真实手机的持续帧率、温升、Safari 兼容性、独立盲评、长时剪辑和声音仍待验收。本候选保留在实验分支，主库和旧片不变。

## 素材与许可

- 四组 [Poly Haven CC0 纹理](https://polyhaven.com/license)，由 Amal Kumar 和 Rob Tuytel 制作。使用重组后的底色、法线和粗糙度。[原始地址与摘要](../studio/maps/sources.json) · [资产和作者清单](../studio/README.md)。
- [Car Concept](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/CarConcept)，Eric Chadwick，© 2024 Darmstadt Graphics Group GmbH，[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。提取车体外壳、修正前轮、重做着色。雨棚渲染和联映含此模型。[转换说明](../rain/README.md)。
- [Three.js MIT](../../vendor/LICENSE.txt)。上游作者不为本项目背书。
