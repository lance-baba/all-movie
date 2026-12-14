# All Movie · V9.5.1 动作组件库

新 cinema-08-09 影片在 release、library 前还会执行 [逐镜复核](../v10rc/README.md)，核对静帧签核、试拍、风险帧、原速粗剪和批量素材。check 只复核动作回收。旧版静帧校验台可用于练习。新场景按[三场景工程](../../lab/triad/)准备完整证据。

[手机试动作](https://lance-baba.github.io/all-movie/actions-951/) · [动作源码](motion.mjs) · [数值验证与逐条预览](report.json) · [回收表](WORKSHEET.md) · [V9.5 原流程](../v95/) · [发布快照](https://github.com/lance-baba/all-movie/tree/cinematic-v09.5.1/lib/actions)

2026-12-14 发布工具、接口与验收流程。首批 8 组均为候选，0 组取得跨布景原速签核。每次选镜先从仓库根执行 `python lib/actions/archive.py list`。只把 APPROVED 作为正式组件。CANDIDATE 可用于试拍，仍须在片中验证。单片交付和动作正式入库分别判断。原片、V09 渲染器、V08 光场和 V9.5 锁不改。

## 先看动作，再挑对应的控制点

预览用同一份运动代码驱动几何试件。点暂停、拖到接触帧，换道具保持进度。支持原速、四分之一速与单项链接。页面是技术检查工具，灯光和几何不代表电影画质。

|组件及预览|基准 / 替换 A / 替换 B|输出节点与复核重点|
|---|---|---|
|[pickup 抓取](https://lance-baba.github.io/all-movie/actions-951/#pickup/0)|搪瓷杯 / 手机 / 木盒|body 底心，left、right 夹具内侧，wrist 横梁中心。1.32 秒夹稳，1.55 秒才能提起。夹具未覆盖手指、视线、重心和真人表演。|
|[door 开门](https://lance-baba.github.io/all-movie/actions-951/#door/0)|木门 / 右铰柜门 / 舱门|body 铰链下端，lever 把轴，wrist 握点。检查左右铰、先压把再开门。铜球为目标点，实际手腕要另算朝向与可达范围。|
|[shake 震动](https://lance-baba.github.io/all-movie/actions-951/#shake/0)|搪瓷杯 / 茶罐 / 手机|body 底心保持接地。[青岭站](../../lab/qingling/motion.inc) S03 的双频曲线，原幅度很小，2.48 秒后新增收尾。|
|[tick 跳动](https://lance-baba.github.io/all-movie/actions-951/#tick/0)|站钟 / 压力表 / 仪表盘|needle 轴心，局部 +Y 指向零刻度。[青岭站](../../lab/qingling/actions.inc) S06 的两次脉冲，角度可调。|
|[slide 滑落](https://lance-baba.github.io/all-movie/actions-951/#slide/0)|手机 / 木盒 / 电池|body 底心。假设导向托架保持水平至尾缘离台，落差 0.44145 米，落地后制动。自由翻滚需单独设计。|
|[tip 倾倒](https://lance-baba.github.io/all-movie/actions-951/#tip/0)|茶罐 / 木盒 / 玻璃瓶|body 底心，右下缘为支点，检查触地和两次衰减。适用平底、侧面不超出底部的轮廓。|
|[sway 风摆](https://lance-baba.github.io/all-movie/actions-951/#sway/0)|枝条 / 帘布 / 长旗|bone0 到 bone7 为各节起点，枝条向上，其余下垂。检查根部与段长。未求解布料自碰撞。|
|[reveal 遮挡](https://lance-baba.github.io/all-movie/actions-951/#reveal/0)|立柱 / 厢车 / 隔墙|body 前景底心，target 后景中心。正交构图练习，实拍机位要重算视差和遮挡。|

S03、S06 可追溯至[青岭站审片](../../lab/qingling/REVIEW.md)。其他六组是新设计的运动试件。单一测试台上的三种道具不构成两个独立场景。全套使用程序化几何和本库 [Three.js r170](../../vendor/LICENSE.txt)。

## 镜头调用

ES 模块无渲染依赖。米、秒、Y 向上。传入局部时间，即主时间线减动作起点。每次采样互相独立，可倒放和跳帧。先为道具建立局部原点并换算比例。形状类别必须与组件兼容。新异形道具需校准自己的锚点和碰撞范围。

```js
import {library,sample} from './lib/actions/motion.mjs'
const rig = {...library.pickup.props[2], w:0.14, h:0.09, d:0.10}
const pose = sample('pickup',rig,1.8,{origin:[2,0.92,-1],speed:1})
const [x,y,z,yaw,pitch,roll] = pose.nodes.body
// Three.js 用 position.set(x,y,z) 和 rotation.set(pitch,yaw,roll,'YXZ')
```

每个节点给出动作坐标系中的绝对变换，平移已含 origin。弧度，顺序 YXZ。所有节点平级，避免父节点又带动一次。变速会改变物理时间，带重力的镜头在正常速度复核。参数、分段时刻、接触点说明分别见 library 的 props、events、contact。

原生管线可按节点烘焙。以下导出木盒底心和两侧夹点。选项文件可省略。同一镜的各轨使用相同配置。

```bash
echo '{"params":{"w":0.14,"h":0.09,"d":0.10},"origin":[2,0.92,-1],"speed":1}' > /tmp/rig951.json
for node in body left right wrist
do
  node lib/actions/bake.mjs pickup 2 "$node" 120 /tmp/rig951.json > "/tmp/$node.csv"
done
```

C++17 引入 [track.h](track.h)，加载一次 `motion951::Track body("/tmp/body.csv");`，按曝光时刻计算 `body.at(t).apply(localVertex)`。使用带 x、y、z 和三参数构造器的点类型。曲线在键间线性插值，超出区间保持端点。用原始局部顶点重算，包括阴影和反射的几何。高速接触要提高采样率，检查帧间漂移。运行时保留组件版本、导出配置和轨道。原生适配层已编译测试，尚未渲染新的正片镜头。

## 每部新片都要回收

1. 查目录，确定使用的稳定版本、候选和本片新动作。纯代码布景入口为 `python lib/actions/archive.py new lab/pier-01 雨后码头`，自动附加工作表。其余锁版、静帧、原速制作按 [V9.5](../v95/README.md)。旧工程保留原工作流。
2. 在有 cuts 的**动态工程**执行 `python lib/actions/archive.py begin films/pier`。混合片用 `python lib/actions/archive.py begin films/pier edit.json`，文件位于片内，含有序 shots 数组。生成 actions.json，镜头从 0 编号。剪辑表变化后新建修订版，逐镜对齐，保留旧记录。
3. 每个镜头的 actions 数组按动作填一项。passed 表示本片做对，必须留包。reused 引用已有正式版本，改变动作逻辑或有新的成功适配时另存新 ID。failed 记退回原因。无动作的镜头填 reason。逐条核对镜头表，程序无法识别漏报或把成功动作误填成空镜。
4. 原速核对后运行 `python lib/actions/archive.py wrap films/pier`，将所有 passed 包复制到 lib/actions/candidates/动作ID，附片名、镜号、剪辑表摘要、文件哈希和验收意见。保留片内 actions.json、actions.lock.json、action-takes 和候选包，一起提交。相同记录可重复检查，修改请升级 ID。
5. 混合片用 `python lib/actions/archive.py check films/pier` 检查收片，其余影片验收照常。纯代码动态工程用 `python lib/actions/archive.py release films/pier` 放行影片，`python lib/actions/archive.py library films/pier` 验证影片的跨场景技术。两个命令先查收片，再调用原 V9.5 同名阶段。直接调用老入口只执行原检查。

示例镜头项

```json
{"shot":0,"reason":"","actions":[{"id":"pier-lift-v1","status":"passed","note":"S01 01.32 左右夹点贴合，01.55 起升，原速无提前移动"}]}
```

在 films/pier/action-takes/pier-lift-v1 放下列 take.json、源码及预览。文件名限同目录，列全依赖，预览用可运行的 HTML 或动态 MP4。只提交有权公开的素材。手工从干净目录复播，检查相对路径和授权。

```json
{
  "title":"夹起木盒",
  "sources":["lift.mjs","rig.json"],
  "run":"在包目录运行 python -m http.server 并访问 preview.html",
  "params":{"width":0.14,"height":0.09,"depth":0.10},
  "contacts":"底心为原点，夹面在 X 正负 0.07 米",
  "curve":"0.94 开始闭合，1.32 锁定，1.55 到 2.48 五次缓动抬升",
  "preview":"preview.html",
  "note":"记录时间码、审片人、通过依据和适用限制"
}
```

## 正式入库另行验收

- `python lib/actions/archive.py prepare pier-lift-v1` 生成 evidence/pier-lift-v1/cases.json，绑定候选版本。内置组件可用表中英文 ID。保留源版本，跨场景测试只能换道具、锚点和场景参数。若须改核心逻辑，回到候选另建修订版。
- 按原道具、替换 A、替换 B 填三条。同一包覆盖至少两套独立布景。prop 为道具名，geometry 指局部轴向统一的道具顶点 JSON 数组，每行 [x,y,z]。scene 为布景 ID，mesh 指剔除道具、材质、相机和时间信息的静态布景几何导出。preview 指可解码的 MP4。路径相对本次证据目录。params 保存实参。保留同机位开关对照和对应工程的审片依据。
- 每条由审片人按 1× 完整看，检查视线先行、接近、接触、发力、保持、释放与余动。contact 写时间码和接触偏差，feedback 写画面位置、自然度、修复与复验意见，reviewer 记审片人，speed 填 1，仅实际通过填 passed 为 true。
- `python lib/actions/archive.py review pier-lift-v1` 复核并输出摘要。几何检查忽略点序、平移和统一缩放，视频检查解码后的缩略灰度序列。仍需人工排除换拓扑、换机位伪装复拍，核实代码版本、场景独立性和真实观感。
- 获得针对该批证据的明确入库批准后，人工写同目录 approval.json，包含 digest、reviewer、feedback 和布尔值 approved。执行 `python lib/actions/archive.py admit pier-lift-v1` 才写入 approved/pier-lift-v1.json。保留候选源和证据。list 和正式引用会重新核查，证据变化需重新审片。记录依赖真实人工意见，工具不签名、也不自动批准。

## 发布复验

```bash
python lib/v95/movie.py verify
node lib/actions/verify.mjs
python lib/actions/check_track.py
python lib/actions/check_player.py
python lib/actions/test_archive.py
python lib/actions/archive.py list
```

本轮通过 V9.5 原检查、24 条轨道共 7,800 个时间点的 120 Hz 数值测试及平移、倍速复测。C++ 对照青岭站原公式前 2.4 秒共 289 个时刻。Chromium 375 × 810 模拟窗口检查 24 组切换、暂停、拖动、重播和慢放。未做手机真机、真人表演或跨场景正片签核。四组临时档案测试覆盖正常入库、复制道具、重复视频、同布景、缺漏记录、错误速度和签核后漂移。临时测试不写生产目录。

复验环境为 Python 3.12、Node 24、g++、FFmpeg、Playwright、Chromium 和 Pillow。数值测试对比 [report.json](report.json)，变更后用 `node lib/actions/verify.mjs --report` 输出新记录并人工核对差异。运行 `python lib/actions/site.py /tmp/actions951-site` 可在新目录构建独立预览页，用静态 HTTP 服务打开。
