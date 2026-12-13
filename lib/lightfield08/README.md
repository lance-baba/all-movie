# Lightfield 08 · 共享候选模块

源自[8ea895e](https://github.com/lance-baba/all-movie/tree/8ea895edf49f36720f4792c62f1f6598ebcdf90a/lab/lightfield)。本目录抽出可调用的求解器和室外光照函数。候选状态允许实验接入，尚未批准为所有类型影片的定版画质。

## 如何接新布景

1. 把 transport.js 与场景放在同一个 JavaScript 作用域，提供 Math 的 min、max、abs、floor、sqrt 和返回九个标量的正交基函数 basis。旧布局可直接调用 lightGrid(mesh,id)(sun)，id 依次为石殿、海岸、浴场、机房。旧场景依然从原提交加载原有光照、镜头和材质。
2. 对新布局调用 `const solve=probeGrid(mesh,layout)`。使用非索引 Float32Array 三角形，顶点前 3 项为米制坐标。stride 为每顶点浮点数，color、material 为从零计的偏移。skip 列出透明或可动物体，emit 只指定真正供光的表面。新布局走日光分支，不带旧机房的局部光源。室内请用原机房路径验证灯光。
3. size 是三轴格数，origin 是世界原点在体素空间的位置，step 是米每格，scale 为太阳可见性加速网格格数每米，160 格居中。按实际场地选覆盖范围，观察超界漏光。每次改变几何、反照率或布局都重建 solve。太阳方向改变后用单位向量重新求解 `solve(sun)`。输出 RGBA8 体纹理，三线性、边缘夹紧，RGB 为开方后的间接光，A 是天空可见度。
4. atmosphere.js 提供 GLSL 字符串 atmosphere08。调用方先声明 sky.js 中的 eye、sun、grain、shadeMap、sunlight 和 shadowCoord。绑定 volume、gridOrigin、stepSize 和 fx 三项开关。irradiance 返回线性反弹和天空可见度，scatter 按世界单位步进，weather 用米制投影叠加多尺度变化。以 [sky.js](../../films/lanchuan-08/sky.js) 为接线示例。室外散射从 V08 思路缩至 10 次采样，材质为新实现，玻璃环境反射仍为近似。
5. 在至少两处真实布景做开关复验，保留逐镜、全速和源版本证据。参见[验收流程](../../skills/cinematic/SKILL.md)。同一城市内的公园、厅前与桥面不能证明所有题材等效。

## 回归

在仓库根目录运行下列命令。需要本地存在 lab/lightfield-08 的历史提交。验证范围是四处原布景光照体的全部字节，未比较最终着色，也未验证手机性能。

```sh
base=$(mktemp -d)
for file in world.js baths.js transport.js; do
  git show "8ea895edf49f36720f4792c62f1f6598ebcdf90a:lab/lightfield/$file" > "$base/$file"
done
node lib/lightfield08/regression.mjs "$base"
python skills/cinematic/test_gate.py
```

[回归摘要](../../films/lanchuan-08/review/probes.txt) · [六个新机位](../../films/lanchuan-08/review/switches.json)
