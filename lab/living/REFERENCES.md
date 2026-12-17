# 凤凰造型复核

原造型 d19d570 第 152 帧已被否决。胸部重复小片像松果，翼根到翼尖同样分叉，19 根等距尾带和冠羽形成梳齿。技术校准不证明造型成立。

- [金雕展翼](https://commons.wikimedia.org/wiki/File:015_Wild_Golden_Eagle_in_flight_at_Pfyn-Finges_%28Switzerland%29_Photo_by_Giles_Laurent.jpg)。肩到腕部保持连续，外端才明显分叉。
- [金雕收翼](https://commons.wikimedia.org/wiki/File:Golden_Eagle_in_flight_-_5.jpg)。前缘有厚度，主羽部分相互遮挡。
- [丹顶鹤飞行](https://commons.wikimedia.org/wiki/File:Grus_japonensis_in_flight_at_Akan_International_Crane_Center.jpg)。颈、肩、胸连续过渡，保留凤凰的曲颈。
- [红腹锦鸡](https://commons.wikimedia.org/wiki/File:Golden_Pheasant%2C_Tangjiahe_Nature_Reserve%2C_Sichuan.jpg)。暖金冠颈、深色翼斑和红胸分区，避免全身等亮。
- [郎世宁锦鸡图](https://commons.wikimedia.org/wiki/File:Giuseppe_Castiglione_-_Golden_Pheasants_in_Spring.jpg)。长羽从尾根聚拢后渐次展开。
- [南宁凤鸟石雕](https://commons.wikimedia.org/wiki/File:Chinese-phoenix-from-nanning.jpg)。观察长颈和小头比例，避开石雕刚性。
- [1664 凤鸟图](https://commons.wikimedia.org/wiki/File:Fenghuang-drawing-1664.jpg)。观察层次分明的尾扇，不照搬其站姿。

仅用于观察，没有下载到仓库或贴成材质。来源图像权利归各原作者。

## 研发判定 · REJECT / HOLD

- 第 152 帧并排检查金雕、锦鸡、1664 凤鸟图、被否决的原版和新渲染。翼根连续性有所提升，翼面色带仍过于均匀，腕部折线明显。
- 第 194、212 帧翼尖和内翼开始有层次，但头冠近似梳齿，五根长尾羽的横纹与眼斑过度重复，缩小后仍有装饰品感。不能作为合格模板，不进行动态试拍。
- 纯代码四轮建模，末轮 9 个时刻共 54 张检查图。保留 [RGB 摘要](feng-rgb.txt)，未公开未过审的候选图片或第三方原图。未走正式签核。本分支验收协议仅为候选。下一次应先用无材质轮廓同姿态对照，补正面鸟类落地抬翼参照与腕部骨架，再决定是否需要尾饰。
