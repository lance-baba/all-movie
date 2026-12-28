# 《只卖不租》动作修订版

竖屏原生 720 × 1280。保留 60 秒、每秒 12 帧、26 个镜头、原版 19 句试读和音效。单片预览。未注册新的共享引擎特性，使用原有的室内光场与系列人物。旧版在 ../sofa-trial。

- 开头及 18 秒拎机按提手朝向和负重改变手腕倾角。回抽时虎口随吸嘴纵轴旋转，四指在握把下侧收拢。
- 24.5 秒起，两只手先后贴上靠垫上缘，手腕在靠垫局部坐标中随抬起和倾斜一起运动。修正了左袖端面朝镜头的问题。
- 50 秒电梯口，外手包住左右侧边，内手抵住背面。两人握点错开，迈步时高低起伏略有先后。门楣处先抬、受阻、回落，结尾保留两人的探头动作。
- 动作由骨架与物体定位驱动，手指对布面的压力和垫子的回弹是动画近似。商业使用前核实试音许可。未作真人和真机审片。

## 复现

从本目录执行，依赖原试片同一套已校验的沙发与电梯布景、Embree 4、OpenMP、Python、FFmpeg 和 Noto Sans CJK SC。另存已有输出后再重拍。

```bash
export D=/workspace/scratch/sofa60-set B=/tmp/sofa-hd CPLUS_INCLUDE_PATH=/tmp/headers/usr/include PYTHONPATH=/workspace/longtake OMP_NUM_THREADS=4
bash build.sh
ADAPT=1 python -B shoot.py checks 8 117 228 297 300 304 308 631 719
ADAPT=1 python -B shoot.py movie
python -B review/inspect_movie.py
python -B review/mobile.py
python -B review/check_delivery.py
python -B ../../skills/cinematic/gate.py . preview
```

手机模拟检查使用系列私人放映页 /sofa-720/ 和指向本机网卡的 3000 端口，网页和下载文件需事先在该服务中登记。完整原声比较见 review/audio.json，分镜复核见 review/frames.jpg，字幕见 review/dialogue.jpg。
