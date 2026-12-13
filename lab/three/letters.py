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
