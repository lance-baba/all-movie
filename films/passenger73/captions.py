"""Split narration at measured quiet points. 40 px glyphs on 1280 × 640."""
from pathlib import Path
import json,os,re,numpy as np
from scipy.io import wavfile
D=Path(os.environ['D'])
font='Noto Sans CJK SC'
header=f"""[Script Info]
ScriptType: v4.00+
PlayResX: 1280
PlayResY: 640
WrapStyle: 2
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.709

[V4+ Styles]
Format: Name,Fontname,Fontsize,PrimaryColour,SecondaryColour,OutlineColour,BackColour,Bold,Italic,Underline,StrikeOut,ScaleX,ScaleY,Spacing,Angle,BorderStyle,Outline,Shadow,Alignment,MarginL,MarginR,MarginV,Encoding
Style: Speech,{font},58,&H00FFFFFF,&H000000FF,&H37110D09,&H8C060504,-1,0,0,0,100,100,1,0,1,2.2,1.4,2,20,20,37,1
Style: Echo,{font},43,&H00D9EAF8,&H000000FF,&H5115171A,&H94100D09,0,0,0,0,100,100,5,0,1,1.7,1,2,20,20,43,1
Style: Title,Noto Serif CJK SC,87,&H00E5F4FC,&H000000FF,&H8A140905,&H99000000,-1,0,0,0,100,100,9,0,1,1.2,0,5,0,0,0,1
Style: Credit,{font},31,&H00ECEDE9,&H000000FF,&HA5140905,&H99000000,0,0,0,0,100,100,6,0,1,1,0,5,0,0,0,1

[Events]
Format: Layer,Start,End,Style,Name,MarginL,MarginR,MarginV,Effect,Text
"""
def tm(t):
 n=round(t*100)
 return '0:%02d:%02d.%02d'%(n//6000,n//100%60,n%100)
def log(a,b,s,style='Speech'):
 global header
 header+=f'Dialogue: 1,{tm(a)},{tm(b)},{style},,0,0,0,,{s}\n'
lines=[]
for i,(a,b,s) in enumerate(json.load(open('cues.json'))):
 text=s.rstrip('。')
 if len(text)<=15:
  lines.append((a,max(b+.12,a+1.29),text))
 else:
  idx=min([j for j,c in enumerate(text) if c in '，。'],key=lambda j:abs(j-len(text)/2))
  sr,y=wavfile.read(D/f'voice/{i}.wav')
  mid=idx/len(text)*len(y)
  step=sr//100
  search=np.arange(max(.68*sr,mid-.39*sr),min(len(y)-.68*sr,mid+.39*sr),step).astype(int)
  m=min(search,key=lambda n:abs(y[n-2*step:n+2*step].astype(float)).mean()+abs(n-mid)*.01)
  split=a+m/sr
  lines.extend([(a,split,text[:idx]),(split,b+.12,text[idx+1:])])
for idx,(a,b,s) in enumerate(lines):
 assert b<=lines[idx+1][0] if idx+1<len(lines) else b<179
 log(a,b,s)
for a,b,c in [(0.18,.59,1.01),(21.91,22.24,22.60),(60.08,60.41,60.74),(157.75,158.14,158.55)]:
 log(a,b,'叩','Echo');log(b,c,'叩  叩','Echo');log(c,c+(.14 if a==60.08 else .39),'叩  叩  叩','Echo')
for a,b in [(64.38,64.75),(165.62,166.14)]:
 log(a,b,'叩','Echo');log(b,b+.52,'叩  叩','Echo')
log(174.55,179.9,r'{\pos(640,255)\fad(860,760)}第七十三位乘客','Title')
log(175.16,179.9,r'{\pos(640,331)\fad(830,760)}ALL MOVIE    /    原创科幻短片','Credit')
Path('subtitles.ass').write_text(header)
print(len(lines),'speech captions')
