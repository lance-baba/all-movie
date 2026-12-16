# 就擦这一块 · 晴窗厨房动态试镜
D 指向精修厨房构建目录，包含 tracer.h、letters 和 3/volume.bin。B 为独立输出目录。使用已有音源（第二版跳过旧的 3.wav），安装 numpy、scipy、Pillow、Noto CJK、FFmpeg、Embree 4 及 OpenMP。
先运行 python sound.py 和 python plan.py，再运行 python shoot.py、python encode.py、python check.py。可向 shoot.py 传入以空格分开的帧号补拍。check.py 只检查媒体，网页播放和人工审片单独进行。
