# 手给我 · 720P 高清竖版

[在线播放](https://lance-baba.github.io/all-movie/hand-in-hand-720/) · [快手发布文字与剧本](PUBLISH.md) · [对照记录](REVIEW.md)

保留首版确认的场地、剧情、对白、时间轴和声音。工程与试片分目录保存，交付 720 × 1280、24 帧/秒、22 秒。快手上传时按平台要求选合成内容标注。情节为原创动画，无实际产品性能保证。

## 复拍

在解包副本的仓库根目录操作，依赖 Python、SciPy、NumPy、Pillow、FFmpeg、Noto Sans CJK、Chromium、Playwright、Embree 4、Node、OpenMP 和 G++17。设好 Embree 头文件路径。默认复用已保存的 11 条语音。自行重配才需要 QWEN_DIR 和 cast.py。

```sh
python skills/cinematic/gate.py lab/hand-in-hand-720 preview
D="$(mktemp -d)" bash lab/hand-in-hand-720/run.sh test
# 在另一份新副本中完整输出
D="$(mktemp -d)" bash lab/hand-in-hand-720/run.sh
```

工作盘保存静态反弹体、单帧 PPM、合音、拟音和语音包络。物件和人物在原坐标更新。单片 exposure.py 延用 V09 光线、V08 反弹，按几何法线和深度估计阳光可见度及环境遮蔽，不做时域补帧。个人物件和外景以项目自有几何为基础。音乐、环境和动作由 sound.py 合成。音色为 Qwen3-TTS-12Hz-1.7B-CustomVoice 预设的 Dylan 与 Serena，模型页声明为 Apache-2.0。字幕为 Noto Sans CJK Bold。没有新增第三方角色和贴图。

## 画面核查

运行 python shoot.py 720 加上帧号可局部复拍，OUT 指向已有的独立文件夹。ANGLE 为横向偏转弧度，RAW=1 关闭照度和背景柔化，SUNS 设置光源可见性试验次数，不是每像素的完整着色次数。效果、耗时和复拍边界见 review。此场地和动作不作为跨项目能力入库。

## 分镜复现

手部戏与人像反应分开拍摄。保留第一次拍人像时的衣袖姿态和相机文件在 closeups 下。shoot.py 依照原始拍摄记录选择两套几何。第 36–71、318–355、396–505 格共 184 格使用 portraits，其余 344 格使用 movie。两个可执行文件均用相同的高清光照和采样。run.sh test 会验证代表帧能否生成。review/reproduction.json 记录本机复拍核对过的文件摘要。
