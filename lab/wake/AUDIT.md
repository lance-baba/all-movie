# 《惊鲲》复核结果 · HOLD

[候选版](https://lance-baba.github.io/all-movie/skyfire/) · [入口实测](hold.json) · [14 个采样对照点](retrospective.json) · [统一规则](../../lib/v10rc/RELEASE.md)

3153a30 的视频保持原样。原导出文件把片源摘要重复填入画面和播放意见，无法证明审核人的身份。原 scope 只批准试拍，旧文件只留作历史追溯。当前 16:9 文件的技术结果不能升级为正式验收。

| 环节 | 实测 | 判定 |
|---|---|---|
| 校准 | 沿用原片三景校准记录，本轮重新核对原版 6 帧 | 仅复核原版 |
| 逐帧与静帧 | 重验两套已有构建的 36 个时间点 × 6 视图，开场 288 帧相交日志，887 次相邻位移。原版六帧独立编译相符 | 技术复核通过，缺独立静帧签核 |
| 粗剪 | 用原程序重新渲染 640×360、12 fps、1 spp，带声和静音各 444 帧，视频流摘要相同。两版与 24 fps 成片均原速解码；画面抽查，未做完整人工视听 | 事后补测，无法补签开拍顺序 |
| 采样 | 原 4 spp 与新 9 spp 同机位比较 14 帧。平均绝对通道误差最大 1.5203/255，80×80 最差块 7.6102/255 | 缺拍前锁定阈值与实际升档链，不据此判定 4 spp 通过 |
| 媒体 | 原轨道重新封装，SHA-256 与候选片相同。1280×720，24 fps，888 帧。原始照相机和角色运动检查通过 | 仅证明文件及技术一致性 |
| 正式收片 | 四个入口分别拒绝，仅试拍权限、缺动作归档、缺外部签核。无新母版 | HOLD |
| 通用资产 | 仍缺换道具和跨布景验证 | 本片试用，不进正式库 |

## 复查方法

需要保留独立构建和原片缓存。先在原版检出 3153a30 运行原有 screen、check 和 verify_final.py --render，保留 screen 输出为审查目录下的 lock，check 输出为 rechecked。原入口禁止再作发行。制作缓存中的 release/wake.mp4 是原片。下列步骤用原程序补测，frame 0,2,…,886 直接渲染，奇数帧仍推进布料。新入口只读缓存。

```bash
set -eo pipefail
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
"$d/ref/heaven" 640 1 {0..887..2} 2>"$a/run.log" | ffmpeg -nostdin -v error -f rawvideo -pix_fmt rgb24 -s 640x360 -r 12 -i - -i "$d/score.wav" -c:v libx264 -threads 2 -preset fast -pix_fmt yuv420p -crf 17 -c:a aac -movflags +faststart "$a/rough.mp4"
ffmpeg -v error -i "$a/rough.mp4" -an -c:v copy "$a/muted.mp4"
python -B lab/wake/compare_spp.py "$d/ref" "$a"
python -B lab/wake/recheck.py "$d" "$a"
```
