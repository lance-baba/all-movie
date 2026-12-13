"""Typeset opaque enamel faces. Insert station-only shading hooks without changing the two source trees."""
from pathlib import Path
import os
from PIL import Image,ImageFont,ImageDraw
p=Path(os.environ['D'])
labels=['青   岭','Q I N G L I N G','溪 口   ←                         →   云 松','1','售 票 处','行 车 时 刻 表','青 岭 站','出 口   →','候 车 室','386','公里','12','3','6','9','QINGLING','请 在 黄 线 内 候 车','检 票 口']
with (p/'letters').open('wb') as f:
 for i,s in enumerate(labels):
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto'+('Serif' if i in (0,6,11,12,13,14) else 'Sans')+'CJK-Bold.ttc',185,index=2)
  img=Image.new('L',(4600,350))
  ImageDraw.Draw(img).text((8,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
# The generated file is also fingerprinted in the per-shoot manifest.
source=Path('../understory')
s=(source/'light.h').read_text()
def patch(a,b):
 global s
 if s.count(a)!=1:raise RuntimeError(a)
 s=s.replace(a,b)
patch('#include "patina.h"','// Finish entry is included by main.cpp.')
patch('if(cloudy()||flags&16)return c;', 'if(flags&16)return c;')
patch('float optical=.0044f*t+.079f*max(0.f,t-21);','float optical=(cloudy()?.0081f:.0042f)*max(0.f,t-5.f)+.0032f*max(0.f,t-38.f);')
patch('mix(c,V(.242,.339,.413)','mix(c,cloudy()?V(.63,.709,.764):V(.376,.536,.68)')
patch('if(!h.find(o,d))','if(!h.find(o,d,520))')
patch('int k=h.mat.k;', 'int k=h.mat.k;\n#include "transport.inc"')
patch('Finish l=surface(p,closeNormal(h),h.mat);','Finish l=finish(p,h);')
patch('Finish sediment=surface(point,closeNormal(bed),bed.mat);','Finish sediment=finish(point,bed);')
patch('V m=wave(p,h.t);','V m=mix(Y,wave(p,h.t),.29f).unit();')
patch('ball()*(leaf?.166:.118)','ball()*(k==CROWN?.029f:leaf?.166:.118)')
patch('c=mix(c,clampV(reflection,0,2.8f),amount*fr);','c=mix(c,clampV(reflection,0,2.8f),amount*(k==CROWN?.41f+.54f*fr:fr));')
patch('(.0077+.065f*powf(mu,5))','(.0029+.014f*powf(mu,5))')
s=s.replace('#include "transport.inc"',Path('transport.inc').read_text())
# The platform is high above the track. Translate the same grid in metres.
f=(source/'field.h').read_text()
assert f.count('anchor(-11.5,-.23,-14.45)')==1
(p/'grid.h').write_text(f.replace('anchor(-11.5,-.23,-14.45)','anchor(-11.5,-1.61,-14.45)'))
patch('V rightSun,upSun;','')
patch('V radiance(V o,V d,int depth,float &length){','V rightSun,upSun;\nV radiance(V o,V d,int depth,float &length){')
patch(' if(!cloudy()&&lambert>0&&!blocked(p+s*.002f,s,70)){\n  solar=directSun*lambert;\n  if(leaf&&k!=fallen)trans=directSun*(.117f+.965f*powf(sat(d.dot(s)),7));\n }',Path('direct.inc').read_text())
patch(' if(k==fallen&&!(flags&2)){',Path('lamplight.inc').read_text()+' if(k==fallen&&!(flags&2)){')
patch('if(!cloudy()&&!(flags&16)&&closest.empty())atlas();','if(!cloudy()&&closest.empty())atlas();')
patch('ball()*(k==CROWN?.029f:leaf?.166:.118)','ball()*(k==CROWN?.019f:leaf?.166:k==SLEEPER?.19:.068)')
patch('V(.376,.536,.68)','V(.378,.55,.687)')
(p/'mountain.h').write_text(s)
