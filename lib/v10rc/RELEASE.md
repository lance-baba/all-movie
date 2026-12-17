# V10 统一收片

[生产入口](deliver.py) · [签核与媒体核验](release_gate.py) · [自动测试及完整测试样例](test_release_gate.py) · [惊鲲复核](../../lab/wake/AUDIT.md)

**当前默认 HOLD。** GitHub 连接不能写入分支规则，外部签核公钥也未配置。程序能阻止从受控入口导出，不能阻止有写权限的人改代码、直接推送或使用历史标签。提交给主线的项目文件不具有信任根权限。

## 唯一正式出口

```bash
python -B lib/v10rc/deliver.py 项目目录 已审片.mp4 新母版.mp4
```

以独立审核机上的固定版本运行。不要在持有发布凭据的进程中执行投稿者的代码。审核机使用干净、独立检出的已审源码，隔离运行渲染与历史工具，只有导出校验完成后，独立发布服务才能取得成片。电影、网页与源代码仓库的凭据不得交给提交者。工作区不内置私钥、批准按钮或忽略错误选项。

- 2:1 继续使用 cinema-08-09、V9.5、24 fps、7×7，以及原 archive release、动作清单、批次审查和原包摘要。profile 的 shots[].peak 必须全部在风险帧集合内。通用 studio 的 pilot 前先验静帧，batch 前再验粗剪。
- 16:9 使用 sky-v10、V10、motion。项目须有 profile.json、scope.json 和 metrics.json，画幅、帧数、片源摘要及同批 screen 要一致。项目可进行技术试拍，但 scope 为 pilot only 时不能转正。原始试拍文件保持原样，正式项目须另行送审并取得生产授权，单改字符串无法取得批准。
- 两种画幅都要通过相同的三段签核、采样复算、片源核对、逐帧时钟、音频时长、完整解码以及禁止覆盖。额外的通用动作入库仍要求跨道具和跨布景，不由成片签核授予。

## 材料与签名

1. 先提交脚本和 profile 等输入，记录源码提交号。在干净检出下，把审核材料放入项目的 acceptance/ 临时目录，不提交审核期间新增文件。渲染缓存和输出放在工程之外。plan.json 含 project（仓库相对路径）、source（完整提交号）、profile（profile.json 的 SHA-256）、scope（production）、adapter（web-release 或 audit-release）、width、height、fps、frames、spp、risks（递增风险帧号）、limits（preview、production 的预先批准误差上限）、rough 与 pilot（各有 width、height、fps、frames）。网页另含 scopeHash。误差标准需要针对新题材标定。
2. 三张清单依次为 stills.json、rough.json、release.json。每张含 stage、decision（approve）、previous（首张为 plan.json 摘要，后两张为上一张清单摘要）、files（下列材料名映射到文件摘要）。最终清单另含 name（片源文件名）、movie（片源摘要）。全用 SHA-256。每份 JSON 材料含 stage（材料名）、plan（plan.json 摘要）、passed（布尔）、records（实质记录）。审核人核对原始画面与记录，不签空白材料。机器只能证明签名与内容相符，无法证明签字人确实看过影片。
3. 静帧材料包括 calibration、form、capture、replay、screen、submit、protected_regions。粗剪材料为 rough_audio.mp4、rough_muted.mp4、pilot.mp4、risk_review.json、sampling.json。两版粗剪必须共用同一视频流，12 fps 覆盖全片。risk_review.records 等于风险帧列表。sampling.records 按 preview、production 保存每次尝试的 spp 和 errors（每个风险帧编号对应实测误差）。依次从 1、4 及 4、9、16、25、36、49 中选档。最差帧通过即停。不得事后把补测写成开拍批准。
4. 最终材料为 batch、motion、actions、playback、art、audio、package。除 actions 外都绑定 movie，batch 另记 spp，网页 batch 还绑定 screen。playback 记录 speed=1 和 frames，motion 也标 frames。先完成完整原速视听和逐镜审核。保留全部阶段的签名文件。测试中的临时公钥、合成片和样例数据仅用于验证程序。
5. 管理员在审核机根目录之外的系统配置 /etc/all-movie/v10-reviewers 中安装审核方的 SSH allowed_signers 公钥列表，三个 principal 为 v10-stills、v10-rough、v10-release。文件及上级目录必须受系统权限保护，不能由制作 Agent 编辑。各阶段由独立审核方在自己的设备上使用 ssh-keygen -Y sign -f 审核密钥路径 -n all-movie-v10-阶段名 阶段名.json。只传回 .sig 文件，不传私钥。生产签名不得使用自动化测试生成的密钥。每个签名覆盖所在阶段文件原始字节和前一阶段摘要。

## 服务器保护

只安装仓库代码不够。仓库管理员需先配置专用 GitHub App，制作 Agent 不持有其密钥、管理权限或绕过权限。独立发布服务只能接收上面验证过的文件及固定播放器模板，不能接受任意 Git 树。主线使用独立受控的代码集成 App。先确认 App 已安装且能更新相应分支，避免把发布者锁在外面。

```bash
python lib/v10rc/protect.py main "$CODE_APP_ID"
python lib/v10rc/protect.py gh-pages "$PUBLISH_APP_ID"
```

以上只打印规则。管理员核对 App 数字 ID 后分别加 --apply 安装并回读生效状态。限制分支创建、更新、强推和删除，仅允许所指定的 App 绕过。规则安装后须用无管理权的普通制作身份验证写入被服务器拒绝。还须限制 Pages 配置、工作流权限及其他发布渠道。规则不约束可删除规则的管理员。验证前不宣称远端已防绕过。

## 视觉参照补充协议（研发分支）

两种画幅的 stills.files 均须包含 visual_refs。按原协议绑定 visual_refs.json 和 plan。records 为数组，所有记录合并覆盖全部 plan.risks。每项填写 subject（主体）、structure（轮廓及连接）、material（材质与光照）、difference（仍有差距的具体位置）、frames（风险帧整数列表）、sources（至少两个不同的 HTTPS 来源链接）、board（并排审查图文件 SHA256）、decision（仅 approve 放行）。将 PNG 原件放在 acceptance/<摘要>.png，短边至少 320。仅在授权范围内保存参照，审查图可留在隔离审核目录，不随片公开。

审核人逐一核对来源、参照与实际帧、缩小轮廓和灰模。程序仅检查材料、覆盖、哈希和签名，不能判断审美或发现伪造内容。旧签核不自动迁移。历史版本保留旧协议。启用本分支前需同步升级外部审核器。
