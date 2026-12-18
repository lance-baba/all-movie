# 你不是说不用买吗 · 720P 定稿

[手机播放](https://lance-baba.github.io/all-movie/no-need-720/) · [下载 ZIP](https://lance-baba.github.io/all-movie/no-need-720/no-need-720.zip) · [剧本与快手文案](PUBLISH.md) · [试片](../no-need/) · [编剧复盘](../../skills/motion-comedy/STORY.md#让换了立场的人听见自己的话)

竖屏 720×1280，24 fps，20 秒。沿用试片三人对白和节奏，每一帧单独计算。动作基于原时间轴的半帧步长，独立计算手指回握、柄轴、批头和螺钉。老螺丝刀完成第一颗的最后两次短拧。电批的拇指压向开关，手掌稳定机身。父子展示时腕部改为向下衔接袖口。商品效果为动画演绎。

## 复现

从库根运行 `python lib/v09/verify.py`。按 lab/kitchen 准备已验收的厨房光照缓存，导出 D 指向含 tracer.h、letters、3/volume.bin 的目录。B 为单独的可写工作目录。依赖 C++17、OpenMP、Embree 4、Python、NumPy、SciPy、Pillow、Noto CJK、FFmpeg、Playwright 和 Chromium。已包含九条配音，cast.py 仅供重新试音。进入本目录执行以下步骤。

```sh
mkdir -p "$B"
export OMP_NUM_THREADS=4 SPP=16
python sound.py
python shoot.py 0 10 12 23 37 90 147 155 185 221 300 440
# 复核后再渲染
python encode.py
python check.py
python playback.py
```

渲染通过管道直接交给 FFmpeg。复核当前交付运行 `sha256sum -c SHA256SUMS` 和 `python ../../skills/cinematic/gate.py . release`。改拍后需重新复核受影响的动作、视听和交付文件。
