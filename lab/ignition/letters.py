import os
from PIL import Image,ImageDraw,ImageFont
labels=['海 榮 汽 車 修 理','機 油','永 安','輪 胎','海榮','洗 車','深 水 埗','電 池','修 理','危 險','車房','宏 記','小 心','大 昌','充 氣','行 車','晚 市','空 壓','出口','新 港','五 金','電 器','廣 華','洗 車','入 口','登 記','九龍','機修','TR  1968','G T','R I V A','SERVICE','CARROZZERIA','26','VIA ROMA','B  46327','1968','P R E S S I O N E','OLIO','DUNES','68']
with open(os.environ['D']+'/letters','r+b') as f:
 f.seek(19*1024*256)
 for i,s in enumerate(labels):
  img=Image.new('L',(3100,360))
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',200,index=2)
  ImageDraw.Draw(img).text((10,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
 f.truncate(64*1024*256)
