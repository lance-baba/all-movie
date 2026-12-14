# 夜班与午后

[手机审片](https://lance-baba.github.io/all-movie/carriage/) · [四项技术及验证方法](../../lib/v10rc/coach/) · [工作表](WORKSHEET.md) · [内审记录](REVIEW.md) · [复拍](review/reuse.json)

两套独立三维场景，使用同一辆原创双门车。保持纯代码路线。硬件、编译器、字体和 Embree 版本均有可能改变像素。需要 [三场景工程](../triad/README.md) 所列依赖和本仓库的完整检出。

## 独立复拍

保留本目录的历史凭据，在同级新目录复拍。以下为 Bash，在仓库根运行。

```bash
set -e
python lib/v95/movie.py verify
python lib/v10rc/regression.py
mkdir lab/carriage-copy
cp lab/carriage/{WORKSHEET.md,REVIEW.md,profile.json,main.cpp,scene.h,letters.py,shoot.py,pack.py,index.html,lock.json} lab/carriage-copy/
scratch=$(mktemp -d)
export OMP_NUM_THREADS=4
(
  cd lab/carriage-copy
  D="$scratch/full" SITE="$scratch/internal" python shoot.py capture
  W=1600 S=7 D="$scratch/replay" python shoot.py test harbor court
)
python lib/v10rc/studio.py stills lab/carriage-copy
python lib/v10rc/coach/audit.py "$scratch/full" "$scratch/replay" lab/carriage-copy
python lib/v10rc/studio.py screen lab/carriage-copy
python lib/v10rc/repeat.py "$scratch/full" "$scratch/replay" lab/carriage
python lib/v10rc/test_coach.py
```

倒数第二步单独核对发布版。遇到平台变化时，将复拍目录内部的重复性与历史版本的逐字节一致性分开记录。严禁复用其他批次的内审结论。SITE 仅作内部诊断，不上传。按[送审规范](../../lib/v10rc/street/)另行复核。仅在本批次内审通过后，`python lib/v10rc/coach/site.py 新目录` 调用 submit 并为两幅通过的原图加上中文页面。动态制作仍须另获独立艺术批准。
