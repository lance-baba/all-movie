# 晴窗客厅

[打开 360° 环视与 12 个机位](https://lance-baba.github.io/all-movie/sunroom/) · [原 C 版对照](../party-room/) · [拍摄单](WORKSHEET.md) · [复核](REVIEW.md)

![从入口向转角窗看](views/sunroom.jpg)

## 空间和陈设

以米为单位，Y 向上，主摄朝 −Z。室内约 7.4 × 5.5 米，天花高 3.5 米。日常全景在 (0.05, 1.4, 1.53) 拍摄。网页支持拖动、方向键、滚轮和变焦按钮，窄幅图标可切换 9∶16 取景。环视改变朝向和视场角。其他观察位置由离线三维摄影机渲染，网页不提供漫游。

|区域|位置和物件|建议使用|
|---|---|---|
|沙发主景|后墙 z = −2，沙发中心约 (−0.27, 0, −1.35)。靠垫、流苏毯、矮凳、搁板和小钟|家人对话、整理织物、日常收纳|
|转角窗|左侧 x = −3.7，阅读椅旁有落地灯和边几|阅读、清洁、窗边小家电|
|茶几|原点附近，桌面高约 0.43 米，遥控器、杯子、果盘和书|桌面操作、找东西。拍站姿时移走茶几，换原片 1.04 米工作台|
|电视墙|前墙 z = 3.5，关屏反射、音箱、壁灯与格栅柜|沙发反打、数码与家庭娱乐|
|玄关|右墙 x = 3.7，入户门、挂钩、提袋、换鞋凳、鞋、圆镜和矮柜|出门、钥匙、收纳、随身用品|

## 选机位

|图|相机编号|检查项|
|---|---|---|
|[主景](views/sunroom.jpg) / [沙发](views/sofa.jpg)|0 / 1|转角光线、地毯与家具关系|
|[反打](views/reverse.jpg) / [电视墙](views/screen.jpg)|2 / 10|电视关屏反射、入口和阅读椅的方向|
|[窗边](views/window.jpg) / [玄关](views/entrance.jpg)|3 / 4|墙面投影、落地灯、挂包与鞋凳|
|[茶几](views/coffee.jpg) / [生日](views/party.jpg)|5 / 6|日常与撤桌后的装饰切换|
|[全景原图](views/sphere.jpg)|7|4096 × 2048 等距柱状投影，中心朝 −Z|
|[人物](views/v56.jpg) / [表情](views/v175.jpg) / [工具](views/v300.jpg) / [拱门](views/v420.jpg)|原片第 56、175、300、420 帧|1080 × 1920 竖拍构图，无字幕。沿用原片角色、动作和气泵，仅用于检查布局|

## 搭景入口

- 主入口为 room.h 的 room(bool birthday)。日常使用 room(false)，生日使用 room(true)。生日撤下茶几、加入礼物、纸旗、拱门和蛋糕。两套固定物件各用自己的光场。
- furniture.h 提供 seat、pillow、table、personal、sprig 等组件。walls.h 包含 media、entrance 和窗帘。garden.h 是隔窗看到的庭院。birthday.h 为独立可替换装饰。主场景文件不依赖人物或原片音频。
- main.cpp 提供相机与球面采样。重用时先从原点确定走位，检查反打是否穿家具，表演区避免画框正落在人物头后。改固定家具、窗户或太阳后重新烘焙。需要拿起的杯子、遥控器等在动画中应单独定位，避免静态物件与运动副本同时出现。
- 竖屏试拍脚本只在缓存中装配 films/just-one-final、lab/party-room 和当前客厅，保留原片和 C 版。它使用工作台替代茶几，并在另一个独立光场中拍摄。

## 复现和校验

使用仓库 Cinema 的 Embree、G++、Node、Python 和 FFmpeg 环境。从仓库根目录执行，D 指向独立的干净缓存，保留 films/just-one-final、lab/party-room、lab/daylight、lib/cinema 等依赖。

```bash
python lib/v09/verify.py
python lib/cinema/verify.py
cd lab/sunroom
D=/tmp/sunroom-rebuild bash render.sh
```

修改造型或机位后运行 python lock.py 更新本地制作锁再复拍。保留原版技术证据；新输出需重新核验。仅展示网页时使用 index.html、views 和 thumb 即可，无外部依赖。该版本是静态布景成果，未作正式动态片或独立技术入库审批。
