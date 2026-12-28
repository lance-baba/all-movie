# 就抱一下 · 对白修订版
[试片](film.mp4) · [逐句复核](WORKSHEET.md)

复用 one-hug-loop 的场景、人物和对白。在旧第 78 至 95 帧的位置保留 6 帧衣襟结果，后段提前 1 秒。配音 4 取原 4.wav 从 1.24 秒到结尾的独立一句，取样率不变。去掉原句 1。其余合成对白的来源和参数见相邻 one-hug-loop 工程。

B 设为独立工作目录，letters 与 stage/volume.bin 使用晴窗客厅精修 /tmp/lived/letters 和 /tmp/lived/3/volume.bin，D=/workspace/scratch/onehug。SPP=8，OMP_NUM_THREADS=4，CPLUS_INCLUDE_PATH=/tmp/headers/usr/include。bash run.sh 后审查动作，再 python encode.py、python check.py 和 python playback.py。镜头表使用输出帧，前 84 帧内部沿用上一版从负一秒开始的动作时钟。
