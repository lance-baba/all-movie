from PIL import Image,ImageFont,ImageDraw
import os,json
from pathlib import Path
with open(os.environ['D']+'/letters','r+b') as f:
 f.truncate(64*256*1024)
 for i,s in enumerate(['Parcel Point','Fresh Fruit','PICKUP','SEND','Oranges','Apples','Pears','DROP-OFF','IN SEASON','OPEN','A1','B2','C3','D4']+[str(i+1).zfill(2) for i in range(15)]+['0.00','kg','CITRUS']):
  assert s.isascii()
  a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
  font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',205)
  font=font.font_variant(size=min(205,int(970*205/font.getlength(s))))
  b.text((512,120),s,font=font,anchor='mm',fill=255)
  x,y,x1,y1=a.getbbox();assert x>0 and y>0 and x1<1024 and y1<256
  f.seek((20+i)*256*1024);f.write(a.tobytes())
