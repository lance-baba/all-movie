# 先别费劲 · 找到了

[手机播放页](https://lance-baba.github.io/all-movie/key-echo-action/) · [高清 MP4](https://lance-baba.github.io/all-movie/key-echo-action/film.mp4) · [省流 MP4](https://lance-baba.github.io/all-movie/key-echo-action/phone.mp4) · [剧本与发布文案](PUBLISH.md) · [技术与画面复核](REVIEW.md)

![封面](cover.jpg)

## 版本

本次修订保留[原晴窗版](https://lance-baba.github.io/all-movie/key-echo-720/)。手从坐垫前边伸入，靠枕抬起后再扫过坐垫。横移时先移一脚再跟另一脚，站定听铃。取出钥匙时用肩腕位置反推肘部，手腕翻转，挂件独立下垂。

保留[上版](../key-echo-final/)的 15 秒对白、拟音与七镜节奏，换到[晴窗客厅](../../lab/sunroom-detail/)。掀起沙发上的黄色靠枕，女主改穿米色绞花针织衫，男主夹克的斜插袋随手腕进出张合。口袋和手指采用程序化遮挡，未做完整布料动力学模拟。

影院引擎直接渲染 720 × 1280，24 fps，360 帧。网页还提供 540 × 960 省流版。两版均含中文字幕，无片头大字。未向短视频平台投放。

[第一版](https://lance-baba.github.io/all-movie/key-echo/) · [第二版](https://lance-baba.github.io/all-movie/key-echo-v2/) · [第三版](https://lance-baba.github.io/all-movie/key-echo-v3/) · [编剧思路](../../skills/motion-comedy/STORY.md#让商品参与反转)

## 复拍

保留仓库相对路径与符号链接，使用 lab/embrace 的 Embree 4、Node、G++、OpenMP、Python 环境，另需 SciPy、NumPy、Pillow、Noto CJK、FFmpeg 和 libx264。使用独立临时目录。已有的同版 tracer.h、letters、3/volume.bin 也可放入缓存，shoot.py 会验证摘要。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd films/key-echo-720
export D=$(mktemp -d)
bash run.sh
```

计划、代码或音源变更后需重新执行 python plan.py 并重新审片。audio 内保存原始配音，talk.py 与 ending.py 仅作选角记录，重渲无需运行。五句实际使用 keys、ping、check、deny、worth。bed.wav 保留无对白拟音。配音为 Qwen3-TTS 合成试听，原始录音及商品替换的使用范围在商业合作前核实。拟音与模型为剧情示意，不能用来宣称产品性能。
