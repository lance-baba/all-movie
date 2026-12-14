from pathlib import Path
import sys,shutil,subprocess as sp,hashlib,json,os
base=Path(__file__).resolve().parent
repo=base.parents[1]
src=repo/'lab/ignition'
old,d=[Path(n).resolve() for n in sys.argv[1:]]
d.mkdir()
def edit(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for scene in ['carriage','haiyan','ignition','haiyan-motion']:
    sp.run([sys.executable,'skills/cinematic/gate.py','lab/'+scene,'art' if scene in ('carriage','haiyan') else 'plan'],cwd=repo,check=True)
for name in ('tracer.h','letters','diffuse.inc','2/volume.bin','3/volume.bin'):
    (d/name).parent.mkdir(exist_ok=True)
    shutil.copyfile(old/name,d/name)
# Regenerate the original shader adapters in scratch space without recompiling the old entry point.
sp.run([sys.executable,'-c',(src/'build.py').read_text().split("sp.run(['g++'")[0],d],cwd=src,check=True)
cam=edit((src/'camera.cpp').read_text(),'power=wet?remap(.71,.86,t):0;', '''auto flash=[&](float x){return remap(x,x+.078f,t)*remap(x+.48f,x+.36f,t);};
  power=wet?flash(3.01f)+flash(4.10f):0;''')
(d/'camera.cpp').write_text(cam)
s=(src/'main.cpp').read_text()
s=edit(s,'int i=y*w+x;V sum;', 'if(grid && (x%8!=4||y%8!=4))continue; int i=y*w+x;V sum;')
s=edit(s,'V j=jitter(frame);','bool grid=getenv("GRID49"); V j=jitter(frame);')
(d/'three.cpp').write_text(s)
s=(src/'resolve.cpp').read_text()
s=edit(s,'int radius=w==512?0:7;', 'int radius=(w==512||getenv("DIRECT"))?0:7;')
s=edit(s,' precipitation(s,image,mid.data,w);',''' if(getenv("DIRECT")){
  for(int i=0;i<n;i++) image[i]=mid.data[i].col()*(s.ev*(1-.256f*(sq((i%w+.5f)/h-1)+sq(.5f-(i/w+.5f)/h))));
 }
 if(getenv("METER")){
  for(int y=4;y<h;y+=8)for(int x=4;x<w;x+=8){
   V c=image[y*w+x];c=mix(V(lum(c)),c,.888f);
   for(float v:{c.x,c.y,c.z}) putchar(clamp(int(255*powf(sat(film(v)),.4545f)+.5f),0,255));
  }
  return;
 }
 precipitation(s,image,mid.data,w);''')
(d/'resolve.cpp').write_text(s)
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../../lab/daylight','-I../../lib/v10rc/coach',d/'three.cpp','-l:libembree4.so.4','-o',d/'run'],cwd=src,check=True)
(d/'binding.json').write_text(json.dumps({n:digest(d/n) for n in ('run','letters','2/volume.bin','3/volume.bin','camera.cpp','three.cpp','resolve.cpp','glass.inc','car.inc')},indent=2))
