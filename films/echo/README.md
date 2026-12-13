# 两短一长

[手机播放](https://lance-baba.github.io/all-movie/echo/) · [镜头表](timeline.json) · [逐镜检查](REVIEW.md) · [交付清单](edition.json) · [上游场景标准](../../lab/atlas/README.md)

车站拆除前夕，女儿来取父亲的遗物。空荡荡的站台上，皮箱从里面敲出了他们的暗号。

[![西河站](review/E03.webp)](https://lance-baba.github.io/all-movie/echo/)

片长 3 分 12 秒，38 镜，2∶1。环境叙事，配原创声音、音乐与可关闭的第一人称文字，无真人对白或配音。建议戴耳机，从较低的音量开始。

## 两种播放方式

- **3D 正片**。使用 WebGL 2 直接绘制三维布景、道具、倒影和活动光源。桌面内部画幅 960 × 480，触控或窄屏 640 × 320。以音频时钟定位到 24 fps 时间线，慢设备会跳过中间帧，无法保证所有设备持续 24 fps。
- **省电分镜**。使用相同的声音和字幕，按进度载入 48 张渲染画面。保留关键状态，省略连续运动。可以中途互切。页面隐藏后暂停，按左右方向键跳 5 秒。网页全屏不可用时采用页内铺满。
- GitHub Pages 托管入口和素材。网页按需读取同目录脚本、几何参数、纹理与音轨，需要通过 HTTP 打开。未编码整片视频。

## 制作与复用

[AM-05.1](../../lab/atlas) 的既有基准来自提交 2e58aad。build.py 先校验全部上游锁，再在构建目录组装本片独立版本。保留站台和设备层的结构、世界尺度、两次散射近似、基础材质及影调。每镜的时间、运镜、视线、字幕和敲击响应在片内定义。新片没有使用加油站或汽车资产。

| 模块 | 用途与边界 |
| --- | --- |
| story.py、timeline.json | 直接给出机位、目标、视场角、时间和叙事点，使用绝对秒数。镜长与事件不受旧试验片场 6 秒限制 |
| direction.js | 根据时间计算表针、箱扣、阀轮、日期、号码牌、来电和轨道水面。切镜或拖动后无需播放前面的镜头 |
| window.js | 楼梯间观察窗与接触痕迹。仅针对本片的固定门板和机位 |
| sound.py | 固定种子生成环境底声、金属和木质敲击、脚步、水声、铃声、配乐和混响。音频不依赖外部录音 |
| player.js | 两种模式沿用同一音频时钟、播放位置与字幕。三维模块只在需要时加载 |
| paths.py、shoot.py、package.py | 相机路径抽查、浏览器渲染采集、分镜打包、时间和交付摘要校验 |

为降低实时成本，本片反射使用半分辨率，减少空气与接触采样，触控模式关闭 MSAA 并使用较小主光阴影图。保留原始静态间接光缓存，手电、活动搭扣、观察窗、洪水和手机等局部变化没有重新计算反弹。水面是受时序控制的带位移网格、泡沫和近似平面反射。界面上的时间与铭牌用画布绘制到三维物件上。动态阴影与原片场的静态光照可能轻微不一致。

共享层未修改。这些新功能留在电影分支中，未升为正式共享资产。新的洪水、手印和来电都只在单一地点拍摄，需要在另一布景复验。真实手机持续帧率、温升及第三方独立审片待测。

## 重建

使用 Python 3.12、Node 24、FFmpeg（含 libmp3lame）、Chromium 和 [依赖清单](../../lab/atlas/requirements.txt)。中文系统字体会影响布景文字。先克隆本分支的完整仓库，进入 films/echo。以下流程将本片输出到 dist/echo，不修改上游。

```sh
python -m pip install -r ../../lab/atlas/requirements.txt
python story.py
python paths.py
python sound.py
python export_storyboard.py
python test_player.py lite final
python test_player.py live
```

export_storyboard.py 仅采集审片与分镜需要的画面。时间线正片由浏览器实时渲染。shoot.py 的第二个及后续参数是从 1 开始的镜头序号，小数部分指源镜头内的时间比例，整数默认取 63% 处。已生成音轨和分镜后，单独运行 python build.py 可更新网页和三维代码。修改画面后需要重拍对应分镜并运行 python package.py。正式打包校验所需帧、时间、机位和音轨。浏览器跨平台存在噪声和字体差异，清单摘要用于核对当前交付。

## 素材

[Three.js MIT](../../vendor/LICENSE.txt)。[Poly Haven CC0](https://polyhaven.com/license) 的 Damaged Plaster、Blue Plaster Weathered、Rusty Painted Metal 来自 Amal Kumar，Concrete Floor Damaged 01 来自 Rob Tuytel。沿用项目压缩后的底色、法线和粗糙度。[纹理来源](../../lab/studio/maps/sources.json)。其余场景、标牌、故事、动画和拟音由本项目生成。
