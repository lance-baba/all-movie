# 命运 · 编剧试映

[手机分段播放](https://lance-baba.github.io/all-movie/weightless/destiny/) · [完整 MP4](https://lance-baba.github.io/all-movie/weightless/destiny/film.mp4)

根据用户提供的刘慈欣同名小说改编。192 秒，53 个剪辑段，49 段对白与独白。432 × 768，24 fps，立体声。以下含剧透。

## 编剧选择

- 前三秒先让爱玛呼叫地球，再把新婚祝福和失联放在一起。观众比主角早看到一次星空熄灭。
- 在轨道变更后给爱玛留了一句赔发动机的玩笑。等观众刚放下心，才让他们看见大陆的轮廓。
- 返航途中的无线电和海上的低鸣来自同一段合成声音。人类船长的出现可以让两人相信自己得救了，却不能证明谁建造了城市。
- 初剪独立审阅按每秒一帧看带字幕的画面，未听音轨。审阅者预判出了游客身份，指出第 34–39 秒等待重复，结尾又容易误读为朝拜石头。修改后补上上次通话的祝福，在最后一句里插入引擎与婚戒。把救世主指向夫妻是本版对原文跳接的解读，尚未另做盲测。

## 技术边界

C++、Embree 与仓库 Daylight 基础代码生成场景，Python 制作屏显、字幕、音乐和音效，Kokoro v1.1 中文模型合成四个角色。夫妻通过第一人称视角和声音出场。地貌、轨道、巨兽和海面为叙事造型。未用实拍或生成图片。三景校准和编剧计划检查不代表新布景通过 V10 艺术签核。本片保留为编剧测试，未申请正式入库。

## 从仓库根目录复拍

需要仓库校准环境、G++、OpenMP、Embree 4、FFmpeg、Noto CJK 和 DejaVu 字体、Python 的 numpy、scipy、Pillow、sherpa-onnx。先设置 KOKORO 指向解压后的中文模型目录。播放器测试另需 Playwright 和 /usr/bin/chromium。

```bash
set -e
export D=$(mktemp -d) PYTHONDONTWRITEBYTECODE=1 OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4
d=films/destiny
python lib/v10/movie.py doctor
python lib/v10/movie.py demo "$D/cal"
python lib/v10/movie.py verify
python lib/cinema/verify.py
python skills/story-direction/gate.py plan "$d"
bash "$d/build.sh"
bash "$d/grid.sh"
bash "$d/render.sh"
python "$d/talk.py"
python "$d/mix.py"
bash "$d/edit.sh"
bash "$d/package.sh"
python "$d/test_player.py" "$D"
python "$d/audit.py" "$D"
```

输出位于 $D/site。audit.json 记录逐帧比对，分段音频各自从混音母带编码，仅检查解码和时长。player.json 来自 390 × 844 Chromium 模拟窗口，测试首段加载、跳到各段末尾接播、重播和选段，不涵盖真机 Safari。需要连续观看时可用完整 MP4。
