from render import frame, Image, ImageDraw, ImageFont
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
 txt(157,108,'先别费劲    /    01      +      生活解法反转喜剧',35,1,blue)
 txt(1483,108,'25 秒   9∶16',32,1,blue)
 txt(100,238,title,84,1)
 txt(105,352,subtitle,41,0,muted)
 rule(2395);txt(105,2450,'《箱子终于合上了》     /     编剧与分镜',30,1,muted);txt(1572,2450,f'0{n} / 02',31,1,muted)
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
page(1,'箱子终于合上了','他宁愿找压缩袋，也不愿在 35 度的天气穿羽绒服。偏偏他还没称过箱子。')
strip([23,119,196,358,534],['先看麻烦','亮出办法','看衣服变扁','以为赢了','回扣第一句话'])
row(1090,'0–4.5 秒','埋一句话','“羽绒服穿身上呗。”  “外头35度，你穿？”','白字是同行人，黄字是旅客。先让拒绝有道理。')
row(1270,'4.5–7.25 秒','交代工具','“我有压缩袋。”  圆阀切到白色抽气泵。','袋子响，电机启动。下一镜延续这段声音。')
row(1450,'7.25–13.25 秒','连续动作','盯住箱沿。衣服变扁，泵移开，箱盖落下。','同机位三维剖面。抽气、脱开和落盖分三拍。',True)
row(1630,'13.25–16.5 秒','给他赢一回','拉链一响。“看，一件都不用少！”','先给闭合的箱子，不提前露出秤。')
row(1810,'16.5–18.5 秒','换条件','“托运限重多少？”','从床上切到门边，音乐停，黑色吊带入画。')
row(1990,'18.5–21.5 秒','读数越线','读数越过 20 kg，回摆后停在 20.8 kg。','免费额度保持同屏。两声提示音后不加解释。',True)
row(2170,'21.5–25 秒','还第一句话','机场一排夏装。他穿着羽绒服，举着小风扇。','省略翻箱穿衣。先见全身，再看他满脸的汗。')
pages=[im]
page(2,'哪些动作必须拍出来？','先把对白全关掉。观众如果看不出办法怎么奏效，就把那一步留在镜头里。')
strip([178,208,237,278,313],['7.4 秒   鼓出箱口','8.7 秒   绗缝下沉','9.9 秒   薄膜收紧','11.6 秒   泵离开','13.0 秒   盖子合拢'])
txt(103,1145,'三项动作检查',54,1)
for j,(title,sub) in enumerate([
 ('抽气变薄','箱沿和毛衣固定。红衣服降下去，袋子、阀和泵同步跟随。'),
 ('合盖验证','留出停泵的时间。泵先离开，箱盖再绕后轴转下，碰合时给落音。'),
 ('称重反转','镜头里同时保留额度和读数，等数字稳定后再切机场。')]):
 y=1260+j*123
 txt(106,y,'0%d'%(j+1),38,1,orange);txt(216,y,title,40,1);txt(526,y,sub,35)
rule(1610)
txt(103,1700,'下一条开拍前，先填完这五句',54,1)
for j,line in enumerate(['谁在解决什么麻烦？他坚持原办法的理由是 ______。','两种办法放在一起，观众先看好 ______，因为 ______。','必须拍全的动作是 ______，能证明变化的固定参照是 ______。','第一次看似解决时，让 ______ 发生，答案就会改变。','最后只留下 ______ 这幅画面，删掉 ______ 这句解释。']):
 txt(109,1810+96*j,line,39)
txt(109,2315,'本集为虚构短剧。三维动画只示意动作，票面额度、重量和压缩速度均为剧情设定。',32,0,muted)
pages[0].save('storyboard.pdf',save_all=True,append_images=[im],resolution=218,quality=94)
