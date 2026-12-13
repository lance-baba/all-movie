# 二十天后见 · 混合剪辑试片

[播放](https://lance-baba.github.io/all-movie/hybrid/) · [省流](https://lance-baba.github.io/all-movie/hybrid/?lite=1) · [静态版](https://lance-baba.github.io/all-movie/twenty/) · [三维版](https://lance-baba.github.io/all-movie/gongga/) · [逐镜记录](review/REVIEW.md) · [混合剪辑 1.0](https://github.com/lance-baba/all-movie/blob/hybrid-edit-v1.0.0/skills/hybrid-edit/SKILL.md)

“背包找到了。人呢？” 观众先看到泥里的扣具，在问出“人呢”时看到头灯下拿着对讲机的人。直到两个多月前的告别、暴雨和两轮搜寻连起来，观众才知道那句普通的告别意味着什么。

## 剪辑取舍

| 比较项 | 上一版 | 本版 |
|---|---|---|
| 180 秒内的镜头数 | 37 | 58 |
| 平均每镜 | 4.86 秒 | 3.10 秒 |
| 背包作为独立物件 | 10 镜，共 48 秒 | 2 镜，共 6.375 秒 |
| 夜间搜寻 | 主要看灯光移动 | 队列上坡、观察断木、俯看扫灯、远景撤离 |
| 进山 | 立体地形上出现扩散圈 | 首日行程用实线，之后计划用虚线，目标以空心圈标明 |

按旧片 G01、02、05、10、27、28、29、30、32、34 计数。新片 H01 的 39 帧让观众看清那是什么，H44 的 114 帧让观众看清它在整片山坡上有多难找。两次均取自静态版，删去了绕着背包转的三维镜头。行人背着的装备、包内物品和图示标签不算独立背包镜头。

- 00:00–00:14.5 先给线索和提问，接头灯、队列、峡谷。一次近景后马上转向人的行动。开头是倒叙。
- 00:14.5–01:08 告别时手的位置在画面右边，片尾保留相同的人、衣服、环境和手势。路线从左向右展开，实线只到两岔河营地。俯看负重行走后用帐内外两幅情景图表现过夜。云层盖住山脊时结束已知行程。
- 01:08–01:25.5 初剪误把岸边搜救队提前放在报警前，复剪改为被水淹没的路。重拍三处河面，调整泥沙颜色、泡沫形态和视角。近景的静态水花只承担环境交代，连续水流由程序生成。
- 01:25.5–02:00 山外的静默电话接山里移动的灯。夜间从队列切到断木，河对岸的两个人只出现一次。用雨窗和队伍渐远的镜头放缓时间。
- 02:00–02:40 回到同一处峡谷，这次有了日期和地点。相机与物品给出新的问题。第二次进山使用白昼、拉开间距的队伍、查看石缝的近景和升高的俯拍。放弃根据物品猜测具体事故。
- 02:40–03:00 熟悉的山路和挥手再次出现，告别时不切回背包。片尾保留事实范围。

## 材料与局限

[取材记录](../twenty/README.md)和[原讲述](https://www.bilibili.com/video/BV1imaN6tEK3/)仅支持片中叙述的范围。未独立核实事件、实际路径或后续结果。没有使用原视频的声音和画面。山峰、人物、衣物、日期内的具体天气和照明、物品陈列、救援行为、搜索半径均为情景示意。没有复刻当事人形象或声音。时序图按故事顺序排布，点位未配准地理坐标，不能据此定位。

本片从 [三维分支](../gongga/README.md) e01ed7c 继续，沿用 AM-05.1 的时基、比例、部分影调与固定种子。三维分支记录了 [Mapzen 地形](https://github.com/tilezen/joerd/blob/master/docs/attribution.md)、[Poly Haven CC0 岩石贴图](../gongga/maps/source.json) 和开源 Kokoro 中文模型的来源及许可。本版的地形示意图以 512 × 512 区域高程为基础。登山局部布景另行生成，非实测山路。

| 编号 | 形式 | 镜数 | 秒 |
|---|---|---:|---:|
| P | 静态合成，沿用静态版底图并新增 80–88 九幅本片生成的 AI 情景图 | 30 | 83.375 |
| G | 原三维片的山体、云雨及重拍的三个水面镜头 | 16 | 56.75 |
| W | 骨架驱动的独行和搜索队远景 | 8 | 24.375 |
| M | 三维区域地形叠加二维动态示意图 | 4 | 15.5 |

- 行走测试固定镜位和时刻，只改变步态及其关联的头灯位置。[夜雨关](review/4off.webp) / [夜雨开](review/4on.webp)，[白昼关](review/7off.webp) / [白昼开](review/7on.webp)。两处重复渲染相同状态逐字节相等。像素差只证明动作生效。初稿的俯视边缘漏底、脚底过亮和石块高光过硬已调整。
- 人物仍是简化的远景骨架，膝部用双段求解，脚按坡面高度落地，没有逐块石头的碰撞、面部表演和完整穿戴模拟。新远景使用独立雾光和单帧采样。侧面队列的步态仍偏整齐。水面用顶点和纹理模拟，浪峰有时偏碎，三维与静态画面的质感仍有落差。
- [旁白](script.json) 使用 Kokoro-82M-v1.1-zh 预设男声 zm_011。用 SenseVoice 回转写 35 句后修订两处，仍有同音字和个别误识，专名以字幕为准。没有做真人全片实时听审、独立观众测试或 iPhone 真机长播。
- 本片为混合剪辑 1.0 的首部基准片。选镜与验收流程已经定版。两种照明下的行走和水面效果仍为单片实验，跨题材复用待验证。

## 复现

沿用[三维版的安装说明](../gongga/README.md)，从当前目录执行。先在环境变量 KOKORO 中填写已解压的模型目录。可以直接使用上一版已有的无字分镜文件作为 BANK，此时跳过 shoot.py。中间帧率统一为 24 fps，分镜编号参数从 0 开始。

```sh
set -eu
OUT="$(mktemp -d)"
BANK="$(mktemp -d)"
(cd ../../lab/atlas && python film.py example.json --test)
python plan.py
(cd ../gongga && python bake.py "$OUT/bake")
ln -s "$OUT/bake" "$BANK/bake"
(cd ../gongga && python shoot.py "$BANK" 960 2 3 8 12 13 14 15 22 25 30 32 35 36)
python ../gongga/voice.py "$KOKORO" "$OUT/speech" 60
python mix.py "$OUT"
python relief.py "$OUT"
python flood.py "$OUT"
python ridge.py "$OUT" preview
python ridge.py "$OUT" test
python ridge.py "$OUT" render
python compose.py "$OUT" "$BANK"
sh finish.sh "$OUT"
python report.py "$OUT"
ffmpeg -ss 0.74 -i "$OUT/take01.mp4" -frames:v 1 -quality 90 "$OUT/poster.webp"
cp index.html "$OUT/"
```

只有 index.html、poster.webp、hybrid.mp4、lite.mp4 需要部署。播放器使用浏览器原生 HTTP Range。静态图、实验镜头、上游渲染与图形覆盖层均在源分支中留存。代码锁检查上游文件，跨版本修改着色器时须同步检查 relief.py 和 flood.py 中的替换点。

## 交付核验

两个 H.264 / AAC 文件均完整解码为 4320 帧，音画各 180 秒，综合响度 −15.6 LUFS，真峰值 −3.7 dBTP。完整版 960 × 480，43,236,067 字节。省流版 672 × 336，11,747,579 字节。[文件校验值](review/SHA256SUMS)。检查 58 镜首中末帧并对 57 个切点各取前后六帧计算变化。390 × 785 的 Chromium 视口测试了从省流版直接跳到 30 秒、81 秒切完整版、171 秒切回省流版。移动设备上建议横屏看地图标注。
