from pathlib import Path
import os
from PIL import Image,ImageDraw,ImageFont
D=Path(os.environ['D'])
D.mkdir(exist_ok=True,parents=True)
# Keep the locked V09 triangle and rig interfaces. Use two independent meshes for rigid and moving parts.
model=Path('../../lab/daylight/model.h').read_text().replace('Mesh sets[3];','Mesh sets[3];int group;').replace('auto &s=sets[m.k>=TYPE?2:m.k==GLASS]','auto &s=sets[group]')
(D/'model.h').write_text(model)
rig=Path('../daylight09/rig.h').read_text().split('Rig camera(')[0]
(D/'rig.h').write_text(rig)
# These two functions are taken from the locked V09 time resolve.
s=Path('../daylight09/resolve.cpp').read_text()
(D/'tone.h').write_text(s[s.index('float tone('):s.index('void record(')])
glyphs=['09','SERVICE   /   UNIT','04','AIRLOCK','CAUTION','HOLD','07','R E S C U E','MAGNETIC  LIFT','73','BAY   04','NO STEP','08','03','ROOM  06','A1','02','▲','O R B I T A L','01']
with open(D/'type','wb') as f:
 for s in glyphs:
  font=ImageFont.truetype('/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf',196)
  img=Image.new('L',(4000,320))
  ImageDraw.Draw(img).text((12,0),s,font=font,fill=255)
  f.write(img.crop(img.getbbox()).resize((512,128),Image.Resampling.LANCZOS).tobytes())
