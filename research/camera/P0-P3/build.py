import os,sys,fitz,math,html,base64
from notes import *
from pathlib import Path
from fontTools.ttLib import TTFont
from fontTools import subset
from hashlib import sha256
import re
colors=['#f8f6ef','#182d27','#066555','#b54927','#536963','#cdd7cf','#e6eee7','#103c33','#f7fcf8','#f6b57a','#bbd6c8','#d89565','#ecdfcc']
def C(ix):
 s=colors[ix];return tuple(int(s[i:i+2],16)/255 for i in [1,3,5])
B=Path('/workspace/shared/downloads')
name='lens-research-P0-P3'
D=fitz.open()
W=480;H=830;L=28;A=W-2*L
styles={'N':'NotoSansCJK-Regular','B':'NotoSansCJK-Bold','S':'NotoSerifCJK-Bold'}
def fonts():
 st=''.join(Path('notes.py').read_text().splitlines())+Path('build.py').read_text()+(''.join(map(chr,range(32,127)))+'。，“”‘’《》·×｜、—－：；！％～？…【】（）①②③−')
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
 text(W-L,36,('%02d   /   28'%num),12,'B',b,'r')
 line(L,50,W-L,50,2 if dark else 5)
def head(t,sub):
 text(L-1,96,t,27,'S',1,maxw=A+2)
 text(L,127,sub,14.8,'N',4,maxw=A)
colors+=['#225775','#67508a','#983d30','#143c51','#ffcb7b','#132d3b','#d8e6e9','#f2eae5','#eae7f0']
colors[7]='#112d39'; colors[0]='#faf9f4'; colors[1]='#1b2e36';colors[5]='#ccd5d4';colors[10]='#c0d4d5';colors[9]='#ffcb7b'
acc=[2,13,14,15];lt=[6,19,21,20]
dest=[]
def go(x,y,w,h,num):
 dest.append((p.number,(x,y,x+w,y+h),num-1))
def back(n):
 line(L,785,W-L,785)
 text(L,809,'返回目录    /    02',12,'B',2)
 go(L,786,155,40,2)
 text(W-L,809,'仅供研究     ·     原片未改动',11.5,'N',4,'r')
def refsbar(refslist,ac):
 line(L,785,W-L,785)
 x=L; y=808
 for i in refslist:
  label='%02d  %s'%(i,refs[i-1][0])
  w=text(x,y,label,11.6,'B',ac)
  line(x,812,x+w,812,ac,.55);anchor(x-2,786,w+5,34,refs[i-1][3]);x+=w+19
 text(W-L,808,'目录   /   02',11.6,'B',ac,'r');go(W-107,786,85,36,2)
def stamp_pic(f,x,y,w,label,c):
 pic(f,x,y,w)
 t=y+w*16/9
 v='%.2f 秒'%(int(f[1:])/24+.0000001)
 z=text(x,t+19,v,11.5,'B',c)
 v2=extent(label,12,'B')
 if w-v2-z<5: print('label',f,label,w-v2-z)
 text(x+w,t+19,label,12,'B',1,'r',maxw=w-z-5)
def cover():
 top(1,'镜头语言研究    /    第二辑',7)
 text(L,114,title,37.2,'S',8,maxw=A)
 text(L+1,155,sub,18,'B',9)
 pic('d185',L,193,210);pic('d199',L+214,193,210)
 text(L,593,'07.71 秒    /    螺纹外露',13,'B',10)
 text(L+214,593,'08.29 秒    /    螺帽贴合',13,'B',10)
 para(L,641,intro,17.8,28,'N',8)
 line(L,709,W-L,709,4)
 text(L,745,'P0  —  P3       /       5 部短片       /       20 个问题',15.2,'B',9)
 text(L,794,'研究范围限于成片和文献分析，未做试拍或改片。',12.5,'N',10)
 text(W-L,794,'目录   ›',13,'B',9,'r');go(L,716,A,94,2)
def toc():
 top(2,'阅读索引')
 head('先看哪一页？','点章节可直接跳转。每页下方都能打开对应的原始资料。')
 for i,((rank,t,subt),r,stop) in enumerate(zip(sections,[3,9,13,18],[8,12,17,22])):
  y=156+i*111; c=acc[i]
  line(L,y,W-L,y);rect(L,y+23,36,25,c);text(L+18,y+41,rank,14,'B',8,'m')
  text(L+47,y+42,t,20,'S',c);text(W-L,y+41,'%02d  —  %02d'%(r,stop),13.3,'B',c,'r')
  para(L,y+77,subt,14.6,20,'N',1)
  go(L,y+2,A,106,r)
 line(L,601,W-L,601)
 for i,(s,r) in enumerate([('五部短片，哪些地方还需要语言帮忙？',23),('原片时间轴和各镜头的起始帧',24),('取样方法、动作和读数的依据',25),('研究文献、制作访谈及原文链接',26)]):
  y=635+i*39
  text(L,y,str(r),13.2,'B',3);text(L+40,y,s,14.6,'B',1);text(W-L,y,'›',16,'B',2,'r')
  go(L,y-22,A,36,r)
 line(L,779,W-L,779);text(L,805,'图片均为成片原帧。图下时间以各片开头为零点。',12.6,'N',4)
def plate(num,q):
 g,tag,t,subt,fs,h1,a,h2,b,n,rl=q
 ac=acc[g]
 top(num,sections[g][0]+'    /    '+tag)
 rect(L,25,6,13,ac)
 text(L-1,94,t,26.4,'S',1,maxw=A+1)
 text(L,125,subt,14.3,'N',4,maxw=A)
 w=136;y=147
 for j,(f,label) in enumerate(fs):stamp_pic(f,L+144*j,y,w,label,ac)
 line(L,422,W-L,422)
 nq=len(lines(n,A-30,14.1,'N'))
 nh=nq*21.3+24;ny=768-nh
 sz=15.5;ld=23.8
 while True:
  count=len(lines(a,A,sz,'N'))+len(lines(b,A,sz,'N'))
  left=ny-(453+26+36+26+(count-2)*ld)
  if left>=18 or sz<14.05:break
  sz-=.19;ld-=.27
 yy=453
 for h,tb in [(h1,a),(h2,b)]:
  text(L,yy,h,17.8,'B',ac,maxw=A)
  last=para(L,yy+27,tb,sz,ld,'N',1)
  yy=last+36
 if ny-last<15 or sz<14.5:print('note gap / sz',num,ny-last,sz)
 rect(L,ny,A,nh,lt[g]);rect(L,ny,3,nh,ac)
 para(L+15,ny+27,n,14.1,21.3,'N',1,w=A-30)
 refsbar(rl,ac)
def matrix():
 top(23,'五片对照')
 head('只看画面，能懂到哪一步？','以下是对无声、看不懂文字时的推测，未对观众做理解测试。')
 for i,(k,f,a,b) in enumerate(cards):
  y=146+i*126;line(L,y,W-L,y)
  pic(f,L,y+9,60)
  text(L+78,y+35,'《'+films[k]+'》',17.5,'B',2)
  para(L+80,y+63,a,14.4,20,'N',1,w=A-80)
  para(L+80,y+91,b,13.2,19,'N',4,w=A-80)
  go(L,y+3,A,121,[3,4,5,6,8][i])
 back(23)
def timelines():
 top(24,'样本与镜头')
 head('97 秒里，51 个连续镜头','每格代表一个镜头。同一比例尺下，越长的格子表示停留越久。')
 for j,(id,ns) in enumerate(cuts.items()):
  y=166+j*103
  text(L-7,y,'《'+films[id]+'》',16.7,'B',1)
  text(W-L,y,'%d 秒    /    %d 镜'%(ns[-1]//24,len(ns)-1),13.3,'B',2,'r')
  for i,(u,v) in enumerate(zip(ns,ns[1:])):
   x=L+u/528*A;r=L+v/528*A
   rect(x,y+14,r-x-1.2,22,[2,13][i%2])
  text(L,y+60,'起始帧    '+'   '.join(map(str,ns[:-1])),11.8,'N',4,maxw=A)
  line(L,y+77,W-L,y+77)
 para(L,696,'同一镜头内可以先摇盒再开盖。相同动作也能跨过切点继续。这里只统计观看时的连续镜头，五部片各自开场，片与片之间不计切换。',15,23,'N',1)
 back(24)
def methods():
 top(25,'取样说明')
 head('读数从哪里来？','原片用于观察，机位和动作记录用于核对，研究文献提供解释。')
 yy=168
 for h,s in checks:
  text(L,yy,h,16.5,'B',2)
  last=para(L,yy+24,s,14.5,21.5,'N',1)
  yy=last+35
 print('methods end',last)
 back(25)
def bibliography():
 for i,(a,b) in enumerate([(0,8),(8,16),(16,23)]):
  top(26+i,'资料索引   /   '+str(i+1))
  head(['理解与调度','视线、摄影与光影','转场与动画表现'][i],'点每一条打开原文。简述为与本次看片相关的部分。')
  for j in range(a,b):
   _,h,s,url=refs[j];y=149+(j-a)*77
   line(L,y,W-L,y)
   text(L,y+29,'%02d'%(j+1),15,'B',3);text(L+36,y+29,h,14.1,'B',2,maxw=A-54)
   text(L+36,y+54,s,13.2,'N',1,maxw=A-38)
   text(W-L,y+29,'›',17,'B',2,'r');anchor(L,y+2,A,72,url)
  if i==2:para(L,725,'原片取帧只用于研究。电脑动画、专业电影与竖屏短剧的观看条件不同，文献不提供这些短片的流量预测。',13.3,19.5,'N',4)
  back(26+i)
def build():
 fonts();cover();toc()
 for k,q in enumerate(pages,3):plate(k,q)
 matrix();timelines();methods();bibliography()
 for pp,r,n in dest:
  D[pp].insert_link({'kind':fitz.LINK_GOTO,'from':fitz.Rect(r),'page':n,'to':fitz.Point(0,0)})
 tocdata=[[1,title,1],[1,'目录',2]]
 for i,q in enumerate(pages,3):
  if i in [3,9,13,18]:
   k=q[0];tocdata.append([1,sections[k][0]+'  '+sections[k][1],i])
  tocdata.append([2,q[2],i])
 D.set_toc(tocdata+[[1,k,i]for i,k in enumerate(['跨片对照','时间轴','取样方法','阅读资料'],23)],collapse=1)
 D.set_metadata({'title':title+'   /   '+sub,'author':'先别费劲 · 研究笔记','subject':'P0 至 P3 · 第二辑'})
 D.save(name+'.pdf',garbage=4,deflate=True)
if __name__=='__main__':build()
