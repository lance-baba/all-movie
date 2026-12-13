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
def rule(a,b,x,y,w=38,h=2,color=warm,fade=(250,220)):
 add(a,b,f'm 0 0 l {w} 0 {w} {h} 0 {h}',x,y,16,extra=r'\p1\bord0\shad0\blur0'+color,fade=fade,align=7)
def label(a,b,txt):
 add(a,b,txt,45,54,26,extra=r'\fsp1.25',align=4)
 rule(a,b,46,77)
for i,(a,b,txt) in enumerate(json.load(open('cues.json'))):
 tint=warm if i in (1,2,21,29,33,34,35) else ''
 add(a-.06,b+.22,txt,480,423,37,extra=r'\bord2.5\blur1.7'+tint,fade=(93,125))
add(11.54,16.38,'第七码头',490,207,90,'Serif',r'\fsp19',fade=(690,530))
add(11.83,16.37,'P I E R    0 7',482,277,21,'Num',warm+r'\fsp4',fade=(630,510))
label(29.18,33.16,'雷达  /  目标  0')
label(44.85,48.86,'二十年前')
label(68.56,72.44,'失事当晚  /  航迹示意')
for x,y,k,c in [(725,82,'进港航道',''),(219,344,'白鹭号',warm),(805,269,'防波堤',r'\1c&H99C7FF&')]:
 add(68.57,72.46,k,x,y,26,extra=c)
add(77,81.5,'值班室',480,156,25,extra=warm+r'\fsp5')
for t in range(77,82):
 add(t,min(t+1,81.5),'02:17:%02d'%(t-60),480,228,61,'Num',fade=(0,0))
add(77,81.5,'事故时间    02:18:00',480,309,23)
for t in range(82,120):
 add(t,t+1,'00:%02d'%(120-t),866,53,32,'Num',warm if t>=110 else '',fade=(0,0))
add(125.26,128.8,'02:18:00',842,57,33,'Num',warm)
add(178.25,180,'第七码头    /    ALL MOVIE',480,209,30,'Serif',fade=(130,225))
add(178.25,180,'原创虚构故事   ·   AI 情景图   ·   三维动画   ·   合成配音',480,267,22,extra=warm,fade=(130,225))
Path('titles.ass').write_text(header+'\n'.join(out)+'\n')
