from PIL import Image,ImageFont,ImageDraw
import os
with open(os.environ['D']+'/letters','r+b') as f:
 f.truncate(64*256*1024)
 for i,s in enumerate(['街角驿站','晴窗果铺','取 件','寄 件','橙 子','苹 果','鲜 梨','取件处','当季鲜果','营业中','PARCELS','FRUIT','PICK UP','SEND','ORANGES','APPLES','PEARS','PICK UP','IN SEASON','OPEN','A 1','B 2','C 3','D 4']):
  a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',min(202,int((1400 if s.isascii() else 998)/len(s))),index=2)
  b.text((512,117),s,font=font,anchor='mm',fill=255)
  f.seek((20+i)*256*1024);f.write(a.tobytes())
