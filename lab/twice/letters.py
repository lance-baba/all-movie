from PIL import Image,ImageFont,ImageDraw
import os
with open(os.environ['D']+'/letters','ab') as out:
    for s in ['应 急 救 援','RESCUE','06','搜 救','R E S C U E   0 6','供 水','119','安 平 里','安 平 路','器 材','2 单元']:
        img=Image.new('L',(3100,360))
        f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',196,index=2)
        ImageDraw.Draw(img).text((10,0),s,font=f,fill=255)
        out.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
    out.truncate(64*256*1024)
