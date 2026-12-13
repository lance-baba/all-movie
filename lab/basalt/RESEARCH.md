# 从公开参照到北廊实验

问题是上轮三个场景继续加细节后，普通尺寸下几乎看不到进步。此次用新布景检验一个判断。观众能同时看到远景、背光柱面和积水时，三处能否共同说明光从哪里来、走了多远，比继续增加装饰件更值得试。

## 一、两个来源，各自说明什么

[petergpt/cpp-3d-styles](https://github.com/petergpt/cpp-3d-styles) 在本次查阅时列出 630 个风格示例、15 部较长作品。[制作指南](https://github.com/petergpt/cpp-3d-styles/blob/main/skills/code-to-video-cpp/SKILL.md) 提倡把技法迁到新题材，保留已通过的工作。最值得看的是同一部片在不同尺度选取不同求解方式。[《離海十二步》](https://github.com/petergpt/cpp-3d-styles/tree/main/films/twelve-steps-from-the-sea)的整片和 Linux 单镜预览也有不同运行条件。这里做源码阅读，没有声称在本机跑完原片。

|查阅位置|具体观察|本实验的处理|
|---|---|---|
|[夜市](https://github.com/petergpt/cpp-3d-styles/blob/main/films/twelve-steps-from-the-sea/market/market.cpp)|灯各有遮挡信息，考虑反射街景，湿润果皮的高光和底色分开处理。|石材按世界尺度求风化、潮线与表面起伏。薄湿层和能看见水底的积水有各自响应。|
|[海面](https://github.com/petergpt/cpp-3d-styles/blob/main/films/twelve-steps-from-the-sea/skyline/water.h)|细波随观看距离减弱，倒影来自场景。|从高度场求斜率，按距离收细波。浅水向上追踪场景，向下按折射方向相交水底。|
|[贝壳](https://github.com/petergpt/cpp-3d-styles/blob/main/films/twelve-steps-from-the-sea/shells/transport.metal)|毫米尺度的顶点接收光，两个单位光源分别缓存，多次收集时区分直射与反射。|中庭采用空间采样，分开存可见天空和表面返回量。缓存形式、空间尺度与原作均不同。|

[Dimillian 的原帖](https://x.com/Dimillian/status/2131676819099361417) 介绍了从独立实现全局光照出发的 [Afterlight 公开演示](https://afterlight-piscine-des-ormes.openai.chatgpt.site/)。本轮对 30 秒视频抽取 12 帧重看，并阅读演示页下发的[浏览器模块](https://afterlight-piscine-des-ormes.openai.chatgpt.site/assets/index-BLxaPeae.js)。模块名称可能随部署改变。二者证据分开看。

* 约 0 至 5 秒，泳池高窗的亮部、空气里的光和池边的反射能互相解释。约 8 至 11 秒，换到较窄空间仍能读出遮挡。
* 约 14 至 22 秒，手电扫过墙面、纸张和管件。剥落边缘、残胶、旧纸和管道有不同尺度和反光。即使没有大片光束，物体也有历史。这个标准是北廊近景仍欠缺的地方。
* 最后几秒，低机位的接缝、损坏的围护和地面反光提供很强的尺度线索。
* 公开模块可见六向环境采样、光照图的局部变化、半影处理、按材质区分高光，以及对水中和空气中散射的分段计算。可核对的资源路径有 `/light/irradiance.webp`、`/light/specular.webp`、`/surface/weather.webp`、`/surface/weather-n.webp` 与 `/surface/traces.webp`。

资源路径只能证明演示运行时使用的数据类型。无法由此认定其全部资源的生产方式、推理成本、离线耗时，或原帖录屏与当下站点完全同版。没有把参照代码、贴图、视频帧或模型打包到本项目。

## 二、北廊怎样检验这些判断

三维场景包含同一条视线上的开敞天空、多层枝叶、反光浅水和背光厚墙。单改颜色很容易得到明亮橙树，却难以让倒影、墙上受光和林子里的能见度同时成立。

1. 用同一网格重拍库内日光入口，材质映射到现有石料、树皮和叶片。整体对照包含天空、太阳强度、材质、介质和成像差异。它能比较两套结果，不能归因给单个算法。
2. 实验入口里独立关掉六项计算，保留机位、太阳、曝光、几何和主采样种子。比较阴影里的内拱、被照亮的树叶、积水、门外树线。观察记录见 [REVIEW.md](REVIEW.md)。
3. 转到侧逆光，另从水边拍暗阶，检查换角度是否破坏空间关系。三个角度都属于同一个布景。本轮没有检验运镜时的稳定性或第二个题材的复用性。

如果后续决定继续，先用缺少逆光和雾气的漫射日光检验旧墙、石阶和植物的特写，再决定是否做另一布景。第一眼依赖强光的效果很容易在新片里失效。
