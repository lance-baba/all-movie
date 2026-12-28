from render import *
import csv
from PIL import ImageEnhance
ink='#1c3534';red='#b5361e';green='#0a6057';paper='#fffaf0'
rows=list(csv.reader(open('topics.csv')))[1:]
assert len(set(r[0] for r in rows))==len(rows)
def score(r):return sum(map(int,r[-5:]))
rows.sort(key=lambda r:-score(r))
def txt(x,y,s,n=34,c=ink,b=False,width=1560):
 while d.textlength(s,font=font(n,b))>width:n-=1
 assert n>=26,(s,n)
 d.text((x,y),s,font=font(n,b),fill=c,anchor='lm')
def page(i,title,sub):
 global im,d
 im=Image.new('RGB',(1800,2546),paper);d=ImageDraw.Draw(im)
 d.rectangle((95,93,117,132),fill='#fdb827')
 txt(142,110,'先别费劲    /    03       生活解法反转喜剧',36,green,True)
 txt(1540,110,'0%d / 03'%i,33,green,True)
 txt(90,235,title,75,ink,True)
 txt(95,338,sub,37)
 d.line((95,2390,1705,2390),fill=ink,width=2)
 txt(95,2445,'创作筛选   /   每项 1–5 分，五项等权。评分为编剧判断，未使用播放量、受众或销售数据。',30,green)
pages=[]
for k in range(2):
 page(k+1,['16 个生活难题，先拍哪一个？','下一轮可以换哪些场景？'][k],'五项依次为生活共鸣、反转力度、动作可读性、植入自然度、制作可复用性。满分 25。')
 for j,r in enumerate(rows[8*k:8*k+8]):
  y=435+j*233
  d.line((95,y,1705,y),fill='#abc5be',width=2)
  txt(97,y+61,'%02d'%(k*8+j+1),37,red,True)
  txt(182,y+61,r[0],47,ink,True)
  txt(1150,y+61,'  ·  '.join(r[-5:]),34,green,True)
  txt(1560,y+61,str(score(r))+' 分',41,red,True)
  txt(182,y+126,r[2],36)
  txt(182,y+185,'拍 '+r[3]+'      /      '+r[4]+'      /      核验 '+r[5],32,green)
 pages.append(im)
page(3,'入选  /  就抱一下','粘毛器解决西装上的猫毛。婚礼当天，谁舍得不跟自家猫好好道个别？')
for j,t in enumerate([.84,3.22,5.8,9.5,13.5,15.5,17.7,19.8,22.4,23.65]):
 x=95+j%5*326;y=440+(j//5)*622
 im.paste(frame(t).resize((298,530)),(x,y))
 txt(x,y+575,['一身白毛','今天我结婚','拿出滚筒','接触与卷起','准备出门','猫叫','心软','拥抱','再次沾毛','停在表情上'][j],33,green,True)
for j,(h,s) in enumerate([('为什么选它','黑白反差让问题一眼可见。新郎主动抱猫，工具的效果没有被笑点否定。'),('合作怎么拍','同一件深色面料、固定机位拍完一遍，保留残毛和换纸动作，按实测决定文案。'),('下一次怎么试','先在同一张桌上试拍“最后一格”，再试“一人份”。两条都用固定参照展示空间限制。'),('自动化边界','可复用选题表、时间线、字幕与导出检查。商品效果、人物连续性和笑点由人复核。')]):
 y=1740+154*j
 txt(95,y,h,41,red,True)
 txt(95,y+65,s,36)
pages.append(im)
pages[0].save('topics.pdf',save_all=True,append_images=pages[1:],resolution=218,quality=93)
opening(cfg,plate,size,0).save('cover.jpg',quality=96)
