# 问天 ｜ 《一剑凌霄》天阙段

[新旧对照与分轨](https://lance-baba.github.io/all-movie/weightless/heaven-audio/?v=ask) · [运镜示意](https://lance-baba.github.io/all-movie/weightless/heaven-route/?v=ask) · [无损配乐](https://lance-baba.github.io/all-movie/weightless/heaven-audio/ask-music.flac)

24 秒原创数字管弦配乐。主题从 D 跃到 A，再经 G、E 回到 D。飞过云桥时先让伴奏退远，等主殿显露，再让同一句旋律多经过一个升 F。明亮的大调由此出现。钟声贯穿山门与主殿，把两个空间连在一起。

|起点（秒）|要听见什么|编配|
|---|---|---|
|0|孤身入峡|长笛起句，筝声在另一侧应答，大提琴托底|
|3.60|赶上少年|短弓按 3+3+2 重音推进，圆号短奏，过门前撤鼓|
|7.18|山门掠顶|锣、管钟、低弦，留出衰减时间|
|8.30|青龙转头|长号、圆号压低音区，约 9.25 秒让开龙吟|
|14.14|越过云桥|竖琴向下滑，长笛向上走，弦乐震音渐强|
|16.20|天宫显露|小提琴与圆号接回主题，长笛随后加入，21.60 秒落主和弦|

## 独立重建声音

从仓库根目录运行，需 Python、NumPy、SciPy、curl 和带 libmp3lame 的 FFmpeg。首次拉取 103 份单音，约 169 MB。缓存与输出留在仓库外。

```bash
w=$(mktemp -d)
python -B lab/heaven/score/fetch.py "$w/bank"
python -B lab/heaven/score/tianque.py "$w/bank" "$w/take"
python -B lab/heaven/score/master.py "$w/take" "$w/listen"
cat "$w/take/measured.json"
```

- tianque.py 写旋律、和声、重音、力度与乐器分工。换段落时重排乐句，尤其是留白和落点。换音域后检查采样是否充足。时长和落点按这一条运镜写定。
- stage.py 负责起音、轮换采样、滑音、筝弦振动、乐器位置和反射。air.py 单独处理鹤群、风、飞瀑和青龙。take 下有八组立体声 WAV 和逐音记录 takes.json。记录依次是声部、秒、音高、时值、增益与录音索引，包含程序筝，不包含独立环境声。
- 重混可从 score-raw.wav 与 air-raw.wav 开始，两者对应 scene-raw.wav 的音乐与音效。八组分轨尚未加总线首尾淡化。master.py 仅对总线施加固定增益，独听音效单独调响。试听 MP3 为 256 kbps，纯音乐另有 24 位 FLAC。
- 编码后重新解码检查时长、真峰值和单声道能量差。参考结果见 measured.json。测试环境 NumPy 2.3.5、SciPy 1.17.0、FFmpeg 7.1.5。复算时在同一环境内对比各 WAV 及听音文件。响度和峰值不能代替对旋律、呼吸和画面同步的审听。

管弦乐器取自 [VSCO 2 Community Edition](https://github.com/sgossner/VSCO-2-CE/tree/440300901dfe9275fd84e0b7763af1f8443ae62e)（CC0 1.0），Sam Gossner、Simon Dalzell，剪辑 Elan Hickler / Soundemote。bank.json 只存路径、音高索引、字节数与 Git 对象校验值。没有使用现成乐曲或乐团整段演出。影片画面仍处于独立研发审查中。
