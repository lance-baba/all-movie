from PIL import Image,ImageFont,ImageDraw
import os
with open(os.environ['D']+'/letters','r+b') as f:
 f.truncate(64*256*1024)
 for i,s in enumerate(['高二（3）班','值日生','读书角','拾光书店','儿童读物','新书上市','玩具屋','海风湾','月牙泉  →','落日营地','松林小屋','晴川中学','16 路','图书馆方向 →','晴川广场','今日作业','2F','文具','站前路','12 路','海风湾方向 →','放学以后','数学 · 练习三','语文 · 摘抄一页']):
  a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',min(202,int(998/len(s))),index=2)
  b.text((512,117),s,font=font,anchor='mm',fill=255)
  f.seek((20+i)*256*1024);f.write(a.tobytes())
