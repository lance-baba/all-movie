"""Separate the shape of the transmitting cloud from the mist and integration.
Only evaluates scalar directions above the horizon. No scene or motion images.
"""
from pathlib import Path
import hashlib,os,json,subprocess as sp
from itertools import product
import numpy as np
D=Path(os.environ['D']).resolve()
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
for f,h in json.loads(Path('lock.json').read_text())['files'].items():assert sha(f)==h
versions=[Path('../sunbreak/front.h').read_text(),Path('front.h').read_text()]
weather=Path('weather.h').read_text().split('#include "front.h"')[0]
sun=next(x for x in Path('main.cpp').read_text().splitlines() if x.startswith(' sun='))
assert sun in Path('../sunbreak/main.cpp').read_text()
# Each variant has the exact deck/solar mask or airPath of one of the builds.
common="""#include "engine.h"
#include "grid.h"
#include "tower.h"
#include "camera.h"
V orbit(V){return {};}
void surfaces(int&,V&,V&,V){}
"""+weather
for a,b in product(range(2),repeat=2):
 x=versions[a]
 y=versions[b]
 cloud=x[:x.index('V horizon(')]+'}\n'
 air=y[y.index('namespace front {\nV airPath'):y.index('V aerial(')]
 moment=x[x.index(' seconds=(flags&16)'):x.index(' width=W;height=W/2;')]
 stem='study'+str(a)+str(b)
 src=D/(stem+'.cpp')
 src.write_text(common+cloud+air+'''
int main(){
 using namespace front;
 initNoise();
 '''+sun+'''
 flags=0;
 weather(21.45f);
 initialize();
 '''+moment+'''
 auto c=shot(0,.5f);
 float scale=800/(sun.dot(c.f)*c.h);
 float x=800+scale*sun.dot(c.r),y=400-scale*sun.dot(c.b);
 printf("%.6f %.6f\\n",x,y);
 // Check the continuum of positions on several parallel sunlight paths.
 float worst=0;
 for(int j=-32;j<=8;j++)for(int i=-48;i<=4;i++){
  V p=crosswind*(i*4.7f)+elevation*(j*4.7f);
  for(float t:{-450.f,-135.f,93.f,515.f,880.f})
   worst=max(worst,fabsf(lightAt(p)-lightAt(p+sun*t)));
 }
 printf("%.9f\\n",worst);
 for(int radius=200;radius<=600;radius+=40){
  for(int k=0;k<=200;k++){
   float u=(18+.1f*k)*PI/180;
   float px=(x-radius*cosf(u)-800)/800,py=(400-y-radius*sinf(u))/800;
   V d=(c.f+(c.r*px+c.b*py)*c.h).unit();
   flags=0; V visible=airPath({},c.origin,d,1500.f);
   flags=4096; V dark=airPath({},c.origin,d,1500.f);
   printf("%.9f ",(visible-dark).dot(V(.2126,.7152,.0722)));
  }
  puts("");
 }
}
''')
 sp.run(['g++','-Wno-narrowing','-O3','-march=native','-std=c++17','-ffast-math','-fopenmp','-I'+str(D),'-I.','-I../../lib/cinema','-I../daylight',src,'-l:libembree4.so.4','-o',D/stem],check=True)
 lines=sp.check_output([D/stem],text=True).splitlines()
 vp=list(map(float,lines[0].split()))
 profiles=np.array([list(map(float,l.split())) for l in lines[2:]])
 assert profiles.shape==(11,201) and np.isfinite(profiles).all()
 peaks=[round(18+(5+int(np.argmax(np.convolve(z,np.ones(11)/11,'valid'))))*.1,1) for z in profiles]
 if not a and not b:
  report=dict(lock=sha('lock.json'),sunXY=vp,radii=list(range(200,601,40)),
   note="21.45s. Pointing from sun toward lower left, degrees below left horizontal. Direct single scattering only, no geometry or film curve. Columns compare solar transmission / airPath. Spread describes appearance, not deflection.",
   cases={})
 key=['old','new'][a]+' / '+['old','new'][b]
 assert vp==report['sunXY'] and float(lines[1])<.0001
 result=dict(peak_angles=peaks,spread=round(max(peaks)-min(peaks),1),max_lightAt_change_along_sun=float(lines[1]))
 print(key,result,flush=True)
 report['cases'][key]=result
Path('review/isolate.json').write_text(json.dumps(report,indent=2)+'\n')
