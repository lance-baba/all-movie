# 各有各的好处 · 先别费劲

[中文高清版](https://lance-baba.github.io/all-movie/shake-shake-720/) · [工作表](WORKSHEET.md) · [复核记录](REVIEW.md) · [发布单](PUBLISH.md) · [保留的试片](../shake-shake/README.md)

自制三维厨房，数字角色由原班合成音色配音。白盖盒的原理取自公开使用说明，实物试验尚未开展。个别葱圈、结团程度与筷子夹取是动画演绎，不作评测依据。素材不得用作实测证明。

## 复现

从 motion 根目录执行。依赖当前资产登记表、lib/cinema、原已审 lab/kitchen 及系统头文件。三号布景可使用已有缓存，也可由下列步骤重建。模型使用本集保留的合成对白，cast.py 仅用于另行试音。对白按录音波形分配口型。外部音频没有混进本集。
~~~sh
export OMP_NUM_THREADS=4 SPP=12
export D="$(mktemp -d)"
export B="$D/build"
mkdir -p "$B/3/frames" "$D/3"
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
root=$PWD
(cd lab/kitchen && python ../../lib/cinema/build.py)
(cd "$D/3" && ../lens 3 && node "$root/lib/cinema/bake.mjs")
cd films/shake-shake-720
python ../../assets/registry.py shoot assets.json
python sound.py
python shoot.py 0 18 38 70 90 103 123 131 134 138 155 164 190 212 224 237 246 260 266 272 274 299 306 320 332 367 398 416 438 467
python review/verify_motion.py
# 复核关键帧后，在同一目录生成全片
python encode.py
python check.py
python playback.py
~~~

计划变更时需要审阅版本差异并运行 plan.py，再执行拍摄。厨房照明缓存核对 lab/kitchen/review/render.json 中的 volume.bin。新道具和演员动作位于 lab/garnish-kit。白盖盒用独立的薄壁透明参数，拍摄时随格板晃动，未替换共用材质和光场。合成声线来自本地 Qwen3-TTS CustomVoice 的 Dylan 与 Serena，使用 0、1、7、3、4 号录音。分镜与试片一一对应，原计时格细分为两帧，逐帧渲染。encode.py 接收原始像素并直接编码，默认另取 238 帧作无字封面。

## 逐帧与播放复核

在本目录运行 `python review/sequence.py` 取全片运动缩图并检查黑场和停帧。`python review/page_check.py` 用本地页验证文案、窄屏与剪贴板关闭时的选中动作。另用 `python playback.py` 验证从头播到末尾和跳转。

以下命令复核四处高反差边缘的太阳光采样差异。两组均使用同一个镜头程序和厨房光照缓存。只改变阳光可见性采样，结果不能解释为材质、几何或粒子运动精度。

~~~sh
mkdir -p "$B/reference/3/frames"
cp "$B/letters" "$B/mouth" "$B/reference/"
cp "$B/3/volume.bin" "$B/reference/3/"
(cd "$B/reference/3" && SPP=64 "$B/movie" 134 237 306 438)
python review/sampling.py
~~~
