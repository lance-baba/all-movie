# 晴窗街坊 01 · 不能空着还

[中文](https://lance-baba.github.io/all-movie/sunny-home/street/?lang=zh) · [英文](https://lance-baba.github.io/all-movie/sunny-home/street/?lang=en) · [无字](https://lance-baba.github.io/all-movie/sunny-home/street/?lang=clean) · [图文](public.md) · [复核](REVIEW.md) · [中英备稿](editions.txt)

Sunny Street 为试用的系列英文名，Never Empty 为本集试译。保留晴窗家的两位街坊和街景，先看视觉笑点能否独立成立。把原来分开的取件和买水果串成借车、还车，再借车、再还车。大车由驿站所有，已在开场横版停在右边。没有商品测试或海外发布记录。项目目录沿用内部工作名 two-oranges，两次还礼，一车和一颗。

|画面号|布景|拍摄相机|道具和姿态|
|---|---|---|---|
|1–2|stack|02 / 03|米拉抱三箱，周叔扶小车，平板车在柜旁|
|3|loaded|04|箱子进车，米拉双手握车把|
|4–6|gift|05 / 06 / 07|周叔接车，满车水果，两人表情反应|
|7–8|big|08 / 09|小件，拉远揭开平板车|
|9|single|10|空车面只放一颗橙子，保留两人反应|

## 复用

- 新故事从对应布景另开目录。这里的动作是静止姿势，若做动态，先设计箱子怎样换手、轮子怎样转、角色怎样对视。大车和小车的握把依当前演员身高配置。推车是剧情道具。
- 图片在 views，中英及去字用 zh、en、clean 加画面号索引。台词在 index.html 中的 captions，页面按 ?lang=en&p=6 定位，SRT 与约 19.84 秒英文合成对白参考轨对齐，不能当中文配音时间。第九格无对白。无音乐和环境声。音源剪辑脚本 tools/voice.py 依赖私人工作目录中的两份原始 WAV。下载包已含可独立使用的分句和混音，无需访问原始声线。
- 教室、商场、公交站、海边、沙漠和雪地的中英词表在 tools/signs.json，保留原编号。tools/places.py 校验 ../after-school 的 6 组原始光照缓存与字库，在独立目录渲染。海面没有文字，原片一致。驿站与果铺用本集 letters.py，CLEAN 关闭整层，EN 切到英文，二者不能同时开。第五与第六格只切反应。
- 五份 [Blender 排戏文件](studio/) 自带双语贴图。场景组合交互独立，非骨骼角色文件。原始照明以 V08/V09 引擎为准。公开图册不附工程、音源标识、历史诊断截图。

## 检查

从原始工程副本进入本目录。配好 Embree 4、C++17、Node、Python、NumPy、Pillow、OpenMP、Noto CJK。复拍沿用独立 D 目录，若需要重建地点对照，SCHOOL 必须指向已有的 after-school 完整缓存。tools/places.py 可选，工程已含输出。先留好原有素材与审阅凭据。

```sh
python ../../skills/cinematic/gate.py . stills
sha256sum -c SHA256SUMS
python ../../lib/cinema/replay.py .
```

在副本内按需重建。站点检查脚本用 Chromium 和 Playwright，在本地环回地址临时开启静态服务。Blender 脚本需 4.3。

```sh
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash run.sh
if [ -n "${SCHOOL:-}" ]; then python tools/places.py; fi
python pack.py
python ../../skills/cinematic/gate.py . stills
python review/check_page.py
python tools/extract.py
bash tools/blend.sh
```
