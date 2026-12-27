# 研究预览 · 仅用于技术评估

[动作说明](../../lib/hand_motion/README.md) · [署名](../../lib/hand_motion/CREDITS.md) · [抽帧对照](review/cuts.jpg)

沿用已审核的晴窗厨房 3 号场景、V09 光照缓存和上一集的室内材质与景深管线。新做近景示范手、几何道具、手腕路线。没有改旧片，也没有绑定到正式人物。左手仅以局部镜像测试，三组视频都为右手。动捕试次选择和预处理见 [筛选记录](../../lib/hand_motion/research/NOTES.md)。

- 0–4 秒，拇指和食指贴住苹果片两面，先合拢后提起。食指在背面，侧视更容易判断间距。展示架使两侧有空位，不能直接替代从桌面平捡。
- 4–8 秒，握杯时先张开四指，随后锁住杯壁，放回后再撤手。调整了无名指顺序和进出路线。拇指根部过渡仍偏硬。
- 8–12 秒，球形果实落回窄底座。缩小了原来容易与小指相撞的托架。橙子是半径 32 毫米的球体近似。
- 24 fps、640 × 360、静音。先检查静帧再渲染和抽帧，对全部 288 帧做解码和简化几何检查。最深的手指与物体重叠分别约 0.35、0.06、0.01 毫米，不能推断手指之间或皮肤表面绝对无穿插。多个相邻指尖仍有少量贴合。手型、布料与真实受力有差距，暂不放行到成片。
- 软件测试记录见 review/。Chromium 模拟 390 像素宽，测试切换、跳转及播放到结尾，验证服务字节和 MP4 部分读取。未做 iPhone 真机测试、独立观众审片或正常速度人工全片签字。技术预览与正式验收分开。

在仓库根目录执行 `python -B -m unittest lib.hand_motion.test_hand`。复拍需与原厨房一致的外部光场目录 D、写入目录 B、Embree 4、OpenMP、FFmpeg。进入本目录，修改后用 `python plan.py` 更新清单，`bash render.sh` 复拍，`python -B pack.py` 打包。以静态服务托管本目录后执行 `python -B review/web.py URL` 和 `python -B review/check.py`。最后运行 `python ../../skills/cinematic/gate.py . preview`。播放测试使用系统 Chromium、Playwright 及本地服务 URL。
