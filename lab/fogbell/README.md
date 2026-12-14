# 七号灯塔 · 30 秒动态试验准备

[第三轮云隙光](https://lance-baba.github.io/all-movie/fogbell/rays/) · [第二轮天气](https://lance-baba.github.io/all-movie/fogbell/weather/) · [海岬场景](../sunbreak/) · [分镜表](WORKSHEET.md) · [准备记录](REVIEW.md)

本目录为开拍准备，尚无短片。场景静帧的技术检查通过，独立视觉意见待收。没有生成动态审片结论。青岭站的意见只适用于原布景。

- 30 秒 / 720 帧 / 24 fps / 9 个镜头。第 17 至 23 秒为一个连续摄影机路径，重点看雨线消失、雾中回光、海面高光、积水和塔的暗部。
- [机位](camera.cpp)取本镜的轨迹进度。[天气与灯光](weather.h)和[声音](sound.py)使用整片时钟，切镜不重置。海面不做跨帧平均，玻璃、灯芯和天空最多取前后 1 帧，主体静止表面最多前后 5 帧。光脉冲差异大时舍弃其他帧。雨线用本帧深度截断。
- [输入检查](shoot.py)对照同版的网格、字体、光照和着色文件。新天气参数只在本片试验，不计为跨场地验证或正式入库。

## 单独检查

需要能保留符号链接的 Linux 工作副本、[静帧依赖](../sunbreak/)、SciPy、FFmpeg 含 libx264、ffprobe。网页检查另需 Playwright 和 Chromium。下列命令不产生动态镜头。使用已建的第三轮海岬工作目录时保留原 D，跳过重烘。

```bash
export D="$(mktemp -d)" OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
cd lab/sunbreak
python shoot.py bake
cd ../fogbell
python shoot.py cache
python review/geometry.py
python review/paths.py
python sound.py
python review/audio.py
```

`FIRST=/path/to/first/stills python review/page.py` 仅用于第二轮历史天气网页，FIRST 指向首版网页文件目录。第三轮的图像切换与手机页面检查见[海岬](../sunbreak/README.md)。review/playback.py 的 --mock 仅用于测试色条文件，输出在临时区，不会生成正片的播放报告。

## 开拍后

制片确认本批画面并按[静帧写实审核](../../skills/cinematic/REALISM.md)登记后，从本目录执行。先审最难短段再决定整片拍摄。

```bash
python ../../skills/cinematic/gate.py ../sunbreak art
python ../../skills/cinematic/gate.py . plan
python shoot.py pilot
```

检查 pilot6 的海雾退去、pilot5 的机位和链条、pilot4 的回光。通过后按下列流程生成并检查技术预览。更新实际审片记录后才能发布预览。独立正常速度审片和正式放行另计。

```bash
python shoot.py controls
python shoot.py shoot
python shoot.py assemble
python review/check.py
python review/playback.py
python review/finish.py
```
