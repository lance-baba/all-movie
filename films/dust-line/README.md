# 就差这一点

[▶ 手机播放](https://lance-baba.github.io/all-movie/dust-line/) · 21 秒无对白试片，建议开声音。

扫帚和簸箕挪了两回，那道灰还是留在外头。有人过来帮了个忙。

[![就差这一点](cover.jpg)](https://lance-baba.github.io/all-movie/dust-line/)

片名之后不加解说。观察观众能否先听懂敲击，再辨认第二个发出暗号的人。情景演示，不能用作产品性能证明。

## 复现试片

[拍摄单](WORKSHEET.md) · [动作](action.cpp) · [机位](camera.cpp) · [拟音与混音](sound.py) · [审片图](sheet.jpg) · [复核与限制](REVIEW.md)

同分支保留 [婚房试景](../../lab/embrace/README.md) 和 lib/cinema、lib/v09、lab/daylight 等依赖。沿用《就抱一下》的工程，新增表演道具和独立镜头。运行需要 Linux 符号链接、Embree 4 头文件和运行库、OpenMP、Node、Python、Pillow、Numpy、Scipy、Noto CJK 字体与 FFmpeg / FFplay。使用本目录已有锁版和音频素材。使用干净检出，输出会更新本目录审片文件。拍摄脚本重建空房光场，本次拍摄用同一空房的缓存。不要把两条片的帧缓存混用。

```sh
D="$(mktemp -d)" bash run.sh
python ../../skills/cinematic/gate.py . preview
```
