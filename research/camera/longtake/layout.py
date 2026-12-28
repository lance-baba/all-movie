from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.cidfonts import UnicodeCIDFont
from reportlab.lib.utils import ImageReader
from PIL import Image
import fitz
from pathlib import Path
from io import BytesIO
pdfmetrics.registerFont(UnicodeCIDFont('STSong-Light'))
base=Path('/workspace/shared/downloads/longtake-kitchen')
W,H=640,1352
c=Canvas(str(base.with_suffix('.pdf')),pagesize=(W,H))
c.setTitle('先别费劲 · 一镜到底的九个机位')
def rect(x,y,w,h,col):
 c.setFillColor(HexColor(col))
 c.rect(x,H-y-h,w,h,stroke=0,fill=1)
def txt(x,y,s,n=15,col='#eaeae3',font='STSong-Light'):
 c.setFillColor(HexColor(col));c.setFont(font,n);c.drawString(x,H-y,s)
def view(i,x,y,w):
 pic=Image.open(f'view-{i}.ppm')
 buf=BytesIO()
 pic.save(buf,format='JPEG',quality=95)
 buf.seek(0)
 c.drawImage(ImageReader(buf),x,H-y-w/2,w,w/2)
rect(0,0,W,H,'#112328')
txt(28,35,'先别费劲     /     长镜头研究',15,'#fbb881')
txt(475,35,'CAMERA TEST    01',13,'#fbb881','Helvetica-Bold')
txt(26,85,'镜头怎么穿过一间厨房？',36,'#fff2dd')
txt(28,117,'沿同一条轨迹抽取九个位置。空景只用来看空间关系，人物和故事还没入镜。',15)
view(0,28,138,584)
def label(x,y,n,s):
 txt(x,y,n,14,'#ffbb79','Helvetica-Bold');txt(x+53,y,s,16,'#fff2dd')
label(28,454,'00:00','从备菜区出发，先让观众认清台面。')
for k,(tc,desc) in enumerate([
('00:22','后退，把灶台带进来'),('00:50','向左移，红锅进入画面中心'),
('01:19','靠近锅盖，停住看细节'),('01:54','沿台面转向绿杯'),
('02:28','缓转到窗边水槽'),('02:54','退开，留出人物进场的位置'),
('06:27','延长测试，转到冰箱前'),('07:35','到咖啡机前，准备拉回全景')]):
 x=28+k%2*298;y=479+k//2*184;view(k+1,x,y,286);label(x,y+165,tc,desc)
rect(28,1218,584,1,'#638080')
txt(28,1250,'3 分钟    4,320 帧      /      9 分钟    12,960 帧      /      每秒 24 帧',18,'#fbb881')
txt(28,1282,'两条路线共用前 3 分钟。9 分钟测试含后续折返，图中只列出部分停靠位置。',15)
txt(28,1308,'测试中镜头中心未穿过固定物件。人物遮挡、动作连续性及观看舒适度仍待试拍。',15)
c.save()
doc=fitz.open(str(base.with_suffix('.pdf')))
page=doc[0]
page.get_pixmap(matrix=fitz.Matrix(2,2)).save(str(base.with_suffix('.jpg')),jpg_quality=94)
page.get_pixmap(matrix=fitz.Matrix(.76,.76)).save('check.jpg',jpg_quality=95)
