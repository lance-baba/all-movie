# 《就抱一下》两次回答 · 极速版
复用 one-hug-work 晴窗客厅和角色，独立工程，无门贴。开头新增低位抱猫、露出衣毛及第一次辩解。clockTime 沿用前作时间坐标，输出比它多 12 帧，第一帧对应 -1 秒。echo.py 试配三句新对白，选用种子 127，音频保留在 audio 目录。其余台词和妻子的末镜沿用前作。

依赖与编译环境见 ../one-hug-work/README.md。另设全新 B，letters 链接 /tmp/lived/letters，stage/volume.bin 链接 /tmp/lived/3/volume.bin，D=/workspace/scratch/onehug。SPP=8，OMP_NUM_THREADS=4。bash run.sh 后复核关键帧，再 python encode.py、python check.py、python playback.py。未定稿。
