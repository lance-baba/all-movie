from pathlib import Path
import json,re,gzip,base64,os
base=Path(__file__).resolve().parent;root=base.parent;src=root/'identity';hair=root/'groom'
from actor import code
import io,subprocess,sys
from PIL import Image
out=root/'dist/live'
out.mkdir(parents=True,exist_ok=True)
subprocess.run([sys.executable,str(base/'finish.py'),'text'],check=True)
subprocess.run([sys.executable,str(base/'score.py')],check=True)
subprocess.run(['ffmpeg','-loglevel','error','-y','-i',str(base/'mix.wav'),'-b:a','96k','-movflags','faststart',str(out/'sound.m4a')],check=True)
(out/'cover.jpg').write_bytes((base/'cover.jpg').read_bytes())
def enc(x):return base64.b64encode(x).decode()
assets={}
for f in list((src/'assets').glob('*'))+[src/'look.json',base/'timing.json',root/'cinema/assets/shore.png']:
 if f.suffix in ('.jpg','.png'):
  with Image.open(f) as im:
   im.thumbnail((1280,1280))
   buf=io.BytesIO()
   im.save(buf,'WEBP',quality=87)
   data=buf.getvalue();mime='image/webp'
 elif f.suffix in ('.json','.bin','.fbx'):data=f.read_bytes();mime='application/octet-stream'
 else:continue
 assets[f.name]=[mime,enc(data)]
modules={}
for f in ['three.module.min.js','libs/fflate.module.js','curves/NURBSUtils.js','curves/NURBSCurve.js','geometries/RoundedBoxGeometry.js','loaders/FBXLoader.js']:
 modules['three' if f.startswith('three') else Path(f).name]=(src/f).read_text()
modules['hair.js']=(hair/'hair.js').read_text().replace('180:154','54:67').replace('395;i','95;i').replace('60:87','19:36').replace('base?26:38','base?15:20').replace(',34,dur',',18,dur')
modules['xiaoman.js']=(hair/'xiaoman.js').read_text()
for key,s in [('actor',code),('sea',(root/'cinema/sea.js').read_text()),('desk',(root/'cinema/desk.js').read_text()),('table',(base/'table.js').read_text())]:
 s=s.replace('document.body.append(r.domElement)','').replace('document.body.append(renderer.domElement)','').replace('window.draw=','export const draw=').replace('window.frame=','export const draw=').replace('fetch(','window.readData(')
 s=re.sub(r"return (v|r.domElement).toDataURL.*",r"return \1",s)
 s=s.replace('1152,H=648','768,H=432').replace('1280,h=720','768,h=432').replace('960,h=480','800,h=400').replace('1120,560','960,480').replace('896,896','640,640')
 modules[key]=s
subs=[]
for l in (base/'film.ass').read_text().splitlines():
 if ',Dialogue,' not in l:continue
 a,b=l.split(',')[1:3]
 def sec(v):return sum(float(t)*60**i for i,t in enumerate(v.split(':')[::-1]))
 subs.append([sec(a),sec(b),l.split('}')[-1]])
data=gzip.compress(json.dumps(dict(assets=assets,modules=modules,shots=[l.split() for l in (base/'edit').read_text().splitlines()],subs=subs),ensure_ascii=False).encode(),5)
(out/'scene.dat').write_bytes(data)
html=(base/'live.html').read_text().replace('__VOICE__','对白' if (base/'speech.wav').exists() else '配乐版，无对白音轨')
notices=''.join(p.read_text() for p in [src/'three-LICENSE',src/'libs/LICENSE-fflate.txt',src/'assets/LICENSE-Rocketbox.txt'])
html=html.replace('</html>','<!--'+notices+'--></html>')
(out/'index.html').write_text(html)
(out/'minute.html').write_text(html.replace('let packed="",sound=""',f'let packed="{enc(data)}",sound="{enc((out/"sound.m4a").read_bytes())}"').replace('url(cover.jpg)','url(data:image/jpeg;base64,'+enc((out/'cover.jpg').read_bytes())+')').replace('href="minute.html" download','hidden'))
