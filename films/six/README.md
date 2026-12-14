# 六岁 · 青岭站

[内嵌版](https://lance-baba.github.io/all-movie/six/) · [逐帧备用版](https://lance-baba.github.io/all-movie/six/frames.html) · [直接播放](https://lance-baba.github.io/all-movie/six/six.mp4) · [站钟 24 fps 对照](https://lance-baba.github.io/all-movie/six/clock.html)

虚构悬疑试剪。母亲等了二十年，今天终于听到车站广播叫她去接儿子。建议开声音。

## 拍摄范围

[同一时间线](profile.json)重排了[青岭站](../../lab/qingling/)七个机位。新批次真实渲染 216 帧，加 24 帧片名，共 20 秒。几何、材质和光照沿用原站，画面全由代码生成。没有生成底图、动画插帧、原视频剪贴或 Blender。原秒针、杯体振动与水波没有新增道具动作，已记录在 [actions.json](actions.json)。音响重新安排了站钟、广播、钢轨、脚步和音乐。画外三种嗓音用 Kokoro v1.1 zh 通用预设合成，孩子的声音做过升调。并未拍摄人物表演。

|档位|实拍范围|尺寸|每像素主采样|结果|
|---|---|---|---|---|
|[12 fps](review/prev.json)|七镜 18 秒|640 × 320|1 加相邻帧|七镜通过预览筛查，未触发补拍|
|[24 fps](review/test24.json)|站钟 2 秒|960 × 480|4|48 帧，首中尾和秒针运动处过线|
|[30](review/test30.json)、[48](review/test48.json)、[60](review/test60.json) fps|各半秒站钟测试|256 × 128|4|15、24、30 帧，仅验证调度、解码和帧时序|

预览为 960 × 480 字幕封装。实拍 12 帧档累计墙钟约 131 秒，真实 24 帧站钟测试约 126 秒。计入已备缓存核对、场景启动、渲染、稀疏探测、逐镜编码与运动检查。两次计时有交叠，并与配音等任务抢占 CPU，分辨率也不同。未计旧布景及烘焙、前期编译、额外复核、剪辑、声音、网页与发布。不能按这两个数字推算三分钟工期。未制作全片 Production 母版。跨档重拍没有复用低采样画面。

[目检记录](review/inspection.json) · [浏览器](review/browser.json) · [台词](review/lines.json) · [成片自动听写](review/heard.json)。水洼和细叶还有噪点，横移在 12 fps 下有跳动。程序听写把小满写作同音的晓满，在“妈妈”前多识别了一个字。保留原字幕。390 像素宽 Chromium 中内嵌版和 24 帧片段均原速播完，无掉帧，逐帧备用版也播到最后一帧。没有 iPhone 实机或独立观众签核。

## 复核

仓库根执行 `python films/six/verify.py`。附加下载的 six.mp4 路径可核对公开文件并解码。复拍依赖 [双轨手册](../../lib/c17/DUAL.md)的 Q 缓存与构建步骤，另需 FFmpeg/libass、Noto CJK、NumPy、SciPy、sherpa-onnx 2.0.4、Kokoro v1.1 zh、SenseVoice 和 Playwright。两个模型路径分别由 KOKORO 和 ASR 环境变量提供，不随仓库上传。

```bash
# 完成手册中的 preview，D 下已经有 bin 与 prev
export D KOKORO ASR
python films/six/proofs.py "$D"
python films/six/voice.py
python films/six/audio.py "$D"
python films/six/edit.py "$D" prev preview 12 --stable
python films/six/hear.py "$ASR" "$D"
python films/six/page.py "$D"
python films/six/play.py "$D/site"
```

发布文件采用默认多线程限码率压缩。复封时音频一致，视频字节发生变化。为便于复核，--stable 固定单线程编码，在同机、同一批输入上两次独立封装逐字节一致。不同压缩版本需另行检查与登记。网页脚本专用于 20 秒预览，不能作为正式版播放器直接套用。
