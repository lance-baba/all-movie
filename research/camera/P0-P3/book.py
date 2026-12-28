from pathlib import Path
import re,fitz,base64,html,math,os,sys
from fontTools import subset
from fontTools.ttLib import TTFont
from hashlib import sha256
links=[
('迪士尼动画工作室','Layout & Final Layout','人物、道具和摄影机怎么共同安排画面。','https://www.disneyanimation.com/process/layout/'),
('迪士尼动画工作室','Animation','表演、预备动作、时间与后续动作。','https://disneyanimation.com/process/animation/'),
('John Lasseter   ·   1987','Principles of Traditional Animation Applied to 3D Computer Animation','动作的准备、呈现以及重量感。','https://users.cs.northwestern.edu/~animation/Lasseter_1987.pdf'),
('Reframing Cinema','Editing: Constructing Time and Space','视线匹配、正反打、轴线与叙事空间。','https://pressbooks.pub/reframingcinema/chapter/editing/'),
('Tim J. Smith   ·   2011','Watching You Watch There Will Be Blood','帽子和转头怎样引起实测视线的转移。','https://www.davidbordwell.net/blog/2011/02/14/watching-you-watch-there-will-be-blood/'),
('J. Joy & P. Padakannaya   ·   2023','Effect of Subtitles on Gaze Behavior during Shot Changes','英语影片字幕与注视位置的眼动实验。','https://pmc.ncbi.nlm.nih.gov/articles/PMC10723748/'),
('James Monaco','The Language of Film: Signs and Syntax','摄影机移动与变焦的透视差别。','https://sites.dwrl.utexas.edu/visualrhetoric/wp-content/uploads/sites/25/2016/02/Monaco-Language-of-Film_Syntax.pdf#page=20'),
('Andrew Stanton 访谈   ·   Animation World Network','Stanton Powers Up WALL•E','导演谈打火机、背景灯光和焦点。','https://www.awn.com/animationworld/stanton-powers-wall-e'),
('雅克·塔蒂《玩乐时间》   ·   SAUL Studio','Bricolage in Playtime  /  Fig. 6','餐厅玻璃门碎后，门把手如何延续动作。','https://saulstudio.ie/wp-content/uploads/2016/04/2010-Book.pdf#page=93')]
links.append(('迪士尼动画工作室   ·   SIGGRAPH 2025','The Art of Crowds Animation','前后层次、明暗和细节怎样引导视线。','https://cdn.disneyanimation.com/uploads/publications/SIGGRAPH_2025_The_Art_of_Crowds_Animation.pdf#page=2'))
data=[
('对照剪辑','第二次倒，才看懂第一次','两个盒子做同一件事，观众就有了比较的依据。',
[('a135','一团下坠'),('a304','零星落下'),('a335','两碗同框')],
[('相似的构图，先让眼睛认路','两次都是手在右上，盒口朝向左下方的面。第一回，葱花连成一块，第二回颗粒之间露出空隙。落点相近，变化就集中在葱花的形状和数量上。'),
 ('俯拍改变了观众的任务','前面要跟着葱花往下看。到 13.50 秒，两个碗上下排开，碗沿的青色和橙色还能对上前面的画面。现在眼睛可以在两碗之间来回看，直接比较。')],
'两次倾倒隔着好几个镜头，靠记忆作比较。俯拍让观众在同一幅画面里看清差别。',[1,4]),
('动作与因果','看到摇散，就看懂格板了吗？','结果很直观。解释盒子为什么管用，多了一步。',
[('a189','聚在一侧'),('a222','颗粒腾空'),('a247','分散落下')],
[('眼睛要找的，其实是一条小缝','整只盒子上下晃是大动作。要判断里面的板也会上下滑，还得盯住黄色板沿和透明盒底之间的距离。可葱花也在跳，手指又透过盒壁露出来。'),
 ('两句字幕各做了一件事','“底下这块板”点出位置，“能把冻葱花摇散”解释用途。画面足以交代前后的差别，关掉声音、不读字幕时，观众能否把变化归因到格板上，仍待验证。')],
'英语片眼动研究发现，字幕出现会吸引视线。受试者的母语并非英语，不能据此断定中文竖屏观众错过了格板。',[3,6]),
('视线与空间','他一低头，你也会往下看吗？','同样一张脸，放在不同时刻，观众会读出不同意思。',
[('a47','质疑'),('a168','看到结果'),('a366','开始圆场')],
[('特写给表情，方向交代关系','五段单人近景里，脸都靠近中央。切到谁，谁的表情就最清楚。两个人和桌上的盒子从未一起入画，观众很少有机会同时看到一个人动手，另一个人怎么反应。'),
 ('动作也能把目光带到别处','《血色将至》中，保罗边说话边摆弄帽子。他一低头，眼动记录里许多人的视线也跟着下移。另一次细小的转眼只带动了三人。线索的强弱有差别。')],
'两个人之间可以想象出一条线。从线的同一侧拍，通常容易保持左右关系。仅凭两个正面近景，无法断定摄影机越过了这条轴线。',[4,5]),
('空间层次','一个镜头里，谁在抢眼？','画面中有几样东西，跟眼睛先注意哪一样，是两个问题。',
[('a12','两盒并排'),('b128','线索在身侧'),('b336','两人同框')],
[('厨房的两只盒子，客厅的两个人','开头两盒一高一低，盖子颜色也不同。白盖盒抬起时，橙盖盒留在台面上，两者的差异就有了参照。《找到了》结尾两人同框，男主举起钥匙，女主看向他，两人的反应可以一起看。'),
 ('背景有生活气息，线索仍可能很小','中图的窗框、靠枕、盆栽交代了房间。黄色声纹在深色衣服上很醒目，可放到整个人和整间客厅里，就只占很小一块。手机上能认出人，未必能同时认出线索。')],
'迪士尼的动画论文用一群小狗举例。前排更亮、细节更多，视线就有了落点。景深之外，明暗和细节的分布也能拉开主次。',[1,10]),
('信息顺序','他还在找，观众已经能猜了','《找到了》把声音的位置画出来，让人自己发现矛盾。',
[('b225','右边在响'),('b242','拍了左边'),('b288','挂件现身')],
[('一个画面里，可以同时读两条线索','他说“兜里没有”时，脸、衣兜和黄色声纹都在画面里。弧线从画面右边冒出来。稍后他拍的是画面左边。记住两边的位置，就能提前猜到哪边有钥匙。'),
 ('声音和画面，各自补了一半','铃声反复出现，说明东西还在附近。弧线把声音落到具体的口袋上。到钥匙真的被掏出来，猜中的人等来了证实，没留意弧线的人则在这时才知道。')],
'《找到了》让观众有机会比人先知道。《撒葱花》把用途留到后面，让人回头重看刚才的失败。笑点来自这段时间差。',[1,5]),
('动画节奏','葱花落下，尴尬才刚开始','落下很快。给观众看清后果的时间，反而更长。',
[('a138','刚碰到面'),('a159','盒子退出'),('a160','切到反应')],
[('三分之一秒的下落','葱团从盒口滑落到接触面条，大约用 8 帧。相邻画面里，它越落越快，碰到面后轻轻一弹。一个闷响落在接触点附近，整团的分量就有了。'),
 ('接下来的两段，各有 22 帧','从碰到面到切脸，约 0.92 秒，盒子还在退，画面继续靠近碗。接着男主低头瞪眼，又占约 0.92 秒。先让人看到出了什么事，再看他能说什么。')],
'动作总共花多久，决定节奏。相邻帧之间的距离越大，动作越快。这里的“停一拍”给了人反应时间，画面仍然在动。',[2,3]),
('机位与光学','画面变大，相机就往前了吗？','位置、取景范围、清晰范围，分别影响三种感受。',
[('a168','表情放大'),('a414','筷子夹紧'),('a432','葱团抬高')],
[('看多大，和从哪儿看','男主愣住时，摄影机位置基本不变，视野收窄，脸显得更大。夹葱时，镜头朝着升起的葱团，机位本身却在降低。葱团身后从面条换成了深色灶台，轮廓也更清楚。'),
 ('观众会看清哪里','《机器人总动员》导演斯坦顿谈到伊芙拿着打火机那一幕。背景的节日灯变成一圈圈柔光，仍看得出灯光的气氛，细节却退到后面，角色更突出。')],
'站在原地放大，物体之间的遮挡关系保持不变。换个站位，前后景的关系会变。调焦又是另一件事，它改变清晰的位置。',[7,8]),
('动作与笑点','同一团葱花，怎么就成了优点？','结尾让观众重新理解几秒前已经见过的东西。',
[('a398','筷子靠近'),('a432','整团提起'),('a461','看他一眼')],
[('筷子合拢，理由就有了','筷尖先分开靠近，再合拢，最后整团离开面条。前面嫌它冻得太结实，眼下恰好靠这点把它夹走。他说“还能夹回来”，明明在嘴硬，画面偏偏替他作了证。'),
 ('电影里的另一种用法','雅克·塔蒂的《玩乐时间》里，餐厅玻璃门碎了，门把手还在。门童拿着它，照旧为客人开门。手臂划过的弧线，让已经消失的门在观众脑子里又出现了。')],
'门没了，开门的动作还在。葱花没变，评价它的理由却反过来了。两个笑点都需要观众记得道具先前的样子。',[2,9])]
title='镜头里的第二层意思'
desc='两部竖屏动画的画面研究'
intro='同样是一个动作，什么时候让观众看清它，会影响观众是抢先猜到答案，还是到最后才会心一笑。'
intro2='这团葱花，掉下去是麻烦，夹起来就成了他的理由。'
method='按成片里画面是否连续来数。原片每秒 24 帧，从第 0 帧起计时。图下标的是取帧时刻，四舍五入到百分之一秒。'
notes=[
('同一镜头里，发生了两件事','制作表写了 13 段。第 252 帧，也就是 10.50 秒，记录从“摇散”进入“开盖”。手指开始接近盒盖，取景随盖子抬高，厨房背景和盒子的位置连续变化。两段动作共用一个镜头。'),
('这份研究能说明什么','两片都能用物件的位置和动作传达信息。《撒葱花》最明确的是结果对照，最难只靠画面确认的是格板的作用。《找到了》用两边口袋的位置差，给观众留了猜答案的机会。'),
('仍不知道什么','没有对本片观众做眼动或静音理解测试。无法判断有多少人注意到格板、看懂了笑点，更不能从两部片子推断播放量或完播率会怎样变化。')]
spans=[0,30,60,88,112,160,182,280,324,352,380,446,480]
labels=['两盒','他问','她答','摇盒','倒出','愣住','摇散和开盖','撒下','两碗','圆场','夹起','看他']
names=['画面研究','动作与因果','动画节奏','信息顺序','对照剪辑','动作与笑点','机位与光学','视线与空间','场面调度','原片核对','研究出处']
colors=['#f8f6ef','#182d27','#066555','#b54927','#536963','#cdd7cf','#e6eee7','#103c33','#f7fcf8','#f6b57a','#bbd6c8','#d89565','#ecdfcc']
def C(ix):
 s=colors[ix];return tuple(int(s[i:i+2],16)/255 for i in [1,3,5])
B=Path('/workspace/shared/downloads')
name='camera-language-study'
D=fitz.open()
W=480;H=830;L=28;A=W-2*L
styles={'N':'NotoSansCJK-Regular','B':'NotoSansCJK-Bold','S':'NotoSerifCJK-Bold'}
def fonts():
 st=''.join(Path('book.py').read_text().splitlines())+(''.join(map(chr,range(32,127)))+'。，“”‘’《》·×｜、—－：；！％～？…【】（）①②③−')
 for k,n in styles.items():
  o=Path(k+sha256(st.encode()).hexdigest()[0:8]+'.ttf')
  if not o.exists():
   options=subset.Options()
   options.layout_features=[];options.hinting=False;options.desubroutinize=True
   f=TTFont(n+'.otf');ss=subset.Subsetter(options=options);ss.populate(text=st);ss.subset(f);from as_ttf import convert;convert(f,o)
  FONT[k]=(str(o),fitz.Font(fontfile=str(o)))
FONT={}
def rect(x,y,w,h,c):
 p.draw_rect((x,y,x+w,y+h),color=None,fill=C(c))
def line(x1,y1,x2,y2,c=5,wt=.7):
 p.draw_line((x1,y1),(x2,y2),color=C(c),width=wt)
def extent(s,sz,k='N'):return FONT[k][1].text_length(s,fontsize=sz)
def text(x,y,s,sz=16,k='N',c=1,align='l',maxw=None):
 w=extent(s,sz,k)
 if maxw and w>maxw:
  sz=sz*maxw/w;w=maxw
  if sz<10.7: print('small',s,sz)
 if align=='r':x-=w
 if align=='m':x-=w/2
 if x<3 or x+w>W-2 or y>H-2:print('out of bounds',len(D),s[:20],x,x+w,y)
 p.insert_text((x,y),s,fontsize=sz,fontname='F'+k,color=C(c))
 return w
def lines(s,w,sz,k):
 res=[];row='';bad='的。，、！？：；”’）》】」％'
 for t in re.findall(r'[a-zA-Z0-9.]+|.',s):
  if extent(row+t,sz,k)>w+.05:
   if t in bad and len(row)>1:
    spill=row[-1:];row=row[:-1]
   elif row and row[-1] in '“《‘（【「':spill=row[-1:];row=row[:-1]
   else:spill=''
   res.append(row.rstrip());row=spill+t.lstrip()
  else: row+=t
 return res+[row]
def para(x,y,s,sz=15.5,ld=24,k='N',c=1,w=A):
 a=lines(s,w,sz,k)
 for i,l in enumerate(a):text(x,y+i*ld,l,sz,k,c)
 return y+(len(a)-1)*ld
def pic(f,x,y,w):
 h=w*16/9; p.insert_image((x,y,x+w,y+h),filename=f+'.jpg',keep_proportion=True)
def anchor(x,y,w,h,url):
 p.insert_link({'kind':fitz.LINK_URI,'uri':url,'from':fitz.Rect(x,y,x+w,y+h)})
def top(num,section,theme=0):
 global p
 p=D.new_page(width=W,height=H)
 for k,(file,f) in FONT.items():p.insert_font(fontname='F'+k,fontfile=file)
 rect(0,0,W,H,theme)
 dark=theme==7
 a=9 if dark else 3;b=10 if dark else 2
 rect(L,25,6,13,a)
 text(L+14,36,'先别费劲    /    '+section,12,'B',b)
 text(W-L,36,('%02d   /   11'%num),12,'B',b,'r')
 line(L,50,W-L,50,2 if dark else 5)
def head(t,sub):
 text(L-1,96,t,27,'S',1,maxw=A+2)
 text(L,127,sub,14.8,'N',4,maxw=A)
def references(rr):
 line(L,782,W-L,782)
 text(L,806,'延伸阅读',11.4,'B',4)
 nick=['动画布局','动画表演','动画原理','空间剪辑','眼动记录','字幕研究','摄影与透视','导演访谈','影片分析','画面层次']
 x=L+65
 for i in rr:
  s='%02d  %s'%(i,nick[i-1]);w=text(x,806,s,11.5,'B',2)
  line(x,810,x+w,810,2,.55);anchor(x-3,785,w+6,32,links[i-1][3]);x+=w+21
 text(W-L,806,'仅供研究',11.2,'N',4,'r')
def plates(lst,y=149):
 w=(A-16)/3;yt=y+w*16/9
 for i,(f,lab) in enumerate(lst):
  x=L+i*(w+8);pic(f,x,y,w)
  text(x,yt+19,'%.2f 秒'%(int(f[1:])/24+.00000001),11.4,'B',3)
  text(x+w,yt+19,lab,12.0,'B',1,'r')
 return yt
def build():
 fonts()
 top(1,'镜头语言研究',7)
 text(L,109,title,38,'S',8,maxw=A)
 text(L+1,148,desc,17.5,'B',9)
 for i,(f,s) in enumerate([('a135','05.63 秒    /    掉下来'),('a432','18.00 秒    /    夹回去')]):
  x=L+i*217;pic(f,x,179,207)
  text(x,571,s,13,'B',10)
 text(L,617,intro2,17.5,'B',8,maxw=A)
 para(L,653,intro,16.4,26,'N',10)
 line(L,734,W-L,734,2)
 text(L,762,'主片    《各有各的好处》  ·  撒葱花篇       /       对照    《找到了》',12.7,'B',8,maxw=A)
 text(L,798,'插图均取自原片。本文只做研究，未改片，未写入制作规范。',12.3,'N',10,maxw=A)
 for num,(tag,t,sub,lst,blocks,ob,rr) in enumerate(data,2):
  top(num,tag);head(t,sub);bot=plates(lst)
  line(L,bot+34,W-L,bot+34)
  y=bot+63
  for header,s in blocks:
   text(L,y,header,17.8,'B',2)
   z=para(L,y+25,s,15.65,23.5);y=z+34
  q=lines(ob,A-28,14.3,'N');height=25+len(q)*21.1;yy=765-height
  rect(L,yy,A,height,6);rect(L,yy,3,height,2)
  para(L+15,yy+28,ob,14.3,21.1,'N',1,A-28)
  print(num,'body to note gap %.1f'%(yy-z))
  references(rr)
 top(10,'原片核对')
 head('20 秒里，镜头切了几次？','全片 480 帧，按画面连续性数出 12 个镜头，中间有 11 次切换。')
 for i in range(12):
  a=spans[i];b=spans[i+1];x=L+a/480*A;w=(b-a)/480*A
  rect(x,159,w-1.2,39,11 if i in [1,2,5,9,11] else (4 if i==8 else 2))
  text(x+w/2-.5,183,str(i+1),11.8,'B',1 if i in [1,2,5,9,11] else 8,'m')
 for j in range(5):
  x=L+j*A/4;line(x,202,x,207,4)
  text(x,223,str(j*5)+' 秒',11.3,'N',4,'r' if j==4 else ('m' if j else 'l'))
 for x,c,s in [(28,2,'手、物件与桌面  310 帧'),(204,11,'人物近景  142 帧'),(350,4,'两碗  28 帧')]:
  rect(x,243,9,9,c);text(x+15,252,s,12.1,'B',1)
 line(L,269,W-L,269)
 y=301
 for i,(hdr,body) in enumerate(notes):
  text(L,y,hdr,17.6,'B',2)
  y=para(L,y+26,body,15.6,24,'N',1)+37
 print('09','last',y-37)
 text(L,633,'11 个切点所在帧',12.9,'B',2)
 text(L,658,'30    60    88    112    160    182    280    324    352    380    446',13.4,'N',4,maxw=A)
 line(L,681,W-L,681)
 text(L,711,'计数口径',14.2,'B',3)
 para(L,737,method+'  时长只描述这部片子。',13.5,20,'N',4)
 text(L,806,'核对两部原片及其制作记录。图中每一格的宽度对应镜头时长。',11.9,'N',4)
 top(11,'研究出处')
 head('资料与证据','点击各条可查阅原文。两部短片的解读来自本次分析。')
 for i,(a,b,c,url) in enumerate(links):
  y=145+i*61
  line(L,y,W-L,y)
  text(L,y+24,str(i+1).zfill(2),15.5,'B',3)
  text(L+35,y+23,a,14.4,'B',2,maxw=A-42)
  text(L+35,y+46,c,13.7,'N',1)
  text(W-L-2,y+36,'›',20,'B',2,'r')
  anchor(L,y+2,A,59,url)
 line(L,763,W-L,763)
 text(L,789,'两部原片均为 720 × 1280、每秒 24 帧的竖屏动画。',12.6,'N',4)
 text(L,809,'研究不含新分镜、试拍或制作要求。',12.6,'N',4)
 D.set_toc([[1,title,1]]+[[1,x[0]+'   /   '+x[1],i+2] for i,x in enumerate(data)]+[[1,'原片核对',10],[1,'研究出处',11]])
 D.set_metadata({'title':title+'  |  '+desc,'author':'先别费劲 · 画面研究','subject':'仅供研究'})
 D.save(name+'.pdf',deflate=True,garbage=4)
if __name__=='__main__':build()
