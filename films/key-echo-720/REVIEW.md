# 找到了 · 晴窗客厅版复核

保留既有对白与时间线，重新计算七镜的几何、动作与光照。以下记录来自模型检查和软件测试。新版造型尚待创作者观看。

- [画面与动作](review/art_direction.md) · [七镜首中尾](review/cuts.jpg) · [动作细节](review/actions.jpg)
- [节奏与声音](review/normal_speed_review.md) · [音量](review/audio.json) · [浏览器测试](review/playback.json)
- [双版本解码](review/decode.json) · [逐帧变化](review/frames.json)

响铃和查找功能为剧情示意。未做实物测试、真机外放或平台投放。

## 动作修订检查

[动作检查代码](review/motion_check.cpp) 在影片目录下使用 compile.sh 的编译选项，替换源文件与输出路径即可单独运行。检查覆盖开场 60 帧和侧步 56 帧。手臂最低点与搜索区域坐垫表面顶点上界的差是局部净空，不能代替全场碰撞检测。支撑脚相邻落地帧横向位移与腿段长度变化应小于 0.01 毫米。

```text
min hand y 0.499005  upper bound seat region 0.493968  both off ground 0  foot slide 0.000000 leg segment change 0.000000
```
