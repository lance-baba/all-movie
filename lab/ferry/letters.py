import os
from PIL import Image,ImageDraw,ImageFont
labels=['海 燕  07','停  航','渡  口','海燕 07 轮失事纪念碑','2006 · 11 · 17','东 岬 轮 渡','东  港','岸  2716','客  渡','严 禁 烟 火','七 号 泊 位','最 后 一 班','海 燕 07 轮','失 事 纪 念 碑','EAST CAPE     07','FERRY  TERMINAL','07','2006 年 11 月 17 日 沉没','海 燕','东岬轮渡','止 步','停 航','HY 07']
with open(os.environ['D']+'/letters','r+b') as f:
 f.seek(19*1024*256)
 for i,s in enumerate(labels):
  img=Image.new('L',(3100,360))
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',200,index=2)
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
 f.truncate(64*1024*256)
