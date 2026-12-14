"""Probe the exact solar transmission calculation, without rendering film frames."""
import os,json,hashlib,subprocess as sp,io
from pathlib import Path
import numpy as np
d=Path(os.environ['D']).resolve()
base=Path.cwd()
def sha(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
lock=json.loads(Path('lock.json').read_text())
for f,h in lock['files'].items():assert sha(f)==h
# Restrict the physical shadow grid to a 144 m patch. Extract just the source
# of the time curves, sun direction, and cloud/light integrator. No raster code.
weather=Path('weather.h').read_text().split('#include "front.h"')[0]
s=Path('front.h').read_text()
timing=s[s.index(' seconds=(flags&16)'):s.index(' width=W;height=W/2;')]
s=s[:s.index('V horizon(')]+'}\n'
needle='for(int j=0;j<NS;j++)for(int i=0;i<NS;i++)'
assert s.count(needle)==1
s=s.replace(needle,'for(int j=NS/2-15;j<=NS/2+15;j++)for(int i=NS/2-15;i<=NS/2+15;i++)')
direction=next(l for l in Path('main.cpp').read_text().splitlines() if l.startswith(' sun='))
cpp='''#include "engine.h"
#include "grid.h"
#include "tower.h"
V orbit(V){return {};}
void surfaces(int&,V&,V&,V){}
'''+weather+s+'''
int main(){
 using namespace front;
 initNoise();
 '''+direction+'''
 initialize();
 float t;
 while(scanf("%f",&t)==1){
  weather(t);
 '''+timing+'''
  printf("%.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f\\n",t,rain,seaFog,solarShare,lightAt({0,4,0}),lightAt(head),lightAt({32,0,-29}),lightAt({0,3.6f,28}));
 }
}
'''
p=d/'check-sun.cpp'
p.write_text(cpp)
sp.run(['g++','-Wno-narrowing','-O3','-march=native','-std=c++17','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight',p,'-l:libembree4.so.4','-o',d/'check-sun'],check=True)
tests=[4.16,16.2,19.9,21.45,22.14,28.15]
args=''.join(f'{t:.9f}\n' for t in tests+[(f+.5)/24 for f in range(720)])
arr=np.loadtxt(io.BytesIO(sp.check_output([d/'check-sun'],input=args.encode())))
samples,seq=arr[:len(tests)],arr[len(tests):]
vals=seq[:,4:]
assert np.isfinite(arr).all() and len(seq)==720
assert vals.min()>=0 and vals.max()<=1 and samples[2,4]<.01 and samples[-1,4]>.85
assert samples[3,5]<samples[3,4] and samples[3,6]>samples[3,4]
out={'scope':'Scalar light samples only, not playback or a video. Transmittance is separate from exposure and direct irradiance.',
     'lock':sha('lock.json'),'columns':['t','rain','sea_extinction','ambient_mix','tower','beacon','sea','pier'],
     'samples':samples.tolist(),'timing_samples':len(vals),
     'max_frame_step':np.abs(np.diff(vals,axis=0)).max(axis=0).tolist(),
     'peak_step_ending_frame':(np.abs(np.diff(vals,axis=0)).argmax(axis=0)+1).tolist(),
     'first_half_transmission_s':[float(seq[np.flatnonzero(c>.5)[0],0]) for c in vals.T]}
print(out)
Path('review/sun.json').write_text(json.dumps(out,indent=2)+'\n')
