# 先别费劲 · 按两下 · 第三版

[离线播放页](index.html)　[中文试片](film.mp4)　[拍摄单](WORKSHEET.md)　[预览检查](REVIEW.md)　[文案草稿](PUBLISH.md)

原片保留在同级 double-tap 目录。第二版保留在同级 double-tap-take2 目录。第三版重做相机运动和焦点，沿用第二版的故事、剪辑、人物动作与声音。未改共享研究资料或引擎。成片预览为 20 秒，9∶16，270 × 480，每秒 12 帧。中文普通话对白，烧录中文字幕。选用《找到了》里出现的黄色钥匙扣和手机，展示反向寻物。厨房、角色、餐器、杯子、书和水槽海绵来自已有项目，本集重排动作和未印品牌的响铃图形。参考 [Tile 使用说明](https://support.thetileapp.com/hc/en-us/articles/207274527-Find-My-Phone-with-Tile)。故事需要预先完成设置，不能据此保证其他型号表现。

## 工程包
源文件增量包配合原 motion 工程使用，保留本集目录、资产编号、已用旧道具入口、配音 WAV 及检查记录。原资产库中有大量无关场景和模型，仍由原工程提供。请在对应版本的工作副本中使用。运行前检查资产表差异，尤其是已登记的两个寻物部件。不要覆盖更新的登记。例行重现直接使用保留音频。可选的 cast.py 是独立试音脚本，依赖本地 Qwen3-TTS CustomVoice 模型，角色采用 Dylan 和 Serena。wav 0 到 6 用于正片，7 到 9 仅供比较。

## 复现试片
在 motion 根目录执行。依赖 C++17、Embree 4、Node.js、FFmpeg、Noto CJK、项目 Python 环境及 Chromium。若使用独立 Embree 头文件路径，请先配置 CPATH。
~~~sh
export OMP_NUM_THREADS=4
export D="$(mktemp -d)"
export B="$D/build"
mkdir -p "$B/3/frames" "$D/3"
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
root=$PWD
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$root/lib/cinema/bake.mjs")
cd films/double-tap-take3
python ../../assets/registry.py shoot assets.json
python sound.py
python shoot.py 0 5 14 24 43 60 74 84 105 114 125 143 156 174 186 200 206 214 228
# 复核关键帧后，在同一目录生成全片
python shoot.py
python encode.py
python check.py
python playback.py
~~~
