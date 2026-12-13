"""Burn-in typography at native 2:1 delivery resolution."""
import json
from pathlib import Path
header="""[Script Info]
ScriptType: v4.00+
PlayResX: 960
PlayResY: 480
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.709
WrapStyle: 2

[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: CN,Noto Sans CJK SC,36,&H00F4F6F8,&H00FFFFFF,&H8A100B08,&H750D0904,0,0,0,0,100,100,0,0,1,1.5,1.5,5,0,0,0,1
Style: Serif,Noto Serif CJK SC,60,&H00F4F6F8,&H00FFFFFF,&HBF0E0B06,&H8A0D0904,-1,0,0,0,100,100,2,0,1,1,2,5,0,0,0,1
Style: Num,Liberation Sans,58,&H00F6F8FB,&H00FFFFFF,&H920E0B06,&H770D0904,0,0,0,0,100,100,1,0,1,1,1.5,5,0,0,0,1

[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
def tm(t):
 c=round(t*100)
 return f'0:{c//6000:02d}:{c//100%60:02d}.{c%100:02d}'
out=[]
def add(a,b,s,x,y,k=25,style='CN',extra='',fade=(205,205),align=5):
 fmt=r'\an%d\pos(%s,%s)\fs%d\blur1.4\fad(%d,%d)'%(align,x,y,k,*fade)
 out.append('Dialogue: 0,'+tm(a)+','+tm(b)+','+style+',,0,0,0,,{'+fmt+extra+'}'+s)
warm=r'\1c&H9BCCF2&'
for i,(a,b,txt) in enumerate(json.load(open('cues.json'))):
 if i==5:txt='他留下了一句话。  “大家二十天后再见。”'
 if i==34:txt='“大家，二十天后再见。”'
 if i==33:txt='他挥了挥手，说的是……'
 if i==0:
  add(a-.1,1.58,'背包找到了。',480,420,38,fade=(75,70))
  add(1.62,2.96,'人呢？',480,420,39,fade=(40,100))
 elif i==34:
  add(169.33,173.65,txt,480,381,43,'Serif',r'\fsp3',fade=(510,770))
 else:
  add(a-.04,b+.26,txt,480,422,36,extra=r'\bord2.3\blur2.2',fade=(100,135))
def rule(a,b,x,y,w=38,h=2,color=warm,fade=(250,220)):
 add(a,b,f'm 0 0 l {w} 0 {w} {h} 0 {h}',x,y,16,extra=r'\p1\bord0\shad0\blur0'+color,fade=fade,align=7)
def label(a,b,txt):
 add(a,b,txt,45,54,26,extra=r'\fsp1.25',align=4)
 rule(a,b,46,77)
for a,b,txt in [
 (.05,3.56,'小贡嘎山脚    /    情景重构'),(14.82,19.78,'2024.07.10    四川 · 野人沟'),(38.72,42.81,'计划连攀    /    五座雪山'),
 (43.65,47.89,'负重    约 35 kg'),(48.16,50.92,'07.10    傍晚 · 两岔河营地'),(51.28,53.95,'07.11    清晨'),
 (58.2,63.8,'首个目标    /    小贡嘎方向'),(68.12,72.86,'07.12    雨起'),(95.1,97.9,'第一次搜寻'),
 (105.2,107.96,'搜寻持续一周'),(120.2,124.88,'09.13    小贡嘎山脚'),(129.9,135.36,'背包内物品    /    示意'),
 (135.6,138.7,'第二次搜寻'),(160.44,165.93,'回到出发那天    /    情景重构')]:label(a,b,txt)
add(8.93,14.04,'小 贡 嘎    /    2 0 2 4',480,128,23,extra=warm+r'\fsp1',fade=(580,440))
add(9.1,14.14,'二十天后见',480,203,79,'Serif',r'\fsp8\t(0,5010,\fsp12)',fade=(750,480))
add(9.51,13.94,'SEE YOU IN TWENTY DAYS',480,270,15,'Num',r'\fsp4',fade=(850,560))
add(9.1,14.1,'情景重构  ·  非现场影像',911,364,20,align=6)
for a,b in [(30,38.49),(54,57.99),(138.75,141.74)]:
 add(a,b,'位置示意  ·  非实际轨迹',913,56,23,align=6)
label(30,34.4,'07.10    首日行程')
label(34.52,38.42,'计划全程    400 多公里')
label(54.06,57.87,'07.11    约 08:00')
label(138.8,141.7,'搜索范围示意')
def node(a,b,x,y,txt,txt2):
 add(a,b,txt,x,y-43,35,'Serif',fade=(310,140))
 add(a,b,txt2,x,y+42,23,extra=warm+r'\fsp1')
node(30,38.46,139,302,'野人沟','出发')
node(31.88,38.46,459,231,'两岔河','当晚扎营')
node(36.17,38.46,789,154,'小贡嘎','计划目标')
node(54,57.94,227,289,'两岔河','离开营地')
node(55.97,57.94,733,163,'小贡嘎','计划方向')
add(139,141.6,'背包发现处',458,196,30,'Serif')
for a,b,label,num,unit in [(85.68,88.96,'家人报警','07 / 24','二〇二四年'),(89.36,92.48,'距离约定还有','06','天'),(110.34,114.72,'约定的期限','20','天已过')]:
 add(a,b,label,75,143,29,extra=warm+r'\fsp2',align=4)
 rule(a,b,76,172,171,1)
 add(a,b,unit,76,302,23,align=4)
 add(a,b,num,72,235,83,'Num',align=4)
 if num=='07 / 24':continue
 for j in range(20):
  rule(a,b,76+15*j,348,8,4,color=r'\1c&H776D61&')
  if num!='20' and j>=14:continue
  rule(a+j*.084,b,76+15*j,348,8,4)
add(174.57,179.96,'松客  ·  小贡嘎失踪事件',480,117,39,'Serif')
rule(174.73,179.87,453,163,54,1)
add(174.65,179.96,'原片所述的搜寻未能找到松客，失踪原因尚不明确。',480,211,28)
add(174.77,179.92,'取材于神秘园《松客小贡嘎失踪事件》',480,275,23)
add(174.8,179.9,'AI 情景图与三维重构   /   合成旁白   /   非现场影像',480,314,21)
add(174.92,179.83,'ALL MOVIE    ·    GONGGA',480,394,15,'Num',warm+r'\fsp3')
Path('titles.ass').write_text(header+'\n'.join(out)+'\n')
