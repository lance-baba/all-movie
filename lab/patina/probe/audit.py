"""Camera reprojection residuals, centre-frame fidelity and delivery samples."""
from pathlib import Path
import os,subprocess as sp,json,hashlib
import numpy as np
from PIL import Image
d=Path(os.environ['D']).resolve()
web=d/'site'
cfg=json.load(open('profile.json'))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
sp.run(['g++','-w','-std=c++17','-DMATCHES','-O3','-ffast-math','-march=native','-fopenmp',
        '-I'+str(d),'-I../../lib/cinema','-I../daylight','probe/diagnose.cpp','-l:libembree4.so.4',
        '-o',d/'matches'],check=True)

def luma(a):return a@np.array([.2126,.7152,.0722],dtype='f')
def temporal(pairs,frames):
 def sample(frame,x,y):
  i,j=x.astype(int),y.astype(int)
  a,b=x-i,y-j
  return ((1-a)*frame[j,i]+a*frame[j,i+1])*(1-b)+((1-a)*frame[j+1,i]+a*frame[j+1,i+1])*b
 errs=[]
 for t in [8,19,30,41,52]:
  _,x,y,u,v,r,s=pairs[pairs[:,0]==t].T
  pred=(sample(frames[t-1],u,v)+sample(frames[t+1],r,s))/2
  errs.append(abs(pred-frames[t][y.astype(int),x.astype(int)]))
 dif=np.concatenate(errs)
 return {'samples':len(dif),'mean':float(dif.mean()),'p95':float(np.percentile(dif,95))}
def compare(a,b):
 delta=abs(a-b)
 return {'MAE':float(delta.mean()),'P95':float(np.percentile(delta,95)),
         'PSNR':float(10*np.log10(255**2/np.mean(delta**2)))}

report={'sources':{str(f):sha(f) for f in sorted(Path('probe').glob('*')) if f.is_file()},
        'resolver':sha(d/'combine.h'),'rigTypes':sha(d/'rigtypes.h'),'sets':{}}
for name,i in cfg['sets'].items():
 wd=d/str(i)
 clip=web/(name+'.mp4')
 if not clip.exists():continue
 sp.run([d/'matches',str(i)],cwd=wd,check=True)
 pairs=np.fromfile(wd/'matches.bin',dtype=np.float32).reshape(-1,7)
 def ppm(t,folder='rgb'):
  return np.asarray(Image.open(wd/folder/f'{120*i+t:03d}.ppm'),dtype='f')
 master=np.asarray(Image.open(wd/'hero.ppm').resize((1280,640),Image.Resampling.LANCZOS),dtype='f')
 raw=ppm(30,'raw')
 fused=ppm(30)
 decoded=sp.check_output(['ffmpeg','-loglevel','error','-xerror','-i',clip,'-pix_fmt','rgb24','-f','rawvideo','-'])
 frames=np.frombuffer(decoded,dtype=np.uint8).reshape(60,640,1280,3)
 assert all(np.any(a!=b) for a,b in zip(frames,frames[1:]))
 stills={'motion':frames[30],'first':frames[0],'last':frames[59],'raw':raw,'fusion':fused}
 for suffix,a in stills.items():
  Image.fromarray(a.astype('uint8')).save(web/f'{name}-{suffix}.webp',quality=90)
 ids=sorted({t+k for t in (8,19,30,41,52) for k in [-1,0,1]})
 metrics={'clip_sha256':sha(clip),'frames':len(frames),
          'rgb_sha256':[sha(wd/'rgb'/f'{120*i+t:03d}.ppm') for t in range(60)],
          'matching':sha(wd/'matches.bin'),
          'raw':compare(master,raw),'fusion':compare(master,fused),
          'motion':compare(master,frames[30]),'codec':compare(fused,frames[30]),
          'unencoded_residual':temporal(pairs,{t:luma(ppm(t)) for t in ids}),
          'decoded_residual':temporal(pairs,{t:luma(frames[t].astype('f')) for t in ids})}
 report['sets'][name]=metrics
 print(name, {k:v for k,v in metrics.items() if type(v)==dict},flush=True)
Path('review/diagnostics.json').write_text(json.dumps(report,indent=2)+'\n')
