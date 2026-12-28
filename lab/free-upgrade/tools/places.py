"""Render alternative in-world signs against verified scene caches, leaving originals intact."""
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp,json,shutil,hashlib,ast
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
base=Path(os.environ['D']).resolve()
old=Path(os.environ.get('SCHOOL',base.parent/'school')).resolve()
lib=Path('../after-school')
book=json.loads((lib/'review/render.json').read_text())
d=base/'locales'
d.mkdir(exist_ok=True)
assert sha(old/'letters')==book['letters']
assert sha(old/'tracer.h')==book['tracer']
lines=json.loads(Path('tools/signs.json').read_text())
assert len(lines)==24 and not any(0x3400<=ord(c)<=0x9fff for s in lines for c in s)
(d/'letters').write_bytes(bytes(64*262144))
with open(d/'letters','r+b') as f:
 for i,s in enumerate(lines):
  a=Image.new('L',(1024,256));b=ImageDraw.Draw(a)
  name='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
  font=ImageFont.truetype(name,204,index=2)
  font=font.font_variant(size=min(204,int(204*969/font.getlength(s))))
  b.text((512,120),s,font=font,anchor='mm',fill=255)
  x,y,x2,y2=a.getbbox()
  assert x>0 and y>0 and x2<1024 and y2<256,(s,x,y,x2,y2)
  f.seek((i+20)*262144);f.write(a.tobytes())
out={'letters':sha(d/'letters'),'source':sha(lib/'review/render.json'),'signs':sha(Path('tools/signs.json'))}
for name,i in json.loads((lib/'profile.json').read_text())['sets'].items():
 s=old/str(i)
 wd=d/str(i)
 wd.mkdir(exist_ok=True)
 rec=book['sets'][name]
 for k in ['mesh.bin','volume.bin','volume.cfg','hero']:
  assert sha(s/('hero.ppm' if k=='hero' else k))==rec[k]
 shutil.copyfile(s/'volume.bin',wd/'volume.bin')
 dest=Path('places')/name
 sp.run([old/'lens',str(i),'1920','3','en.ppm','0','0'],cwd=wd,check=True)
 p=wd/'en.ppm'
 print(name,rec['hero']==sha(p),flush=True)
 out[name]=sha(p)
 Image.open(p).save(str(dest)+'.jpg',quality=94,subsampling=0,optimize=True)
Path('review/places.json').write_text(json.dumps(out,indent=2)+'\n')
