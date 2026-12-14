# 最后一班轮渡 · 声音与开拍准备

[五处静帧工程](../../lab/ferry/)　[14 镜时间线](timeline.json)　[逐镜工作表](../../lab/ferry/WORKSHEET.md)

状态为开拍前。下一步需要新静帧艺术意见与本批静帧证明绑定。未签署开拍、动作入库或影片放行。没有用静帧推拉替代运动。actions.json 绑定剪接表，动作结果等实拍后再填写。

## 原创临时音轨

使用 Python、NumPy、SciPy、FFmpeg。在本目录运行下面的命令。预览为独立的声音文件。成片仍需按切点校准距离、混响和响度。

```bash
set -eu
d=$(mktemp -d)
python cues.py > "$d"/timeline.json
cmp timeline.json "$d"/timeline.json
python sound.py "$d"/mix.wav
ffmpeg -v error -i "$d"/mix.wav -c:a aac -b:a 144k -movflags +faststart "$d"/sound.m4a
ffmpeg -nostats -hide_banner -i "$d"/sound.m4a -af ebur128=peak=true -f null - 2>&1 | tail -15
python check_truck.py
```

柴油机、钢板撞击、船笛、雨、警铃和弦乐均由程序生成。静帧版页面使用原始声轨的 48 kHz 立体声 AAC 编码。预混长度 60 秒，综合响度 −15.5 LUFS，真峰值 −2.2 dBFS。还没有对画面做原速签核。

## 动作复用的实际范围

[预检](check_truck.py)用候选的后轴积分、转向和四轮滚动公式，重新指定轴距、轮距、轮径、接缝位置、减速区间和曲率。没有直接套用轿跑的驾驶轨迹。用轴心越过同一条平地横缝的时刻校验声轨 26.10 秒、27.38 秒的两次撞击。[实测](truck-preflight.json)只验证数学关系。没有在真实坡道验证轮胎网格、悬挂、挡泥板避让、驾驶动作或镜头连续性。不能据此将组件标为已入库。

正式试拍还需调度渡轮与栈桥的相对运动、空载光场、船尾遮挡、驾驶员与码头工动作、天气和雨刷。镜头编号从零开始。尤其要验清手势、钢板与轮胎、车身刹停、岸边追赶、铜牌移焦。不得以本目录的时间表冒充试拍证据。

## 船板检查

第一版按下层舷墙位置统一安装铆钉，没有考虑上层船舱的退进。二次放大审查发现船尾左侧悬空。现在按三段实际板面设置，并由主工程的 probe 在每一枚铆钉轴线旁偏移 20 毫米向里发射检测射线。测量点必须命中实体船板，允许误差 1 毫米。它验证局部安装坐标，不对整艘船作物理保证。

在仓库根运行 `python films/ferry/test_plates.py /本次完整构建目录`。程序在临时目录单独编译错误的共面版本，不改原文件。[本次结果](plate-check.json)中两处都拦下了旧错误，正确版本在两个背景中各核对 168 处。两处用的是同一艘船。
