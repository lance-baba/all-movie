# 街角的两位熟人 · Blender 排戏文件

Blender 4.3.2 打开 parcel.blend（快递驿站）或 fruit.blend（街角果铺）。两份文件独立，场景、人物和物件都是三维几何。图册中的成图由晴窗家项目渲染，Blender 使用简化的光照与材质，方便调整摆位和镜头。切换到渲染模式可看标牌文字。实体模式会显示标牌底片。

- **演员** 在集合 02 中选 Zhou 或 Mira 的 origin，整体移动或转向。头部可单独旋转。手势和表情为静态模型，未绑定骨骼。
- **道具** 集合 03 里的 Cart 为手拉车，Parcel 为纸箱，Oranges 为整筐橙子。道具和手分离，移动人物时需同时选对应的道具。
- **店招** 集合 04 为中文，集合 05 为英文。关闭中文并开启英文的视口与渲染开关即可换景内文字。关闭两层可看无文字版。字形已打包。
- **镜头** 默认使用 02 号双人竖屏，1080 × 1920。03 号和 04 号拍两位演员，05 号拍递出的东西，06 号看轮子或果摊，07 号拍握把。用 00 号全景或 01 号反角时切成 2560 × 1280。

The two self-contained blocking scenes use metres. Move each character by its origin and select the matching prop separately. Heads can be turned individually. These are static poses without skeletal animation. Switch both viewport and render visibility of lettering collections 04 and 05. Use rendered mode to see the labels. Cameras 00 and 01 use 2:1, all others use 9:16. The gallery uses the project’s own renderer.
