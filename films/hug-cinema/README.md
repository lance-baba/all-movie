# 就抱一下

**先别费劲 · 26 秒竖屏动态试片**

[▶ 播放全片](https://lance-baba.github.io/all-movie/hug/)　[手机 MP4](https://lance-baba.github.io/all-movie/hug/mobile.mp4)　[720 × 1280 MP4](https://lance-baba.github.io/all-movie/hug/hug.mp4)　[动作动图](motion.gif)　[全片抽帧](sheet.jpg)

[![播放《就抱一下》](cover.jpg)](https://lance-baba.github.io/all-movie/hug/)

“换件浅色的呗。”
“今天……我结婚啊！”

新郎好不容易把黑礼服收拾干净。临出门，脚边传来一声猫叫。

点封面进入播放页，默认播放手机版，可切换高清。内置浏览器无法播放时，用 Safari 打开上方的手机 MP4。动图只截取两个片段，完整节奏和普通话对白在 MP4 里。

## 这次拍了什么

- [0.2 婚房试景](../../lab/embrace/)里的窗光、礼服、白猫和滚筒都保留。新郎换为原创日系青年面部，发束、眉眼、嘴和下颌由代码生成，头部转动时跟随视角变化。角色不对应现有动漫人物。
- 空手拂过，白毛重新落到衣襟。滚筒贴近后由下向上滚过，纸卷上留下毛。猫抬头，新郎心软。最后的爪印是喜剧夸张。情景模拟不证明粘性、清理效率或面料适配性。
- 1.5 秒片名后直接入戏，正片上方不放说明。沿用[动作排练的对白与拟音](../hug-motion/)，音乐、摩擦、脚步、铃声等在本地合成。五句普通话为合成试听音，商业使用前需核验授权或换用授权录音。

## 制作与复查

[编排](WORKSHEET.md) · [面部](portrait.cpp) · [角色与道具动作](action.cpp) · [机位](camera.cpp) · [逐帧渲染](resolve.cpp) · [景深与字幕](finish.py) · [复核](REVIEW.md) · [技能 0.3](../../skills/motion-comedy/SKILL.md)

从仓库根目录运行。需要支持符号链接的 Linux 环境，以及[静帧依赖](../../lab/embrace/README.md)、SciPy、带 x264 和 AAC 的 FFmpeg、ffprobe、ffplay。运行会更新此目录下的交付文件、审片记录和排练版的临时混音。预留约 2 GB 临时空间。

```sh
python lib/v09/verify.py
python lib/cinema/verify.py
D="$(mktemp -d)" bash films/hug-cinema/run.sh
python skills/cinematic/gate.py films/hug-cinema preview
```

沿用仓库锁定的 V08 光场与 V09 光照、表面、反射和色调函数。人物从空房中独立运动，环境反弹光由空房烘焙，人物和道具逐帧构建三维几何、直射遮挡和深度。编码前再做轻量时空降噪。保留前版头文件以复查布景，运行时调用 youth() 替代原人脸，不在画面中使用 FBX 人脸。原版依赖和许可见[资产说明](../../lab/embrace/README.md)。脸部独立创作，未采用生成式图片或照片变形。

每帧以 450 × 800 采样再输出 720 × 1280，景深来自射线深度，前后两帧只在同镜且局部差异小时参与降噪。当前版本采用固定间接光，未逐帧解算毛发碰撞、衣料形变与体积雾。与上一轮静帧相比，袖口和白毛边缘可能有轻微闪动。
