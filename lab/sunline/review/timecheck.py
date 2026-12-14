"""No film images. Sample only transmittance and two world rays at 24 Hz."""
import os,hashlib,json,subprocess as sp,io
from pathlib import Path
import numpy as np
d=Path(os.environ['D']).resolve()
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
for p,h in json.loads(Path('lock.json').read_text())['files'].items():assert sha(p)==h
weather=Path('weather.h').read_text().split('#include "front.h"')[0]
s=Path('front.h').read_text()
timing=s[s.index(' seconds=(flags&16)'):s.index(' width=W;height=W/2;')]
# Evaluate the same grid cells and two neighbours of each for the finite sun.
part=s[:s.index('V horizon(')]+'}\n'+s[s.index('namespace front {\nV airPath'):s.index('V aerial(')]
part=part.replace('for(int j=0;j<NS;j++)for(int i=0;i<NS;i++)','for(int j=NS/2-75;j<=NS/2+17;j++)for(int i=NS/2-106;i<=NS/2+16;i++)')
part=part.replace('int i=x,j=y;auto s=mask','int i=x,j=y;if(i<NS/2-104||i>NS/2+13||j<NS/2-73||j>NS/2+14)exit(28);auto s=mask')
direction=next(l for l in Path('main.cpp').read_text().splitlines() if l.startswith(' sun='))
cpp='''#include "engine.h"
#include "grid.h"
#include "tower.h"
#include "camera.h"
V orbit(V){return {};}
void surfaces(int&,V&,V&,V){}
'''+weather+part+'''
int main(){
 using namespace front;
 initNoise();
 '''+direction+'''
 initialize();
 auto cam=shot(0,.5f);
 auto beam=[&](float x,float y){
   V d=(cam.f+(cam.r*(x*2-1)+cam.b*(.5f-y))*cam.h).unit();
   flags=0;
   V lit=airPath({},cam.origin,d,1500.f);
   flags=4096;
   V dim=airPath({},cam.origin,d,1500.f);
   flags=0;
   V v=lit-dim;
   return v.dot(V(.2126,.7152,.0722));
 };
 float t;
 while(scanf("%f",&t)==1){
  weather(t);
 '''+timing+'''
  float a=beam(.6475f,.580f),b=beam(.66125f,.639f);
  printf("%.6f %.6f %.6f %.6f %.6f %.6f %.6f\\n",t,lightAt({0,4,0}),lightAt(head),lightAt({32,0,-29}),lightAt({0,3.6f,28}),a,b);
 }
}
'''
p=d/'timecheck.cpp'
p.write_text(cpp)
sp.run(['g++','-Wno-narrowing','-O3','-march=native','-std=c++17','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight',p,'-l:libembree4.so.4','-o',d/'timecheck'],check=True)
tests=[4.16,19.9,20.95,21.45,22.14,23.692,28.15]
args=''.join(f'{t:.9f}\n' for t in tests+[(f+.5)/24 for f in range(720)])
arr=np.loadtxt(io.BytesIO(sp.check_output([d/'timecheck'],input=args.encode())))
samples,seq=arr[:len(tests)],arr[len(tests):]
assert np.isfinite(arr).all() and len(seq)==720
assert arr[:,1:5].min()>=0 and arr[:,1:5].max()<=1
assert (samples[[0,-1],5:]==0).all() and samples[2,5:].max()>.05
delta=np.abs(np.diff(seq[:,1:],axis=0))
out={'lock':sha('lock.json'),'scope':'720 scalar samples only. Last two columns are linear luminance due to in-scattering toward the sky, ignoring foreground geometry.',
     'columns':['seconds','tower','lantern','sea','pier','ray_6475_580','ray_66125_639'],
     'samples':samples.tolist(),'max_step':delta.max(axis=0).tolist(),
     'peak_step_ending_frame':(delta.argmax(axis=0)+1).tolist(),'seq':seq.tolist()}
print({k:v for k,v in out.items() if k!='seq'})
Path('review/timecheck.json').write_text(json.dumps(out,separators=(',',':'))+'\n')
