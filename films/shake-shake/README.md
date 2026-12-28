# 各有各的好处 · 先别费劲

[中文极速预览](https://lance-baba.github.io/all-movie/shake-shake/) · [工作表](WORKSHEET.md) · [预览检查](REVIEW.md)

自制三维厨房，数字角色由原班合成音色配音。白盖盒的原理取自公开使用说明，实物试验尚未开展。个别葱圈、结团程度与筷子夹取是动画演绎，不作评测依据。素材不得用作实测证明。

## 复现

从 motion 根目录执行。依赖当前资产登记表、lib/cinema、原已审 lab/kitchen 及系统头文件。三号布景可使用已有缓存，也可由下列步骤重建。模型使用本集保留的合成对白，cast.py 仅用于另行试音。对白按录音波形分配口型。外部音频没有混进本集。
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
cd films/shake-shake
python ../../assets/registry.py shoot assets.json
python sound.py
python shoot.py 0 35 53 65 67 69 82 98 112 119 134 152 165 183 201 217 238
# 复核关键帧后，在同一目录生成全片
python shoot.py
python encode.py
python check.py
python playback.py
~~~

计划变更时需要审阅版本差异并运行 plan.py，再执行拍摄。厨房照明缓存核对 lab/kitchen/review/render.json 中的 volume.bin。新道具和演员动作位于 lab/garnish-kit。白盖盒用独立的薄壁透明参数，拍摄时随格板晃动，未替换共用材质和光场。合成声线来自本地 Qwen3-TTS CustomVoice 的 Dylan 与 Serena，使用 0、1、7、3、4 号录音。仅生成技术预览，不代表正式放行。
