---
name: series-voice
description: 为中文生活喜剧生成和调校系列原班对白。适用于《先别费劲》、小周和妻子配音、Qwen3-TTS Dylan/Serena/Vivian 选角、多次试音、逐句补录与干声后期。
---

# 系列普通话配音

中文新片默认用自然普通话，包括独白、画外音和补录。除非剧本明确需要，避免方言词、刻意儿化和突然切换口音。生活感靠说话的节奏、停顿和语气。不要为了让对白显得口语化，临时给原稿加“儿”。

在本文件所在目录运行下列命令。将所有输出写入新目录，保留原始干声。只有 Python 时也可以检查台词和试听附带样本。

## 1. 先听角色

|角色|表演意图|原片 24 kHz 单声道干声|
|---|---|---|
|小周 Dylan|先笃定，再心虚|[三百。只卖不租。](assets/Dylan_01_7250.wav) · [五十块，租我一天呗？](assets/Dylan_12_7250.wav)|
|妻子 Serena|轻轻反驳，顺势打趣|[这底下可没洗。](assets/Serena_07_7244.wav) · [租回来呀！](assets/Serena_11_7249.wav)|
|邻居 Vivian|跟熟人商量，爽朗亲切|可选第三人，未附样本|

[样本表](assets/samples.json)记录原始文本、导演指令、种子、哈希及原片后期设置。样本仅作听感对照。脚本直接调用官方内置音色，无需上传录音、克隆或训练。

## 2. 准备环境

建议 Python 3.12，FFmpeg 用于后期。首次联网生成会下载数 GB 的 [Qwen3-TTS-12Hz-1.7B-CustomVoice](https://huggingface.co/Qwen/Qwen3-TTS-12Hz-1.7B-CustomVoice)。已有完整模型时可设置环境变量 QWEN_DIR 指向包含 config.json、模型权重及 speech_tokenizer 的目录。权重单独获取，模型卡标注 Apache-2.0。

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
```

## 3. 写台词并试音

复制 [示例](examples/dialogue.json) 到项目目录。一行角色一句话，speaker、text 必填。direction 可选，填写后会替换角色默认指令，仍会自动添加风格前缀。把表演要求写在 direction 中。先读[调教手册](references/direction.md)。

```bash
python scripts/dub.py examples/dialogue.json --out takes --dry-run
python scripts/dub.py examples/dialogue.json --out takes --seeds 7244 7249
python scripts/finish.py takes/00_Dylan_7244.wav male.wav --speaker Dylan --rate 0.94
python scripts/finish.py takes/01_Serena_7249.wav female.wav --speaker Serena --rate 1.1 --gain -0.45
```

第一条仅用标准库，打印计划，不加载模型。生成默认用 CPU，可加 `--device cuda`。输出目录必须尚不存在。每句每种子生成一个 WAV。编号从 00 开始，takes.json 记录实际调用与时长。补录只提交待修句，用新的输出目录，并保留原句编号映射。

脚本默认保留原声线并在本次运行中关闭所选角色自带的方言切换。模型文件不变。两个风格都使用普通话。只有复拍旧版本、确需旧读法时才用 `--legacy-accent`。具体限制见[调教手册](references/direction.md)。

## 4. 验收与交接

按正常速度听每句，再把同一个角色的几句连起来听，最后放回前后对白里。听开头、尾音、停顿和读音。出现突兀的地域口音时，保留角色和原意，换一次录音或改用中性措辞。仅改字幕无法修正发音。长句到达生成长度上限时拆句重录。检查与动作、口型的同步，记录选中 WAV、实际语速倍率、增益、时间轴起点和补录原因。交付干声、处理版、选音表及模型署名。没有实际试听时明确标注待听审。
