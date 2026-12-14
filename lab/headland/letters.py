from pathlib import Path
import os
from PIL import Image,ImageFont,ImageDraw
d=Path(os.environ['D'])
font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',384)
a=Image.new('L',(900,450))
ImageDraw.Draw(a).text((5,0),'07',font=font,fill=255)
(d/'letters').write_bytes(a.crop(a.getbbox()).resize((1024,256),Image.Resampling.LANCZOS).tobytes())
f=Path('../understory/field.h').read_text()
f=f.replace('anchor(-11.5,-.23,-14.45)','anchor(-17,-1.2,-12.6)').replace('pitch=.366f','pitch=.647f')
f=f.replace('V ambient(V p,V n,V geo){','float daylight=1;\nV ambient(V p,V n,V geo){').replace('if(cloudy())return open+V(.065,.072,.082)+((flags&8)?V():bleed);','')
f=f.replace('cloudy()?q.cloud:q.skylit','q.skylit').replace('cloudy()?q.returnSky:q.bleed','q.bleed')
f=f.replace('open=open+lobe(q.skylit)','open=open+mix(lobe(q.cloud)*.23f,lobe(q.skylit),daylight)').replace('bleed=bleed+lobe(q.bleed)','bleed=bleed+mix(lobe(q.returnSky)*.23f,lobe(q.bleed),daylight)')
f=f.replace('indirect(p+geo*.28f)*.38f','indirect(p+geo*.28f)*(.38f*daylight)')
assert 'anchor(-17' in f and 'float daylight=' in f
(d/'grid.h').write_text(f.replace('daylight','solarShare'))
s=Path('../understory/light.h').read_text()
(d/'diffuse.inc').write_text(s[s.index('float lum('):s.index('void expose(')])
(d/'dolly.inc').write_text(Path('../qingling/camera.cpp').read_text().split('Rig photograph')[0])
