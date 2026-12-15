# 就差这一点 · 极速版 02

[▶ 看 13 秒新版](https://lance-baba.github.io/all-movie/dust-cut/) · [21 秒原版](https://lance-baba.github.io/all-movie/dust-line/)

这轮只看故事。能否听懂最后挽留的是谁，能否在静音时看清东西从谁手里交到谁手里？原版后半的暗号全部去掉，第一次解决麻烦后直接收尾。换了对白、结尾和节奏，不能据此单独判断哪一个因素改善了留存。

[编排](WORKSHEET.md) · [对白](lines.json) · [复核](REVIEW.md) · [制作技能](../../skills/motion-comedy/SKILL.md)

沿用同分支《就差这一点》依赖、底片与婚房光场，另需 Python、NumPy、SciPy、Pillow、FFmpeg、Noto CJK。进入本目录运行 `D="$(mktemp -d)" bash run.sh`。可用环境变量 ROOM_CACHE 指定同一布景的已审原始缓存目录。输出仅一个 270×480、12 fps 的 MP4。自第 90 帧起才运行三维渲染，首段直接重剪。重跑保留 WAV，不重新生成语音。vits-zh-hf-fanchen-C 为合成试听，商业发布前核实授权。
