"""Generate monochrome lettering masks for physical signs."""
from PIL import Image,ImageDraw,ImageFont
import sys
labels=['L A N   /   0 8','R I V E R S I D E','青 岸 咖 啡','QING AN   •   COFFEE','P A T I S S E R I E','OPEN','SLOW','30','柳 汀 路    Liuting Rd','青 岸','COFFEE','手 冲  ·  烘 焙','MENU','B R E A D','澜 川','07:30 — 19:00','08','P','ONE WAY']
with open(sys.argv[1]+'/letters','wb') as f:
 for i,s in enumerate(labels):
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto'+('Serif' if i in (2,9,10,12,14) else 'Sans')+'CJK-Bold.ttc',192,index=2)
  img=Image.new('L',(4600,360))
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
