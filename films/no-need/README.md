# 你不是说不用买吗 · 三维动态试片
[播放页](https://lance-baba.github.io/all-movie/no-need/) · [下载](https://lance-baba.github.io/all-movie/no-need/no-need.zip) · [剧本与配文](PUBLISH.md)

本轮测试前后同一句话能否让人联想到家里的两代人。20 秒，270×480，12 fps，8 次窗光采样。使用项目厨房、原人物和电批、手动螺丝刀及挂钩板的程序几何。无实测功效声明。

复现需使用已验收 lab/kitchen 的构建缓存，D 指向含 letters、tracer.h、3/volume.bin 的目录，B 为新建的独立临时目录。依赖与 films/tile-clean 相同。保留九句原始合成音频，cast.py 为可选试音，QWEN_DIR 指向 Qwen3-TTS-12Hz-1.7B-CustomVoice。

从仓库根运行 python lib/v09/verify.py，转入本目录执行以下命令。
```sh
export OMP_NUM_THREADS=4 SPP=8
python sound.py
python shoot.py 3 18 32 46 76 94 108 150 224
# 看过试拍后
python shoot.py
python encode.py
python check.py
python playback.py
python ../../skills/cinematic/gate.py . preview
```
