import os
from PIL import Image,ImageFont,ImageDraw
labels=['07','P  /  07','循 环 水 泵 房','禁止合闸','DANGER','MPa','03','CUPOLA','ZENITH   /   02','CAUTION','02','VENT','HATCH','CABIN   PRESS','ECLSS   01','POWER','AUX','PULL','LOCK','S/N  7304 - B','AIR RETURN','A   1','B   2','LEAK CHECK','NO STEP','MANUAL','RADIATOR','KEEP CLEAR','江 畔  •  花 事','F L O W E R S','今日鲜花','12','公交站','17  路','青岸里','210','日 常  /  DAILY','BAY   09']
with open(os.environ['D']+'/letters','ab') as f:
 for s in labels:
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',192,index=2)
  img=Image.new('L',(4900,360))
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
 f.truncate(64*256*1024)
with open(os.environ['D']+'/letters','r+b') as f:
 f.seek(57*256*1024)
 for s in ['P - 03','检 修 中','FILTER  /  C-2','CREW  KIT','24   09','南京西路','ROASTERY']:
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',192,index=2)
  img=Image.new('L',(4900,360))
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
# Dedicated dial, menu and service decals. Reuse only unreferenced glyph slots.
with open(os.environ['D']+'/letters','r+b') as f:
 for i,s in {0:'0',1:'0.2',57:'0.4',6:'0.6',11:'0.8',16:'1.0',17:'1.2',
             18:'1.4',20:'1.6',23:'CORTADO     22',30:'LATTE         28',31:'FILTER        26',
             41:'ESPRESSO   18',42:'摩 卡         32',44:'OAT MILK     +3',45:'本 日 特 调',
             46:'CABIN   /   LOOP  B',47:'CHECKLIST   07',54:'MANIFOLD',55:'VENT   02',62:'BAKERY'}.items():
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',192,index=2)
  img=Image.new('L',(4900,360))
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.seek(i*256*1024)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
