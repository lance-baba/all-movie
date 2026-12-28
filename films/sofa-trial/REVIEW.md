# 只卖不租 · 一分钟动画预览

[动画](sofa-60.mp4)　[剪辑单](board.tsv)　[首、中、尾帧](review/frames.jpg)　[成片对白抽帧](review/dialogue.jpg)　[手机模拟截图](review/phone.jpg)

按 SCRIPT.md 和已有 19 句中文试读制作。开价时直接露出机器与示意券，不加片头。试片用 270 × 480，12 fps，60 秒。渲染 720 个独立时刻，26 个镜头，不变速。只对本片的布置、动作和道具做验收，没有新增通用渲染能力，故 profile 的 features 为空。正式放行与资产入库另审。

## 画面复核

- 0 到 8.58 秒。首镜先看到提手和五十元示意券，拉开看到两个人。邻居收手后用食指指向坐垫。调整了衣服下摆、站姿和目光。
- 8.58 到 20.67 秒。花抱枕挪开，两次回抽分别约在 10.5 秒、13 秒出现深浅两股水。早期镜头中靠背挡住了吸口，现已换成侧上方机位。喷雾与污水是动画示意。小周看向左后方吸尘器时只露出局部电机。镜头在邻居拎走机器后直接回到沙发，省略开门与回头。
- 20.67 到 37 秒。手指经过色带后收回。调整了抬靠垫时的手指朝向，让原色横条在掀起后可见。花抱枕一盖一抽，递电话时从妻子近景切到小周接听。取放发生在切镜间，手指与软布受力只是预演。
- 37 到 49.92 秒。对话顺序回扣开场。邻居另一只手收起线圈，抬食指。第一次试洗的绿痕只留在小周家。49 秒仍是小花枕。
- 49.92 到 60 秒。电梯铃、门移动、挪步和侧身探头。最后拉开保留长垫与两张脸。大垫使用与客厅相同的局部坐标，绿痕方向随坐垫旋转。碰门框通过抬起、回落与音效暗示，未做软体碰撞模拟。最后一句结束约一秒后停在全景。

每镜首、中、末和切点前后已抽查。小分辨率和 12 帧使眼睫、布纹和快速拿取仍有细碎跳动，握机和抬垫可再精修。三位角色为合成试音，商业使用前核实语音许可或另配音。没有进行独立真人试映或真实 iPhone 测试。

## 技术记录

- 全程解码通过。两个流均为 60 秒，没有黑帧或相邻完全重复的画面。H.264 Main 与 AAC LC，MP4 索引在媒体数据之前。逐帧统计和编码前抽帧对照见 review/frames.json。
- AAC 与原试读逐样本对齐后相关系数超过 0.999。整体响度约 −17.2 LUFS，真峰值约 −2 dBTP。音频测量见 review/audio.json，不代替主观听审。
- 私人预览 /sofa-60/ 接在已有系列服务。回读主页、封面、MP4、下载响应、压缩包与署名，核对哈希和视频段请求。Chromium 使用 320、390、844 像素宽的视口，按 1 倍速在 390 × 844 下走完，另测 4 个回看按钮和原视频跳转。见 review/playback.json。自动测试使用同一服务的本机网卡地址，未模拟用户账号登录。

## 复现

使用仓库既有 Linux 三维环境。D 指向已烘焙的 sofa60-set，B 指向动画缓存，PYTHONPATH 指向仓库根目录。需要 Embree 4 头文件和运行库、g++、OpenMP、NumPy、SciPy、Pillow、FFmpeg、libass 与 Noto Sans CJK SC。

```bash
export D=/workspace/scratch/sofa60-set B=/workspace/scratch/sofa60-movie
export PYTHONPATH=/workspace/longtake OMP_NUM_THREADS=4
export CPLUS_INCLUDE_PATH=/tmp/headers/usr/include
cd /workspace/longtake/films/sofa-trial
python -B ../../skills/cinematic/gate.py ../../lab/sofa60 art
python -B ../../skills/cinematic/gate.py . plan
bash build.sh
PUPIL=2 SPP=2 python -B shoot.py checks
PUPIL=4 SPP=2 python -B shoot.py pilot
PUPIL=4 SPP=2 python -B shoot.py movie
python -B review/inspect_movie.py
```

若室内缓存缺失，先在独立副本的 lab/sofa60 运行 shoot.py 和 pack.py，并核对原始体积摘要和静帧证据。动画重拍时另存上一版，回读重建的包与服务后再做验证。watch/serve.py 可在独立环境模拟本片页面，当前在线服务复用系列原有的 serve.cjs。使用 review/mobile.py 检查本机 3000 端口。
