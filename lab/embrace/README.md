# 就抱一下 · 抬头这一眼

**《先别费劲》角色试镜 0.2**　[抱猫竖图](bond.jpg) · [同机位新旧对比](compare.jpg) · [商品操作](grip.jpg) · [两张手机缩图](phone.jpg)

刚把礼服上的白毛清干净，铃铛响了。他低头，猫也抬起了头。

[![新郎低头看向伏在双臂上的猫](medium.jpg)](bond.jpg)

## 同一间房，同一个机位

左边是原版，右边是新版。拱窗、柜子、礼服主色、滚筒和晨光方向沿用上一轮。主机位、焦距、9:16 裁幅相同，角色和受其影响的光场重新生成。原版单独保留。

[![左右对照](compare.jpg)](compare.jpg)

[全身竖图](portrait.jpg) · [宽景原图](wide.jpg) · [横移复核](review/suite-side.webp) · [上一版](../bridal/)

新郎换用成年人的头身比例和面部网格，表情由眼睑、面颊、下颌和嘴角控制。衬衣和礼服随肩腰收放。双臂一高一低，托住猫的胸腹和后躯，前爪搭在手臂上，尾巴顺着袖口垂下。镜头里的笑意来自他明明穿着黑礼服，还是忍不住抱起了猫。

## 工具还在故事里

[![抱猫和握滚筒的手机缩图](phone.jpg)](phone.jpg)

[滚筒接触特写](contact.jpg) · [握持侧面](review/wool-side.webp)

同一个人、同一件西装、一只戴婚戒的手。滚筒沿用原模型，握持镜头重新按柄径排手指，袖口连到手腕。画面里的毛是三维示意，未做真实商品性能测试。图像供静帧美术审片，动作和声音尚未进入这一版。

## 制作资料

[制作技能 0.2](../../skills/motion-comedy/SKILL.md) · [工作表](WORKSHEET.md) · [复核记录](REVIEW.md) · [锁定文件](lock.json) · [技术证据](review/proof.json)

|用途|源码|
|---|---|
|婚房与道具|[房间](interior.h)、[陈设](decor.h)、[滚筒](roller.h)|
|新郎|[表情参数](cast.mjs)、[网格细分](mesh.py)、[头发与姿态](face.h)、[礼服](tailoring.h)|
|相互作用|[猫的骨架轮廓与毛束](cat.h)、[抱姿](hands.h)、[握柄](insert.h)|
|镜头|[机位](main.cpp)、[复拍](shoot.py)、[竖幅与并排对比](pack.py)|

### 复现

在完整仓库根目录执行。稀疏检出时同时保留 lab/bridal、lab/daylight、lab/embrace、films/one-minute/identity、films/daylight09、skills/cinematic、skills/motion-comedy 和 lib 中的 V08/V09 相关目录。环境使用 Linux、G++ 及 OpenMP、Embree 4 头文件和运行库、Node 24、Python 3、NumPy、Pillow、Noto CJK Bold。Node 使用仓库自带的 Three.js 模块，无需另装 npm 包。

```sh
python lib/v09/verify.py
python lib/cinema/verify.py
D="$(mktemp -d)" bash lab/embrace/run.sh test
cache="$(mktemp -d)"
D="$cache" bash lab/embrace/run.sh
python lib/cinema/replay.py lab/embrace
python skills/cinematic/gate.py lab/embrace art
```

试机只写临时目录的 3/test.ppm。全量拍摄会刷新本版的图片、控制组、接触验证及审片证据，另存独立空白缓存。最后一项需要绑定本版图像的审片意见，缺少意见时会返回 HOLD。

### 资产与许可

- 人物头部和面部表情使用本仓库[《等一分钟》](../../films/one-minute/NOTICE.md)收录的 Microsoft Rocketbox [Male Adult 07](../../films/one-minute/identity/assets/Male_Adult_07_facial.fbx) 及 [m013 头部颜色纹理](../../films/one-minute/identity/assets/m013_head_color.jpg)。版权归 Microsoft 所有，使用 [MIT 许可](../../films/one-minute/identity/assets/LICENSE-Rocketbox.txt)。导入后仅取头部蒙皮网格，应用表情系数、曲面细分、颜色采样、转头与发丝生成。没有使用该片的角色参考照片、对白或背景。
- 使用 [Three.js](../../films/one-minute/identity/three-LICENSE)、随附 FBXLoader 和 [fflate](../../films/one-minute/identity/libs/LICENSE-fflate.txt) 解析 FBX。许可证和依赖保留在原路径，所用模型、纹理和代码均按摘要锁定。
- 猫、服装、手部和工具由代码构造，窗花使用 Noto CJK 字形。房间使用仓库 [V08/V09 核心](../../lib/cinema/)。两种拍摄状态属于同一房间。
