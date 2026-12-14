# 再敲两下

[观看全片](https://lance-baba.github.io/all-movie/twice-film/) · [高清 MP4](https://lance-baba.github.io/all-movie/twice-film/twice.mp4) · [省流 MP4](https://lance-baba.github.io/all-movie/twice-film/lite.mp4) · [静帧](https://lance-baba.github.io/all-movie/twice/) · [制作表](WORKSHEET.md) · [自审](REVIEW.md) · [动作](actions.json)

接到撤离命令时，一只搪瓷杯响了。虚构搜救短片，全长 45 秒。V9.5.1 全片实验预览，独立原速视听和艺术签核待办。网页播放器提供中文对白和音效字幕，单独 MP4 为无字画面，含完整混音。高清版按 1600 × 800、24 fps 制作。网页默认高清，浏览器请求节省数据时用省流版。

**复核更正**　[本片写实复核未通过](REVIEW.md)。制作方撤回了超出委托人开拍授权的分项批准。保留原视频、工程锁及试验结果供复查，当前 art 与后续预览检查应停在未获批准状态。下列重拍步骤是原技术记录，重新拍摄前须先解决美术否决项并取得新审核依据。

## 制作

- 以 [三组静帧](../../lab/twice/) 为美术依据。沿用 V09 着色、V08 体积间接光和薄透镜，片内工程声明 V9.5，逐镜回收按 V9.5.1。代码直接造景，不读取成图。首轮捕获对照出现亚微米级顶点漂移。街口和缝口用原版编译的网格定位不透明顶点，运动程序重新输出几何、烘焙和核对。水和玻璃不在此网格校验范围，另查街景倒影。
- 分镜逐一计算射线、焦外和深度，主要镜头 7 × 7 采样，其余 5 × 5。每镜复用固定光心的线性光照结果，逐帧运算光束、灯光、视窗与尘粒。倒扣杯在支撑面移动，九个状态之间插值，偏移区域用 4 × 4 采样。开关工作灯用两种光照状态。没有逐帧重算全景路径，也没有平移摄像机的视差。此法限于小幅运动。
- [七段粗剪](review/rough.mp4) 保留旧版问题用于对照。声音用 [Kokoro v1.1 中文](https://huggingface.co/hexgrad/Kokoro-82M-v1.1-zh) 经 sherpa-onnx 合成两路台词。柴油机、撞击、颗粒、脚步、无线电、回声和配乐由 mix.py 生成。后期补录第 8 至 10 句，见 [最终对白表](review/lines.json)。模型权重不随片分发。
- 三项动作包有独立时序、参数、接触说明及带声样片。运行 `node action-takes/twice-signal-v1/demo.mjs '{"amount":0.7}'` 可生成缩小位移的 1080 帧。几何绑定保留在单片工程，复用时要为新道具指定支撑面、尺度和遮挡。只进候选库。

## 复核与重拍

在仓库根检查当前交付。

```bash
python lib/v95/movie.py verify
python lib/v95/movie.py check lab/twice art
python lib/v95/movie.py check films/twice preview
python lib/actions/archive.py check films/twice
```

在保留符号链接的完整工作副本另建同层级目录重拍。使用 Python 3.12、Pillow、NumPy、SciPy、sherpa-onnx、Node、Noto CJK、g++、Embree 4、OpenMP、FFmpeg 和 x264。KOKORO 指向解开的 kokoro-multi-lang-v1_1。编译目标、库或 CPU 变化可能导致哈希差异，遇到差异先复核。重拍使用当前修订，早期粗剪单独留档。

```bash
mkdir films/twice-replay
cp -a films/twice/*.{h,inc,cpp,mjs,py} films/twice/{profile.json,lock.json,WORKSHEET.md,post} films/twice-replay/
cd films/twice-replay
mkdir review
export D="$(mktemp -d)" OMP_NUM_THREADS=4
python shoot.py build
python dialog.py
python mix.py
python shoot.py test 0 11
python shoot.py rough 1 4 5 8 10
python assembly.py
# 复看粗剪和试拍后继续
python post/controls.py
python shoot.py final {0..11}
mkdir "$D/adr"
cp "$D"/line* "$D/adr/"
D="$D/adr" python post/adr.py
D="$D/adr" python mix.py
bash post/deliver.sh
python post/qc.py
# 安装 Playwright 和系统 Chromium 后，进行本地窄屏全程播放检查
python post/webcheck.py
```

以 [SHA256SUMS](SHA256SUMS) 校验线上五个文件。后期检查脚本和渲染锁分别留档。SenseVoice 可选复核用 SENSEVOICE 指向 sherpa-onnx-sense-voice-zh-en-ja-ko-yue-2024-07-17，运行 `D="$D/adr" python post/hear.py "$D/site/twice.mp4"`。抽帧与语音识别都不能替代人类判断。
