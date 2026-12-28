# Data credits · 公开使用衍生动作时保留本页

BrainCo CoMaR RevoHuman, by BrainCo, licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). https://huggingface.co/datasets/BrainCoTech/BrainCo-CoMaR-RevoHuman

Source revision a7cfe4e2ec73988cba0d1c50654521b5771dbf10, task [unscrew_bottle_cap_with_both_hands](https://huggingface.co/datasets/BrainCoTech/BrainCo-CoMaR-RevoHuman/tree/main/revohuman/unscrew_bottle_cap_with_both_hands), episodes 000000, 000001, 000006. Derived signals from 000006. Selected channels, smoothed, resampled, aligned, and retimed. Gesture reconstruction, grip fits, body, prop and screw motion are simulated. No video or model geometry copied.

Schulz, J., Benken, F., Muschter, E., Seeling, P., Speidel, S., Fitzek, F. H. P., Cuevas Rivera, D. (2025). *Reach-to-Grasp Kinematics Dataset* [Dataset]. Figshare. https://doi.org/10.6084/m9.figshare.30018508.v1 · [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Adapted local hand shapes and their contact constraints from the glass and ball references. See lib/hand_motion/CREDITS.md.

Derived motion data in paired.npz, cap.json, monitor.json and BP-001.json are provided under CC BY 4.0. No endorsement is implied. The license does not apply to unrelated characters, scenery or project code.
## Hand motion credits · 署名，随素材和衍生品保留

Schulz, J., Benken, F., Muschter, E., Seeling, P., Speidel, S., Fitzek, F. H. P., Cuevas Rivera, D. (2025). *Reach-to-Grasp Kinematics Dataset* [Dataset]. Figshare. [Reach-to-Grasp data v1](https://doi.org/10.6084/m9.figshare.30018508.v1). [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

Source license evidence: [authors' README, Data user agreement](https://ndownloader.figshare.com/files/58597354). The Figshare API license fields were empty when checked. The deposited README explicitly states CC BY 4.0. [Channel definitions](https://ndownloader.figshare.com/files/58597345). The citation year follows the authors' requested text.

Adapted for Hand Motion Lab. We filtered and selected trials, transformed to palm coordinates, smoothed and resampled, preserved segment lengths, and optionally mirrored and adjusted grasps and wrist paths for three virtual props. The recordings are right-hand only. No endorsement is implied. Derived motion data in grasps.npz and contacts.json are provided under CC BY 4.0. This notice does not license any other assets or application code.

## 第二集 · 720P 审片

本集用 HM-006、HM-008 和 BP-001 的手形作基础，重排手指弯曲、扶罐与捏取姿态。人物行走、落座、摸索、腕臂位置、按阀、拿起与放下均为本集编排。人物和道具来自本项目。配乐、气泵、瓷碗、水声、脚步与衣料摩擦由程序合成。鼾声和咬苹果脆声用 OpenAI Sound 生成，剪切并混为同一条手机录音。对白使用 sherpa-onnx 的 vits-zh-hf-fanchen-C 中文试音，声码 95 和 3。仅供审片，商业发行前需核验声音使用许可或更换音轨。
