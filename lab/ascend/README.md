# 一剑凌霄 · 初行

纯代码第一人称静帧研究。以下四幅按观看片序排列，编号是固定机位编号。三景分开搭建，尚未连成一条飞行路径。

### 01　山村晨光

![湿泥路上的灯影](stills/001-hero.png)

### 02　奔入竹海

![林下落叶与背光竹节](stills/002-hero.png)

### 03　崖边停步

![脚边的地面在这里中断](stills/004-hero.png)

### 04　第一次御剑

![越过断崖后才显露剑尖](stills/003-hero.png)

## 复拍

使用包含本目录的完整提交及[天阙套件](../../lib/v10kit/)的环境。标签 v10-tianque-1.0 固定了共用基线，新布景在后续提交。请在干净工作树和同一编译环境运行。

```bash
set -eu
work=$(mktemp -d)
bash lib/v10rc/start "$work/cal"
python -B lib/v10kit/verify.py --render
cp -r "$work/cal/base/preview" "$work/preview"
python -B lab/ascend/capture.py forms "$work/ref"
# 检查 forms 下五组三视图，造型不合格先停止
python -B lab/ascend/capture.py ref "$work/ref"
mkdir "$work/clean"
git archive HEAD lab/ascend lab/heaven lab/daylight lab/sky-gate films/skyroad lib/v10/vendor | tar -xf - -C "$work/clean"
(cd "$work/clean" && python -B lab/ascend/capture.py replay "$work/replay")
python -B lib/v10rc/studio.py screen lab/ascend --cache "$work"
# 仅限原样复拍已内审批次。修改布景需要重新审图和记录
python -B lib/v10rc/studio.py submit lab/ascend --cache "$work" --output "$work/out"
```

## 制作记录

- sets.in 将地表、茅屋、竹节、叶片、崖沿独立生成。村道草叶按高度分段弯折。林下花簇缩小并移出最近处。崖边改用连续采样的岩面和碎石。山松取真实岩面顶点作根部，避免山体收窄时树根悬空。复用时应保留山形与植被的随机序列隔离，改树位后复查远峰。
- haze.in 只在临时构建内接入近地雾，沿光路分段检查遮挡。main.in 固定机位和太阳方向。起跳前后共享山谷种子、鹤群和山殿，画面下沿由岩石变成剑尖。
- 主帧 1600×900，每像素 9 次采样。另有灰模三角度、去雾、常规雾、偏移机位与手机缩图。evidence.json 保存逐图像素摘要和测量，internal.json 是制作方审图意见。指标只检查响应和漂移，无法替代审美判断。
- 只验证现有视距。动态还需验证加速、跃起、剑从侧下方接入、落稳以及植被闪烁。不得直接把两幅谷景当成连续动作或用静图平移代替。
