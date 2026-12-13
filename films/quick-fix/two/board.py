from cut import frame, Image, ImageDraw, ImageFont
from functools import lru_cache
@lru_cache(None)
def font(sz,bold):
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-%s.ttc'%('Bold' if bold else 'Regular'),sz,index=2)
ink='#152f2c';blue='#01675f';orange='#be3d14';muted='#45635e';paper='#fcfaf3'
def txt(x,y,s,sz=37,b=0,c=ink):
 d.text((x,y),s,font=font(sz,b),fill=c,anchor='lm')
 assert d.textlength(s,font=font(sz,b))+x<1760,(s,x)
def rule(y):d.line((103,y,1697,y),fill='#c3cec5',width=3)
def page(n,title,subtitle):
 global im,d
 im=Image.new('RGB',(1800,2546),paper);d=ImageDraw.Draw(im)
 d.rectangle((104,92,134,130),fill='#f7b51b')
 txt(157,108,'先别费劲    /    02      +      生活解法反转喜剧',35,1,blue)
 txt(1483,108,'23 秒   9∶16',32,1,blue)
 txt(100,238,title,84,1)
 txt(105,352,subtitle,41,0,muted)
 rule(2395);txt(105,2450,'《就拧两颗螺丝》     /     编剧与分镜',30,1,muted);txt(1572,2450,f'0{n} / 02',31,1,muted)
def strip(fs,labels):
 for j,i in enumerate(fs):
  x=105+j*324
  im.paste(frame(i).resize((294,523),Image.Resampling.LANCZOS),(x,436))
  txt(x,1010,labels[j],32,1,blue)
def row(y,time,name,story,how,active=False):
 rule(y)
 txt(105,y+58,time,33,1,muted)
 txt(435,y+58,name,41,1,orange if active else ink)
 txt(800,y+58,story,37,1)
 txt(800,y+124,how,34,0,muted)
page(1,'就拧两颗螺丝','红柄看见了两颗螺丝。电动听见了“你歇着”。它们都没往桌子另一头看。')
strip([20,70,157,290,388],['搭把手？','就两颗。','自己拧','收工！','还有一整桌'])
row(1090,'0–2.5 秒','两个搭档','“要我搭把手吗？”','同框只露一块面板，拉手左右各一颗螺丝。')
row(1270,'2.5–5 秒','让它去歇着','“就两颗。你歇着！”','红柄挺起身子。切回双人景，让蓝色搭档退出。')
row(1450,'5–8.5 秒','看清第一颗','对槽、旋入、贴紧、拔出，木板不动。','让螺纹消失在固定耳里。拧紧的一刻给金属声。',True)
row(1630,'8.5–11 秒','换到另一边','越过拉手，按同样的顺序拧紧第二颗。','动作加快。镜头跟过去，用短促的节奏催它。',True)
row(1810,'11–13 秒','让他得意','红柄跳起，喊“收工！”','给完整的结束乐句，让故事看似讲完。')
row(1990,'13–17 秒','一变二十五','相机升高。第一块留在上面，下面还有八排。','每排三块。乐声停下，远处传来呼噜声。',True)
row(2170,'17–23 秒','叫醒搭档','红柄凑过去，碰了两下。“哥，醒醒。”','蓝色搭档睁眼，电机轻响。到这里结束。',True)
pages=[im]
page(2,'动作看得清，反转才成立','先用局部镜头试出最难的动作，再把它放回故事。以下画面按成片时间抽取。')
strip([121,132,158,189,197],['5.04 秒   对准','5.50 秒   接触','6.58 秒   旋入','7.88 秒   贴紧','8.21 秒   分离'])
txt(103,1135,'检查动作的依据',52,1)
for j,(title,sub) in enumerate([
 ('贴合','螺丝头和刀头共用转角，沿同一轴移动。固定耳留在原位。'),
 ('换位','刀头先离开左侧，越过拉手，再对准右侧。左边的螺丝不回弹。'),
 ('拉远','第一块位置不变。新露出的面板用同一个拉手模型，螺丝都未拧紧。')]):
 y=1251+j*118
 txt(106,y,'0%d'%(j+1),38,1,orange);txt(216,y,title,40,1);txt(436,y,sub,35)
rule(1584)
txt(103,1670,'上一集的流程，换个题材还能用吗？',53,1)
for j,(title,sub) in enumerate([
 ('上一集','用箱沿判断羽绒服变薄，用行李秤揭示重量。'),
 ('这一集','用固定耳判断螺丝下降，用同一张桌子揭示数量。'),
 ('新发现','对白里说“你歇着”，画面里就得让搭档离开。近景之后补回双人景。')]):
 y=1795+j*132
 txt(106,y,title,37,1,blue);txt(356,y,sub,35)
txt(105,2255,'本次验证了动作编排和连续运镜。拟人喜剧中的速度为剧情设计。',34,0,muted)
txt(105,2320,'影片未比较具体工具的实际效率，也未测试真实观众的理解或偏好。',34,0,muted)
pages[0].save('storyboard.pdf',save_all=True,append_images=[im],resolution=218,quality=94)
