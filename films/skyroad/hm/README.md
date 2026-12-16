# 踏风 · 开源头颈网格试验

基于 ea8be23 的内部试验。三景校准通过。未通过真人特写内审，未发布样片、替换线上角色或修改正式技能。保留原有 Embree、眼球着色、发束、服装和镜头。新增外部 CC0 几何数据，仍由代码完成变形与渲染，无需 Blender 或 MakeHuman 应用。

## 检查方法

- 使用原 testlook.cpp，每帧 800×400、4 采样。原人物、青年和年长脸型各拍三种光线 × 三个角度。关闭 HM08 后的三张拼图与上轮保存的三张原图逐字节相同。
- 两个年龄形态分别表演转眼、转头、抬眉、眨眼和微笑。每段 3 秒，24 fps。两者是同一组基础数据的年龄变化，跨不同骨架和不同身份的迁移仍需验证。
- [第一次测量](raw-motion.json)与[修正后](metrics.json)均读取逐帧实际顶点，扣除头部整体运动。取第 18、29、65 帧相对第 0 帧的区域最大位移。区域按青年静止坐标选定，具体范围见 audit.py。blink 同时包含抬眉残余。相同位移说明程序共用了动作，无法证明表演自然。distinct 为完整解码后不同帧的数量。
- 接入初版的唇色边界呈方形。现按光线命中点插值回静止嘴唇位置，随脸型和表情变形。首次动态试验发现脸颊联动太弱，年长形态转头时穿领。第二次增加左右稍有不同的提颊，减小嘴角拉力，收窄下颈。后者是这套服装的局部修正，未做通用碰撞。

## 复查

从仓库根目录按上一层说明装好 C++、Embree 4、FFmpeg 和 NumPy，使用小端机器。每个进程仅支持一个角色。HM_AGE 为 0 到 1 的插值。网格包可离线运行。

```bash
export D=$(mktemp -d) OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
python lib/v10/movie.py demo "$D/cal"
bash films/skyroad/hm/study.sh
# 另选空目录复测未修正的表情与颈部
D=$(mktemp -d) HM_RAW=1 bash films/skyroad/hm/study.sh
```

## 数据和许可

[MakeHuman 资产说明](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/LICENSE.md) · [CC0 原文](LICENSE.ASSETS.md) · [来源版本与 SHA-256](source.json)。原始资产署名包括 Data Collection AB、Joel Palmius、Jonas Hauquier、Manuel Bastioni。只使用网格与形变数据，未引用应用代码。下游自选素材仍需逐件核对授权。

pack.py 从 base.obj 及两个年龄、15 个表情目标中抽取 4305 点、4278 个四边形和九组形变，压缩为 hm08.npz。bake.py 对所有形态用相同权重细分一次，得到 17165 点和 17112 个四边形。需要核查源数据时在单独目录运行以下命令，联网下载或读取已缓存的原始文件。

```bash
h=$PWD/films/skyroad/hm
(cd "$(mktemp -d)" && python "$h/fetch.py" && cmp hm08.npz "$h/hm08.npz")
```

字节比较依赖相同 NumPy 与压缩库版本。源数据校验先于提取。

## 内审结论

两版各 144 帧均可解码。微笑时嘴角峰值 7.012 → 5.697 mm，脸颊 0.655 → 3.000 mm。抽查转头帧，原先穿出围巾的肤色块已消失。耳廓和颌面比旧造型可信，逆光下仍有蜡感，眉毛边缘偏硬，闭眼缺少睫毛和眼睑厚度，后脑发束与头皮分界明显。暂保留为试验分支。下一轮优先在同一机位比较眼周和皮肤材质，另用独立脸型测试迁移，暂不扩展到全身。
