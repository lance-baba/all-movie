# 不许松手 · 一朵花的高度

[无声看片](https://lance-baba.github.io/all-movie/weightless/hold/blind.html) · [带对白](https://lance-baba.github.io/all-movie/weightless/hold/) · [旧片](https://lance-baba.github.io/all-movie/weightless/catch/)

60 秒、23 镜、12 fps，纯代码绘制二维动态分镜。这里只评估观众读懂了什么，不代表正式画风、三维动作或成片质量。未申请 V10 技术签核。[故事与镜头](brief.json) · [终轮盲审](review.json) · [制作技能](../../../skills/story-direction/SKILL.md)

## 这次从观众那里改了什么

旧片作者知道父亲失控，用户却看不懂。改写时加入喷气靴，先在草地演示点火，再让观众看到只有一双鞋熄火。以花为参照交代女儿怕高。不开倒叙，避免在一分钟里反复解释时间。初稿开始有了分镜和对白，七项书面预期在第三轮前才归档，后续新片在试剪前锁定。

三次盲审均由新上下文的独立模型完成。只提供静音无字幕 A.mp4，每秒三张顺序拼图。模型能看懂的信号可供剪辑参考，真实观看节奏和分享意愿仍未知。

|版本与无声文件摘要前缀|看片反馈原话|决定|
|---|---|---|
|一 21117fea|“最想划走的是第 12 秒。” “最想看的‘她怎么把两个人刹住’跳过去了。”|草地段省 3 秒，留给翻身、喷气、继续下坠和拉起。父亲的手停在原处，女孩追上。|
|二 70255899|“最想划走在 10–15 秒。” “大人刚睁眼，切回远景又一直闭眼，像是又晕过去了。”|女孩欢呼时画面右上先出现雷云。修正最后远景眼睛状态。|
|三 e2455adf|“第一次没抓住手，想知道还来不来得及。” “海里像鲨鱼鳍，也可能是礁石。”|保留第一次失败。正式场景要交代礁石根部和海浪。开头的尖叫只在有声版成立，另收真实反馈。|

三轮都读出了角色互换。模型会依据年龄与服装推断父女，确认关系需要听对白。三位不同读者也可能有不同偏好，不能把差异归为修改造成的留存提升。试映仍待真人反馈。播放器自动跑完不等于原速人工审片。

## 复现

沿用上一级 catch 的 Python、FFmpeg、字体、Kokoro 与 Playwright 环境。先导出并设置 KOKORO 为模型目录的绝对路径，进入本目录执行以下命令。

```bash
set -e
export D=$(mktemp -d)
python talk.py
bash rough.sh
bash finish.sh
python page.py
python mobile.py "$D"
python ../../../skills/story-direction/gate.py plan .
python ../../../skills/story-direction/gate.py review . "$D/A.mp4"
```

FFmpeg 版本或绘图环境不同会导致哈希变化。无声版也可从 blind.html 内的 video/mp4 数据原样提取。复查时用原文件，更改剪辑须重新盲审。handoff 预期拦截。此批动作只在分镜里使用，未进入正式库。
