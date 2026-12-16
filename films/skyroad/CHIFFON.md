# 踏风 · 衣料试拍第三版

[第三版](https://lance-baba.github.io/all-movie/weightless/chiffon/) · [第二版](BREEZE.md)

本轮只测试衣料和肩部联动。保留前一版的七个镜头、配乐、皮肤、头发、围巾和山谷。试拍为 800 × 400、24 fps、4 采样，12 秒。通过 CHIFFON 编译开关隔离原版。

- 第 4–6 秒，肩部随张臂轻微抬起。肩头与袖管共用连续网格。胸前的两层交领跟随上衣表面起伏，腋下至腰带的斜褶根据抬臂幅度变化。
- 第 6–8 秒，袖身以手臂为支撑，靠重力方向区分上缘和下缘。袖口随风变化的时间最多落后 0.33 秒。袖口仍跟随手腕，延迟只施加在布料形状上。
- 第 8–10 秒，检查手臂向后收拢时的轮廓、肘弯与衣襟。蓝色衣料使用随法线和视角变化的柔光，非完整丝绸纤维模型。
- 衣料采用受姿态和风影响的参数曲面。上衣和袖子仍是分片搭接，未做全身布料自碰撞。头部遮挡取样无法检测衣料互穿。本轮仍为过程稿。

## 复拍

依赖见 [原片说明](README.md)。使用原配乐缓存或由脚本生成。

```bash
set -e
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v10/movie.py demo "$D/cal"
bash films/skyroad/chiffon.sh
bash films/skyroad/chiffon-compare.sh /path/to/previous/take.mp4
```

将 chiffon.html 作为 index.html，与 take.mp4、poster.jpg、compare.mp4 和 both.jpg 放在同一目录，第二版在相邻的 breeze 目录。

本次校准三景输出 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。逐帧日志与第二版一致，核对了机位编号、脸宽、下颌宽、环境遮挡采样与时间。上下对照取第 120 至 215 帧，裁切相同区域，不做调色。收臂阶段宽袖与后摆局部重叠，边缘辨识仍有限。
