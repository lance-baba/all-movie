# 借个光
[六张关键帧和声音样带](https://lance-baba.github.io/all-movie/find-light/) · [镜头编排](WORKSHEET.md) · [平台文案草案](PUBLISH.md)

使用晴窗精修版原场景、着色器和光场。以符号链接引用原场景头文件，公用物件按仓库相对路径引用。新增音箱、手机、手部和附加手电直射光。手电在首两镜用首个可见交点、光锥、射线遮挡和距离衰减计算，未烘焙到静态家具。升起手时切至灯珠反打。显示界面和设备为虚构演绎。

在本目录使用独立缓存，依赖原晴窗制作环境、ImageMagick、FFmpeg、Noto CJK 和 SciPy。运行 python plan.py 核对布景并锁定工程。D=$(mktemp -d) python shoot.py stills 复拍六个固定机位。已批准且 plan 通过后才可用 preview 参数。声音来自 Qwen3-TTS-12Hz-1.7B-CustomVoice 合成试听与原创程序拟音。保留原录音，sound.py 生成无对白轨和混音，另用 FFmpeg 处理至目标 −16 LUFS。商业发布前核实模型及音源许可。

当前提交为静态分镜与声音试听。未发布到短视频平台。
