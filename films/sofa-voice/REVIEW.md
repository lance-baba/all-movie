# 《先别费劲 · 只卖不租》中文有声版

交付文件为 film.mp4。19 句字幕已压入画面，另存 zh.srt 供编辑。watch/post.txt 为快手文案及署名，watch/cover.jpg 为封面，PUBLISH.md 含分角色时间表。watch/bundle.py 生成六件套。私人播放页位于端口 3000 的 /sofa-cn/。本次没有在社交平台发布。

画面沿用 ../sofa-hd 锁定的原生 720 × 1280 版本。对话场景以录音驱动下颌开合，姿势仍由 body.f32 控制。保留 217 帧原素材，重算含说话者的连续镜头段 503 帧。原工程未覆盖。项目沿用原片的三维能力，没有新增共享能力入库。

三名角色按用户选择使用系列既有的 Qwen3-TTS 中文预设。小周用 Dylan，妻子用 Serena，邻居用 Vivian。选定声音在 voices，剪辑依据见 takes.json、studio.py 和 review/voice.json。bed.m4a 保存无对白的音效及配乐版本。素材来源与使用说明见 CREDITS.md。

## 复核或重制

当前版可直接运行下列只读检查。

```
sha256sum -c SHA256SUMS
python -B ../../skills/cinematic/gate.py . release
```

需要重制时，保留同级原工程与依赖，在独立工作副本运行。shoot.py 会拒绝覆盖已有 film.mp4。编译依赖同机的 Embree、头文件、原布景、Noto Sans CJK、FFmpeg 和 Python 数值处理库。手机模拟需启动共享播放服务并指向待测副本。

```
export T=/tmp/sofa-post D=/workspace/scratch/sofa60-set
mkdir -p "$T"
python -B master.py "$T"/aac.m4a
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
python -B shoot.py "$T"/aac.m4a
python -B review/verify.py "$T"/aac.m4a
TMPDIR=/dev/shm python -B review/mobile.py
python -B review/validate.py
```

每次改片都要重新听看、记录意见并核对文件摘要，之后才可用 python -B review/validate.py --reviewed 生成对应的内部检查记录。当前记录仅覆盖本次文件。用户已认可上一版画面，新混音的独立人工试听和 iPhone 真机测试均未进行。
