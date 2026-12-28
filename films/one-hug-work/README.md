# 就抱一下 · 上班篇 · 极速预览

[本地视频](film.mp4) · [审片页](index.html) · [拍摄单](WORKSHEET.md)

原版 one-hug-720 保留。新镜使用 lab/sunroom-detail 已审核的玄关、家具和间接光，门上沿用 one-hug 的囍字。对照入户场景见 ../../lab/sunroom-detail/thumb/new4.jpg。演员、工具、道具和摄影改编自 one-hug-720。新拍包括服装、动作、猫头与翻领的接触、白毛和眼神。沿用妻子结尾表演曲线和局部机位。cache.h 来自 lab/key-echo-cache。室内静止，只有角色和小道具更新几何。没有修改通用引擎。

## 复现本机预览

在本目录下使用下列命令。B 使用独立工作目录。D 为原先的 onehug 工作目录，保留 tracer.h 与 letters，光场另取自晴窗客厅精修缓存（与该场景的 review/render.json 一致）。需 Embree 4、G++、OpenMP、Noto CJK、FFmpeg、Pillow、NumPy、SciPy。默认直接使用已保留的五句合成配音。commute.py 使用本地 Qwen3-TTS 模型可选重试首句，选定种子 218。其余对白取自原片，音效来自 sound.py。
 
```bash
export D=/workspace/scratch/onehug B=$(mktemp -d /workspace/scratch/work-XXXXXX)
export CPLUS_INCLUDE_PATH=/tmp/headers/usr/include OMP_NUM_THREADS=4 SPP=8
mkdir -p "$B/stage"
ln -s "$D/letters" "$B/letters"
ln -s /tmp/lived/3/volume.bin "$B/stage/volume.bin"
bash run.sh
# 审查 B/frames 中的关键帧后再运行下一行
python encode.py && python check.py && python playback.py
```

验收脚本使用 Chromium 和 Playwright。页面可从头播放或跳到 15.5 秒，打包 ZIP 时内含同版 MP4。当前仅用于确认故事与节奏，未投放。
