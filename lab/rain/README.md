# 雨夜公路 · 双场景试验 01

沿江明洞与跨海高架各 6 秒，均为无声、实时 3D。两处采用不同道路结构、光源间距、色温、雨区和机位，共用相同的车、行驶轨迹、水面、反射和后期。实验分支不修改正式版本。

| 场景 | 2.64 秒 · 前机位 | 4.75 秒 · 刹车后 |
| --- | --- | --- |
| 沿江明洞 | ![明洞车头](review/tunnel-2.64-.jpg) | ![明洞制动](review/tunnel-4.75-.jpg) |
| 跨海高架 | ![高架车头](review/bridge-2.64-.jpg) | ![高架制动](review/bridge-4.75-.jpg) |

## 复现

在仓库根目录运行。只打包需要 Python 3.10+ 标准库。输出 dist/rain/index.html，可直接用支持 WebGL 2、浮点颜色缓冲、import maps 和 DecompressionStream 的现代浏览器打开。使用网页下载按钮时，同目录需另存该文件为 rain.html。自动测试用 Linux、系统 /usr/bin/chromium、Pillow、NumPy 和 Playwright。

```sh
python lab/rain/pack.py
python lab/rain/contact.py
python lab/rain/verify.py
python verify.py
```

最后一条复查旧渡船样片。雨夜测试生成的文件放在 dist/rain。原始实验结果在 [review/report.json](review/report.json)。脚本以无沙箱 Chromium 断网运行，仅对可信本地代码使用。

## 复用边界

| 模块 | 实现和使用条件 | 看什么 |
| --- | --- | --- |
| sets.js、shared.js | 米制，Y 向上，Z 正向行驶。程序布景、路灯、灯距、雾与布景材质。明洞只有迎雨侧开放 | 前后切镜及掠过灯具时的光照连续性 |
| road.js | 平路上以世界坐标固定沥青、标线和水膜遮罩。以路面为对称平面，按当前车位和灯位重绘 HDR 镜像，波纹与粗糙度改变反射采样 | 积水中能否看出车和灯，标线是否打断倒影，水花是否来自轮胎 |
| car.js | 同一外壳的不同材质槽，解析光带、掠射反射、明暗漆层、玻璃、轮毂及橡胶。轮心和材质编号仅适用于本车 | 过灯时的高光，制动灯和地面红光是否同步 |
| lens.js | 线性 HDR、分离式柔光、高光压缩、色调、暗角与细颗粒。独立于旧版人物镜头 | 切换后期，检查灯芯是否过曝，暗部是否保留层次 |
| engine.js | 当前时间决定位置、轮转和相机。3.25 秒切镜，3.75 秒起减速。两场共用着色器和渲染通道 | 切景后回到同一时刻应可重现 |

新增场景时在 sets.js 注册灯和雾参数、构建布景，并注册播放器按钮和测试。更换车要重做材质映射、车灯位置、轮心、接地和车影范围。建筑和路面照明采用解析近似，水深是程序遮罩。没有流体求解、轮胎形变、车内人物或完整光线追踪，尚未验证弯道、坡面和其他车型。

## 验收记录

每处抽 12 帧，含相邻帧、切镜和制动。对两个机位分别关闭雨、积水、车辆材质和后期，共 16 对。报告的 MAE 表示 8 位通道平均绝对差，确认模块产生影响，不代表美术评分。检查了明洞与高架往返复现、播放与暂停。轮胎检测从网格逐度取最低点，四轮的平路误差范围为 −0.094 至 +1.444 毫米。

试验阶段应在目标设备看完整动态镜头。留意细线闪烁、轮胎旋转混叠、洞外雨幕可见度及水花体积感。只有两个场景都通过技术和视觉检查后，才把相应模块移入正式库并更新基准帧。

## 素材与许可

外壳衍生自 [Car Concept](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/CarConcept)，Eric Chadwick，© 2024 Darmstadt Graphics Group GmbH，[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。上游基于 Unity Fan 的 CC0 模型。car.gz 只保留筛选后的几何、法线、材质槽和索引，去除内饰与原贴图，校直前轮、量化并压缩。演示图含该模型。原厂商与 Khronos 未对本项目背书。Three.js 使用 [MIT 许可](../../vendor/LICENSE.txt)。

重新转换时安装 numpy 与 scipy，从上游下载 CarConcept.glb，在本目录运行 python bake.py /path/to/CarConcept.glb。原文件 SHA-256 为 c272098089d78c5cd9fd9f24ff50ee8acf8d932c55f2d55fc10adb6c8998966b，转换器依赖该文件的节点索引。
