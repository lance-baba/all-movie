# Cinematic V10 RC1 · 纯代码三维摄影

[双档试拍](https://lance-baba.github.io/all-movie/v10-lab/) · [备用播放器](https://lance-baba.github.io/all-movie/v10-lab/frames.html) · [本轮实验](REPORT.md) · [技能](../../skills/cinematic/SKILL.md)

**候选范围**　同一套指令可在三套布景重建光照、按秒拍摄、检测细节退步，并自动选回原处理。支持这些布景已登记的运动路径。任意新题材仍要搭景和独立审片。这里没有正式放行功能。

## 可以直接交给另一位 Agent 的任务

> 在空目录完整检出 https://github.com/lance-baba/all-movie.git 的 cinematic-v10-rc1 标签，读 AGENTS.md 和 skills/cinematic/SKILL.md。先执行 lib/v10/movie.py 的 doctor、demo、verify，报告提交号、实际运行入口、54 帧校准结果和首条错误。不能通过就先修环境，保留原锁和原参照。通过后再做我的新题材，先验主体和静帧。没有审过的部分不能冒充旧片效果。

## 环境

在空路径用 Git 正常检出，保留符号链接。仓库已有 Embree 4.3.3 接口头文件及[许可](vendor/)。仍需系统运行库。参考环境为 Debian 13 amd64、GCC 14.2.0-19、OpenMP、libembree4-4 4.3.3+dfsg-1、fonts-noto-cjk 1:20240730+repack1-1、patch、Node 24.22.3、FFmpeg/ffprobe 7.1.5（libx264）、Python 3.12.14、NumPy 2.3.5、Pillow 13.0.0。Python 命令指向同一解释器。浏览器回归另需 Playwright 和 /usr/bin/chromium。一次冷启动建议预留 2 GiB 临时空间。外部图片、预制网格、Blender 与旧烘焙均不参与。

在有安装权限的 Debian 13 环境可用 apt 安装 g++、patch、libembree4-4、fonts-noto-cjk 和 ffmpeg，另备匹配的 Node 和 Python。纯 JavaScript 光照不需要 npm 包。使用环境自己的 Python 虚拟环境安装 `python -m pip install numpy==2.3.5 pillow==13.0.0`。本版按原版 -march=native 编译，参考 CPU 为 znver4。不同 CPU、字体、编译器和编码库可能产生不同指纹。**尚未认证其他机型**。不匹配时保存出错项、系统版本和产物，在单独新环境做独立基准复验。不要替换参考摘要。

## 从仓库根开始

```bash
git rev-parse HEAD
python lib/v10/movie.py doctor
python lib/v10/movie.py verify
run=$(mktemp -d)
python lib/v10/movie.py demo "$run/base"
python lib/v10/movie.py check lib/v10/trial.json preview --out "$run/base/preview"
```

- doctor 检查依赖、历史参照、主体、静帧与拍摄计划。verify 离线重算已存报告的选档与切点，不渲染。
- demo 在全新目录从头建立车库、庭院和车站，核准可执行文件及烘焙结果，拍 54 帧并逐帧解码。与 [calibration.json](calibration.json) 的连续 RGB 像素摘要一致才通过。不要移动缓存中的符号链接及配对的预览。输出为 `$run/base/preview/trial.mp4`。只需构建时可用 prepare，随后必须在同一缓存 shoot 原 trial.json 的 preview 做校准。
- check 还会重读逐镜采样、解码、核对证据及整条片的像素顺序。出现 HOLD 时从首个错误修起，不允许用其他引擎或旧视频填上空缺。
- 使用同一条计划另算 24 帧版。每次输出路径必须是新路径。实际耗时受并发负载影响。

```bash
cp lib/v10/trial.json "$run/take.json"
python lib/v10/movie.py plan "$run/take.json" production --fps 24
python lib/v10/movie.py shoot "$run/take.json" production --fps 24 --cache "$run/base/cache" --out "$run/take"
python lib/v10/movie.py check "$run/take.json" production --fps 24 --out "$run/take"
python lib/v10/test_v10.py -v
```

## 改一条镜头

只改自己复制的计划。按数组顺序剪接，时刻单位为秒。镜头拍摄范围是从 at 开始的 seconds 秒，peak 是镜内相对风险时刻。box 是左上至右下归一化坐标。持续至少半秒，必须同时落在 12 fps 和目标帧率的整帧边界。每个画面在曝光中心重新求相机与动作。每镜清空历史，不能把切点当作连续长镜头。

|set|camera|允许的 at 及终点|
|---|---|---|
|harbor|0、1、2、3|全局时间分别在 0–3.5、3.5–7.5、7.5–11.5、11.5–15|
|court|4、5、6|全局时间分别在 15–19.5、19.5–24、24–30|
|station|0 至 6|各自从 0 开始，时长上限依次为 16、3、3、3、4、3、2|

本轮实际渲染的是 [trial.json](trial.json) 中的三个片段。其余区间、30/48/60 fps 可生成计划，未在本轮逐一拍完。修改后先 shoot preview、check，再试拍 production。任何改动都需要新的片内检查。

## 改一处布景

```bash
python lib/v10/movie.py new-study workshop
# 先改 lab/workshop/WORKSHEET.md、yards.h、facade.h 和必要的局部资产
python lib/v10/movie.py layout workshop "$run/workshop"
```

生成的是[真实车库与庭院](../../lab/carriage/)的可编辑副本，共用原曲面车、着色器与场景生成器。独立锁定后出两张 640 像素内部取景图。再修改时另开新名，保留原轮次。没有复制用户许可、历史评语或旧结果。新题材在[主体验收](../v10rc/quality/)、[静帧与内审](../v10rc/street/)、[动态接入](../v10rc/)通过之前不得加入三景白名单。完整制作和入库仍遵守[技能](../../skills/cinematic/SKILL.md)。
