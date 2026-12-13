# 《就抱一下》动作排练 · 旧画风

当前美术方向见[婚房三维试景](../../lab/bridal/)。这里仅供编排动作、配音与剪辑，二维角色和房间不作为成片美术基准。

[编排](编排.md) · [分镜](sheet.jpg) · [两段动作循环](action.gif) · [低码率动作排练](mobile.mp4) · [高清动作排练](hug.mp4) · [技术检测](review.json)

纯代码 Canvas 逐帧绘制。全长 26 秒，前 1.5 秒为片名。[时间表](story.json)以正片开头为零点。[动作测试](test.js)包含回到同一时刻时像素复现、锁机位后主体仍有变化、起落位置和滚角检查。衣毛拾取为故事模型。最后的猫爪形毛印是喜剧夸张，写实版可改为自然毛簇。没有真人或商品实测。

在此目录使用 Node、npm、Python 3、NumPy、SciPy、Pillow、Noto CJK 和带 libx264 的 FFmpeg。执行 `npm install` 后运行 `bash make.sh check` 复核，或 `bash make.sh build` 重新制作。声音包括程序编写的配乐与拟音，五句临时对白为本地 sherpa-onnx 的 vits-zh-hf-fanchen-C 合成音，随附 WAV 可直接重混。商业发布前需核验声音授权或换成授权录音。未完成独立观众视听验收。
