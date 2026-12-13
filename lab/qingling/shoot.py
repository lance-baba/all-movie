"""Bounded extensions to the approved static renderer. Run inside lab/qingling."""
from pathlib import Path
import os,sys,json,hashlib,subprocess as sp,time
d=Path(os.environ['D']).resolve();g=Path(os.environ['G']).resolve()
r=Path.cwd()
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def need(x,why):
 if not x:raise ValueError(why)
def build():
 rec=json.loads(Path('../summit/review/render.json').read_text())
 (d/'6').mkdir(exist_ok=True,parents=True)
 for f in ['volume.cfg','volume.bin','mesh.bin','direction.bin']:
  a=g/'6'/f
  need(sha(a)==rec['sets']['summit'][f],f)
  link=d/'6'/f
  if not link.exists():link.symlink_to(a)
  need(link.resolve()==a,'cache changed')
 for k in ['tracer','mountain','grid','letters']:
  file=k if k=='letters' else k+'.h'
  a=g/file
  need(sha(a)==rec[k],file)
  if k=='letters':(d/file).write_bytes(a.read_bytes());continue
  s=a.read_text()
  def change(x,y):
   nonlocal s
   need(s.count(x)==1,x);s=s.replace(x,y)
  if k=='grid':
   change('struct Hit{','#include "motion.inc"\nstruct Hit{')
   change('r.ray=ray(p,d,cap,mask)','r.ray=timedRay(p,d,cap,mask)')
   change('mat=sets[r.hit.geomID].mat[r.hit.primID]','mat=r.hit.geomID==3?surfaceIDs[face]:sets[r.hit.geomID].mat[face];if(r.hit.geomID==3)face+=20000000')
  if k=='mountain':
   change(' int k=h.mat.k;',' int k=h.mat.k;if(!depth)primary=h.face>=20000000?101:k;')
   change('V m=mix(Y,wave(p,h.t),.29f).unit();','V m=waterNormal(p,mix(Y,wave(p,h.t),.29f).unit());')
   s=s.replace('blocked(','testShadow(')
   change('return air(mix(silt,refl,fr),h.t);','''V total=air(mix(silt,refl,fr),h.t);
  if(!depth&&shotID==1)reflectedLight=total-air(silt*(1-fr),h.t);
  return total;''')
   change(' Finish l=finish(p,h);',''' if(shotID==3&&h.face>=20000000&&p.y>1.0768&&p.y<1.0772&&n.y>.9){
    V delta=p-V(-4.94,1.077,-.316);
    V norm=(Y+delta.unit()*(.111f*sinf(delta.len()*351-seconds*24)*(.53f+.47f*vibration(seconds)))).unit();
    float dist;V env=depth?V(.28):radiance(q,d-norm*(2*d.dot(norm)),1,dist);
    return mix(V(.056,.015,.003),env,.125f+.65f*powf(1-sat(-d.dot(norm)),4));
   }
   Finish l=finish(p,h);''')
   change('int num=128;', 'int num=48;')
  (d/file).write_text(s)
 inc=[d,r,(r/'../../lib/cinema').resolve(),(r/'../daylight').resolve()]
 sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',*['-I'+str(a) for a in inc],'main.cpp','-l:libembree4.so.4','-o',d/'take'],check=True)
 out={f:sha(d/f) for f in ['tracer.h','grid.h','mountain.h','letters','take']}
 (d/'build.json').write_text(json.dumps(out,indent=2)+'\n')
cfg=json.loads(Path('profile.json').read_text())
def length(i):
 a,b=cfg['cuts'][i];return b+1-a
def take(i,a,b,w,flags=0,stride=1):
 return [d/'take',str(i),str(a),str(b),str(length(i)),str(w),str(flags),str(stride)]
def movie(i,a,b,w,name,flags=0,crf=16):
 out=d/(name+'.mp4')
 tic=time.time()
 with sp.Popen(take(i,a,b,w,flags),stdout=sp.PIPE,cwd=d/'6') as p:
  sp.run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}','-r','24','-i','pipe:0','-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-c:v','libx264','-threads','2','-preset','veryfast','-crf',str(crf),'-g','24','-movflags','+faststart',out],stdin=p.stdout,check=True)
  need(p.wait()==0,name)
 print(name,b+1-a,'frames',round(time.time()-tic,2),'seconds',sha(out),flush=True)
def boards(i,w):
 from PIL import Image
 count=length(i)
 data=sp.check_output(take(i,0,count-1,w,0,(count-1)//3),cwd=d/'6')
 n=w*w//2*3
 for j in range(len(data)//n):Image.frombytes('RGB',(w,w//2),data[j*n:j*n+n]).save(d/f'look{i}-{j}.jpg',quality=93)
if __name__=='__main__':
 sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
 op=sys.argv[1]
 if op=='build':build()
 if op=='look':
  for i in sys.argv[2:]:boards(int(i),512)
 if op=='clip':
  _,_,i,a,b,w,name,*args=sys.argv
  movie(int(i),int(a),int(b),int(w),name,*map(int,args))
 if op=='masters':
  for i in map(int,sys.argv[2:]):movie(i,0,length(i)-1,cfg['width'],'shot'+str(i))
