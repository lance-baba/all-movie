# 手给我 · 先别费劲
[22 秒有声试片](https://lance-baba.github.io/all-movie/hand-in-hand/) · [创作单](WORKSHEET.md) · [时间轴和发布草稿](PUBLISH.md) · [试镜记录](REVIEW.md)

全片位于楼下树荫场景，沿用晴窗家的一对成年角色。妻子伸手，丈夫误以为她想分担，先把轻的递过去。她借双钩让他空出一只手，最后他倒嫌回家的路短了。只完成极速预览，未定稿。

## 重放
使用本工程独立副本，保留目录相对关系。Python 3.11 以上、NumPy、SciPy、Pillow、Node、G++17、OpenMP、Embree 4、Noto Sans CJK、FFmpeg、Playwright 和 Chromium。必要时设置 CPLUS_INCLUDE_PATH 指向含 embree4 子目录的目录。先在根目录核对已交付文件。

```sh
python skills/cinematic/gate.py lab/hand-in-hand preview
D="$(mktemp -d)" bash lab/hand-in-hand/run.sh test
# 在另一份副本重放全部并重做交付清单
D="$(mktemp -d)" bash lab/hand-in-hand/run.sh
```

使用原始录音 WAV 驱动嘴形，与非对白音轨分开。配音为 Qwen3-TTS-12Hz-1.7B-CustomVoice 的 Dylan 和 Serena，预设合成声音，模型仓库声明 Apache-2.0，未模仿具体人物。重新选角才需要 cast.py 及 QWEN_DIR，默认不加载模型。环境、鸟鸣、擦动、木质拨音为脚本合成。字体为系统 Noto Sans CJK Bold。造型移植自本项目 one-hug-final 的原创角色与网格辅助函数，表情、服装、道具、手势和机位按本集重编。复用了该片的静动几何分离缓存，将它接到庭院摄影机，不改共享追踪器。静景留在同一份体积光内，当前角色更新阴影，不逐帧重烘反弹。每像素 2×2 取样，末段 237–263 帧用 3×3。降噪只在单帧内处理。原始 270×480、12 fps。商业发布前另核实产品及素材授权和生成内容标注。
