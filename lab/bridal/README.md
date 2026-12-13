# 就抱一下 · 婚房试景

**《先别费劲》小场景版 0.1**　纯代码三维静帧，供确定布景与道具风格。两张图分别检查人物所在的空间和工具的工作面。

[![竖屏双镜审片](phone.jpg)](phone.jpg)

[人物与猫原图](portrait.jpg)　[手与滚筒原图](grip.jpg)　[审片记录和局限](REVIEW.md)　[制作技能](../../skills/motion-comedy/SKILL.md)

## 为什么是婚礼这天

今天穿黑西装，新郎没法照平时那样换件浅色的。拍了两下，白毛飘起来又粘回去。拿滚筒收拾干净，刚要出发，脚边响起猫铃。

“就抱一下。”

等猫跳下去，他看了一眼胸口，又伸手去拿滚筒。试景只取抱猫和滚筒接触两个时刻。正式动作用连续镜头交代粘取，不能据此推断实际粘力、除净率或衣料适用性。服装护理、宠物清洁商品都可以在作用点替换实拍。

## 婚房

[![宽景](wide.jpg)](wide.jpg)

[横移侧机位](review/suite-side.webp)　[空房原图](empty.jpg)　[梳妆柜近景](detail.jpg)

[![去掉新郎与猫并重新烘焙的空房](empty.jpg)](empty.jpg)

左侧拱窗投下格影，前景是拼接木板和花瓣。红窗花、行李箱与胸花解释出发前的处境。镜中能看到摄影机背后的窗、帘和桌面。横移时看窗格、镜面和柜子的遮挡是否一起变化。

## 衣襟

[![滚筒与衣料](contact.jpg)](contact.jpg)

[握持侧机位](review/wool-side.webp)　[手机原图](grip.jpg)

[![同一个滚筒放在柜面上](detail.jpg)](detail.jpg)

手里和柜上的滚筒共用同一份几何。切到接触特写，移除桌上副本，重新烘焙姿态。近景增加走线、扣子、纸卷层次和单根毛。手、猫和新郎刻意简化。两组静帧尚未验证连续滚动，近景衣片与远景服装还有细节差异。

## 给制作端

- [场景表](WORKSHEET.md) · [静帧锁](lock.json) · [审片依据](review/proof.json) · [同机位对照](review/) · [V08 与 V09 组合核心](../../lib/cinema/)
- [房间与表面](interior.h)控制拱窗、窗外院落、窗帘、柜体、材质和日光。[家具与反射区](decor.h)控制行李、镜前陈设、落地灯、花瓣与对面窗。
- [人物与猫](talent.h)、[工具](roller.h)、[握持插入镜头](insert.h)分开。[拍摄入口](main.cpp)的 3 和 5 是两种构图与几何，均使用组合核心的室内 3 号光照参数。两组属于同一婚房，不能充当两处独立场景入库。
- 北廊实验提供洞口、明暗与地面反光的构图参考。渲染走库内锁定的 V09 CPU 射线和 V08 三轮光传输，使用 80 × 56 × 88 网格，场景探针间距 0.112 米。未导入北廊模型、生成式底图或外部人物资产。窗上字形采用 Noto CJK。未启用动态摄影机和时域处理。
- 用同一机位检查四项开关。保留宽景原图、另摆机位的握持竖图、720 × 1280 竖裁和未调色的无损对照。手机并排图只缩放排版。
- 另存的[编排与二维动作排练](../../films/hug-motion/)仅供对照节奏、对白和动作顺序。此处没有三维成片。

### 从仓库根目录复现

Linux，G++ 支持 C++17 与 OpenMP，安装 Embree 4 的运行库和头文件、Node、Python 3、Pillow、NumPy、Noto Sans / Serif CJK Bold。目录 D 使用新空目录。先测试时只生成 D/3/test.ppm。全量复拍会刷新本目录内的审片图和技术记录。

```sh
python lib/v09/verify.py
python lib/cinema/verify.py
D="$(mktemp -d)" bash lab/bridal/run.sh test
cache="$(mktemp -d)"
D="$cache" bash lab/bridal/run.sh
python skills/motion-comedy/contact.py lab/bridal "$cache" lab/bridal/contact-probe.json
python lib/cinema/replay.py lab/bridal
python skills/motion-comedy/pair.py lab/bridal portrait.jpg grip.jpg lab/bridal/phone.jpg
python skills/cinematic/gate.py lab/bridal art
```

最后一项等待审片人明确意见，未批准时会返回 HOLD。复拍已锁版本无需改锁。新题先复制源码到独立目录，改工作表、模型、组名、机位、裁幅及打包脚本，核对改动后在新目录运行 `python lock.py`。按[写实静帧要求](../../skills/cinematic/REALISM.md)重新渲染与评审。
