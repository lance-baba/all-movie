# 踏风 · 负手乘风

[迎风试拍第二版](BREEZE.md)

[在线预览](https://lance-baba.github.io/all-movie/weightless/serene/) · [MP4](https://lance-baba.github.io/all-movie/weightless/serene/take.mp4)

按要求发布的 12 秒动作过程稿。原版《踏风》和正式资产库保持不变。沿用 WIND 的前 96 帧和原配乐的 15.5–27.5 秒。其余 192 帧在原山谷内重新计算。800 × 400，24 fps，4 采样，H.264 与 AAC 双声道。

| 时间 | 表演与摄影 |
| --- | --- |
| 0–4 秒 | 助跑、离地、望向脚下、飞剑接住双脚 |
| 4–6.5 秒 | 先伸展双臂，摊开掌心。镜头推进看笑意，再拉开 |
| 6.5–9.25 秒 | 两手从腰外绕到身后，笑意收敛，镜头沿侧面转至背后 |
| 9.25–12 秒 | 身体站稳，衣摆、围巾和发尾继续随风，向远山拉开 |

双手用独立的弧线与两段式手臂求解。前后错开手腕高度，表现负手。未做指间精确扣合或全身布料碰撞。镜头使用试拍专用宏 SERENE，未修改其他片子的默认表演。

## 从仓库根目录复拍

依赖见 [原片说明](README.md)。使用新的空目录。preview.sh 会生成起跳段及配乐。本次预览沿用了上一轮同版本的起跳段和原片音轨缓存。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v10/movie.py demo "$D/cal"
bash films/skyroad/preview.sh
```

将 serene.html 作为 index.html 与 take.mp4、poster.jpg 放在同一目录即可播放。
