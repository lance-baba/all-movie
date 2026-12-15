# 声音复拍 03 · 妈，真拿不下了

[手机播放](https://lance-baba.github.io/all-movie/oranges/?v=4) ｜ [配乐和拟音，不含对白](https://lance-baba.github.io/all-movie/oranges/bed.m4a?v=3)

高清版和省流版均直接复制已确认试片的 AAC 音轨。原始配音和无对白音轨分别保留。两份成片的音频包校验值见[声音复核](review/audio.json)。

## 台词

开场第一句改成「妈，我得换两趟车呢」，避免多音字误读。每个说话回合整段录制，字幕可分行。没有加速塞词或把音调压低来扮演父亲。四个角色都使用模型内置音色，未上传真人参考音频，也没有仿制指定人物的声音。

|角色|预设|所选录音|表演|
|---|---|---|---|
|儿子|Dylan|swap2、ask|无奈解释，后半段惊讶追问|
|妈妈|Serena|yes2、ship2|爽快地应一声，稍停后接话，寄件时强调「全」|
|快递员|Ryan|man|在门口礼貌、短促地报来意|
|爸爸|Uncle_Fu|dad2|平静应答，留出看清小纸盒的时间|

[takes.json](takes.json) 记录每段录音的文件名、入点、最晚结束时间、目标电平与声像。[lines.json](lines.json) 单独控制字幕。[mix.py](mix.py) 从对白计算口型与背景音量，在声音较强时压低伴奏，保留动作起音。6.27 秒箱盖落下，6.41 秒扣锁，7.22 秒双音门铃，8.12 秒开门，10.86 秒网兜落箱。父亲说话时停奏，等他手里的盒子露出再收尾。

## 来源与使用边界

- [Qwen3-TTS-12Hz-1.7B-CustomVoice 模型卡](https://huggingface.co/Qwen/Qwen3-TTS-12Hz-1.7B-CustomVoice/tree/0c0e3051f131929182e2c023b9537f8b1c68adfe) 标注 [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0)。项目只留生成的语音，不分发权重。该许可证允许商业使用模型，不能据此承诺真人代言、独占声线、所有地区的广告合规或平台审核通过。
- 布料、皮革、扣锁、门、脚步与纸箱碰撞由 Kenney Vleugels 的 [RPG sounds](https://opengameart.org/content/50-rpg-sound-effects) 录音重新剪配。[原始包](https://opengameart.org/sites/default/files/RPGsounds_Kenney.zip)标注 CC0，[许可原文](audio/foley/license.txt)随选用的 13 个 OGG 一起保留。箱盖和纸箱借用书本合上、落桌等声音做拟音。
- 门铃、拨弦小段、房间底噪与早期反射在本片代码内生成。无第三方歌曲。平台发布时按实际情况声明 AI 合成声音、虚拟画面及商业合作。

## 复核和复现

当前 20 秒文件使用 48 kHz 双声道 AAC。成片综合响度 −16.4 LUFS，真峰值约 −1.9 dBTP。另用单声道和 260 Hz 至 5.2 kHz 限频试听对白。限频试听不能代替真机外放。播放自动检查使用无声软件设备，相关 JSON 的 listened 字段仅描述该次自动播放。

默认重建直接使用保存的 24 kHz WAV，首次生成环境为 qwen-tts 0.1.1、PyTorch 2.8.0 CPU、Transformers 4.57.3。可用 QWEN_DIR 指向完整本地模型并执行 `python talk.py`，候选音写入单独的 auditions 目录，避免覆盖留存表演。采样、硬件差异可能影响重生成结果。更换声音后先核对时长和读音，再按 README 重建口型与视频。
