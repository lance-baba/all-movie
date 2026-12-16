# 找到了 · 极速试片

[第三版手机播放页](https://lance-baba.github.io/all-movie/key-echo-v3/) · [第二版](https://lance-baba.github.io/all-movie/key-echo-v2/) · [旧版对照](https://lance-baba.github.io/all-movie/key-echo/) · [分镜与发布稿](PUBLISH.md) · [拍前判断](WORKSHEET.md) · [复核](REVIEW.md)

在已审的 embrace 室内和光场上调用晴窗软包几何。人物来自 just-one-final 的日系角色，重新编排走位、视线、口型和口袋动作。设备为自建无品牌模型，铃声、摩擦声、脚步与钥匙声由 sound.py 生成。配音源保留在 audio，使用 Qwen3-TTS-12Hz-1.7B-CustomVoice 试演，talk.py 保留第一版对白，ending.py 生成第三版男主的否认和收尾两句。bed.wav 可用于换语种。

复拍需保留符号链接和仓库内 lab/embrace、lib/cinema、lib/home 等依赖。使用该场景的 Embree 4、Node、G++ 环境，另需 Python、Pillow、SciPy、NumPy、FFmpeg、Noto CJK。在当前目录执行 D=$(mktemp -d) bash run.sh。可复用经 shoot.py 校验的 tracer.h、letters 和 3/volume.bin。镜头编号为 0–179，计划有变需先运行 python plan.py 重锁。仅极速试片，未作正式发布或资产入库批准。
