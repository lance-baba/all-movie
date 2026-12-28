from PIL import Image,ImageFont,ImageDraw
import os,json
from pathlib import Path
shops=['Parcel Point','Fresh Fruit','PICKUP','SEND','Oranges','Apples','Pears','DROP-OFF','IN SEASON','OPEN','A1','B2','C3','D4']+[str(i+1).zfill(2) for i in range(15)]+['0.00','kg','CITRUS']
town=json.loads(Path("signs.json").read_text())
extra=['16:10  16:25  16:40  16:55','16:05  16:35  17:05  17:35','WEEKDAYS','YOU ARE HERE','Fresh today','OPEN','STAFF PICKS','RETURNS']
all_words=town+shops+extra
assert len(all_words)==64
with open(os.environ['D']+'/letters','wb') as f:
 for i,s in enumerate(all_words):
  assert not any(0x3400<=ord(c)<=0x9fff for c in s)
  a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
  font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',205)
  font=font.font_variant(size=min(205,int(970*205/font.getlength(s))))
  b.text((512,120),s,font=font,anchor='mm',fill=255)
  if i<24:
   font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',204,index=2)
   font=font.font_variant(size=min(204,int(204*969/font.getlength(s))))
   a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
   b.text((512,120),s,font=font,anchor='mm',fill=255)
  x,y,x1,y1=a.getbbox();assert x>0 and y>0 and x1<1024 and y1<256
  f.write(a.tobytes())
