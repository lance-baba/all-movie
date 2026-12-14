from PIL import Image,ImageFont,ImageDraw
import os
with open(os.environ['D']+'/letters','ab') as out:
    for s in ['应 急 救 援','RESCUE','06','搜 救','R E S C U E   0 6','供 水','119','安 平 里','安 平 路','器 材','2 单元','南巷麵家','停 车','五金電器','海 鮮','中華冰室','夜市','24 H','LOK HING','東 華','新 記','公 共 電 話','出口','注意安全','A  1  7','徐記茶餐廳','海 柱 街','廣 華 藥 房','大 排 檔','曙 光 機 械 廠','H K   6 8 3 9','机修车间','茂昌號','通利','永興','旅館','新世界','海景冰室','順發','美香園']:
        img=Image.new('L',(3100,360))
        f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',196,index=2)
        ImageDraw.Draw(img).text((10,0),s,font=f,fill=255)
        out.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
    out.truncate(64*256*1024)
