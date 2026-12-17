# 《惊鲲》天河动态试验 · HOLD

上方原版，下方新版。两段均按原片帧号对齐。动图循环 3 秒。

![振翅瞬间上下对照](compare.webp)

[原速和半速对照 MP4](compare.mp4) · [只看新版](motion.mp4) · [静帧与代码](README.md)

原片第 182 至 252 帧，每隔两帧取一帧。新版按原相机重新渲染 36 帧，640×360，每像素 4 次采样，12 fps，无声。上方从旧版 720p 试映文件缩小，压缩和采样有差异，只比较运动与轮廓。对照文件用 24 fps 重复帧承载原速及半速回放。

逐帧检查发现，第 208 到 214 帧水幕弯折最快，右侧直角感减弱，雾仍遮挡左侧分流。第 242 帧右上水尾扁平，缺少独立脱离主体的水滴。未见整股水瞬间消失。36 帧均不同，侧边区域帧差峰值在 212 帧，含灯、相机和雾的变化，不能证明水面无闪烁。正式画质和连续 24 fps 仍需验证。

按 README 构建后在本目录执行以下命令。最后一步需原版试映 MP4，SHA256 为 dafbb318fec279ed58b8cb4a5ae6c24e6ed3a358aad5e261c0b05f2fc6d07754。

```bash
bash motion.sh "$d/build/heaven" "$d/motion.mp4"
python inspect_motion.py "$d/motion.mp4" > "$d/motion.csv"
bash compare.sh /path/to/wake.mp4 "$d/motion.mp4" "$d/compare.mp4"
```
