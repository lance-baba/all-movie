# 欢迎光临 · 三维动态分镜

[22 秒带声音](https://lance-baba.github.io/all-movie/weightless/welcome/?v=2) · [无声版](https://lance-baba.github.io/all-movie/weightless/welcome/blind.html?v=2) · [选题批次](../../skills/story-direction/panel/run01/)

纯代码叙事预演，360×640，12 fps，264 帧。独立于 V10 正式收片。当前进度为选题、分镜、盲审和手机试映。没有代签真人、正式静帧和成片批准。未将新动作纳入正式库。

## 从选题到试剪

保留固定的红意见箱、蓝袖顾客、红袖店员和橙色工具作为定位依据。第一版试镜的店员面部太像玩具，最终用受理章代替点头。观众看到顾客递工具，才能理解最后是他亲手帮对方封掉唯一的投递方式。背景里用店名和菜单建立地点。结尾让梯子先走，图标后揭晓。无对白，所有音效和配乐由代码合成。

- 基于 419d4ff，V10 doctor、全新 demo、verify 和 cinema/verify 运行通过。校准三景 54 帧摘要 526fddf61484521a2f5f8d22744d3e0ccab14e2f3c2750d7cba47a93147b8a42。此摘要只对应校准片。
- 使用 Daylight 的 model.h、light.h、Embree 建模与相交、遮挡及 film 曲线，另写分镜着色器。每像素 3×3 主采样，近似遮蔽与方向光。没有完成正式版烘焙、资产验形和 V10 放行。纸张折叠用顶点插值，手部为预演模型，螺丝刀和手指接触仍需细化。
- [初剪](review-first.json)与[修订](review.json)由两位未读剧本的独立模型分段看片，分别每秒抽 3、4 帧。两者在 15.5 秒都提前预测箱子会挪低。第二次指出螺丝刀来历不明。两次均建议减少末尾停留，真实节奏仍待反馈。
- [复核](audit.json)检查解码、时间、音轨、纸飞机沿投口平面的抽样和抽出后再降低的余量。数值只对应本片公式，不能证明所有模型没有相交。初版抽纸过早下移，修订只重算 72–86 帧，FFmpeg framemd5 核对其余 249 帧一致。主渲染约 94.3 秒，局部更新约 5.9 秒，均不含准备和后期。[触屏测试](mobile.json)为 Chromium 模拟，非真机。

## 重做

按仓库环境准备 GCC、Embree 4、Pillow、Noto CJK、SciPy、NumPy、FFmpeg 与 Playwright。从仓库根运行以下指令。新目录从头生成修正后版本，局部剪辑的编码摘要不会和全量重拍完全相同。发生变化时重审。

```bash
set -e
export D=$(mktemp -d)
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
d=films/welcome
python lib/v10/movie.py doctor
python lib/v10/movie.py demo "$D/cal"
python lib/v10/movie.py verify
python skills/story-direction/gate.py plan "$d"
bash "$d/build.sh"
bash "$d/look.sh"
bash "$d/roll.sh"
bash "$d/finish.sh"
python "$d/audit.py"
python "$d/mobile.py" "$D"
```

retake.sh 只用于本次初版分组编码，依赖 D/old/A.mp4 的第 72、87 帧都是关键帧。初版保存在 gh-pages 提交 e6109f4 中的 weightless/welcome/blind.html 内。最终试映 A.mp4 可由当前 blind.html 中 unpack 调用的 Base64 参数解出。检查 sha256 后运行 gate.py review。handoff 在取得真实试映意见、人工原速复核和导演签核前应继续拦截。
