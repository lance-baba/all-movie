# 先别费劲 · 找到了

[手机播放页](https://lance-baba.github.io/all-movie/key-echo-final/) · [高清 MP4](https://lance-baba.github.io/all-movie/key-echo-final/film.mp4) · [省流 MP4](https://lance-baba.github.io/all-movie/key-echo-final/phone.mp4) · [剧本与发布文案](PUBLISH.md) · [技术与画面复核](REVIEW.md)

![封面](cover.jpg)

## 版本

定稿沿用[第三版](../key-echo/)七个镜头的时序与对白，前后都是 15 秒。原始画面由 Cinema V08/V09 在 1080 × 1920 下重算，24 fps，360 帧。修细挂环边缘，重新计算各帧的口型与手势。省流版为 540 × 960，共用普通话音轨。网页之外的 MP4 不含片头或额外标题。未向短视频平台投放。

[第一版](https://lance-baba.github.io/all-movie/key-echo/) · [第二版](https://lance-baba.github.io/all-movie/key-echo-v2/) · [第三版](https://lance-baba.github.io/all-movie/key-echo-v3/) · [编剧思路](../../skills/motion-comedy/STORY.md#让商品参与反转)

## 复拍

保留仓库相对路径与符号链接，使用 lab/embrace 的 Embree 4、Node、G++、OpenMP、Python 环境，另需 SciPy、NumPy、Pillow、Noto CJK、FFmpeg 和 libx264。使用独立临时目录。已有的同版 tracer.h、letters、3/volume.bin 也可放入缓存，shoot.py 会验证摘要。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd films/key-echo-final
export D=$(mktemp -d)
bash run.sh
```

计划、代码或音源变更后需重新执行 python plan.py 并重新审片。audio 内保存原始配音，talk.py 与 ending.py 仅作选角记录，重渲无需运行。五句实际使用 keys、ping、check、deny、worth。bed.wav 保留无对白拟音。配音为 Qwen3-TTS 合成试听，原始录音及商品替换的使用范围在商业合作前核实。拟音与模型为剧情示意，不能用来宣称产品性能。
