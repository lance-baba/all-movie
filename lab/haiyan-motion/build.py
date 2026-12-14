"""Apply explicitly bounded motion hooks to the locked still source in a clean cache."""
from pathlib import Path as P
import subprocess as sp, os, sys, shutil, hashlib, json
os.chdir(P(__file__).resolve().parent)
src=P('../haiyan')
d=P(sys.argv[1]).resolve()
ref=P(sys.argv[2]).resolve()
d.mkdir(exist_ok=False)
for name in ['diffuse.inc','tracer.h','letters','lens']:
    shutil.copy(ref/name,d/name)
(d/'5').mkdir()
for name in ['volume.bin','volume.cfg','mesh.bin']:
    shutil.copy(ref/'5'/name,d/'5'/name)
def hook(source,name,*pairs):
    s=(src/source).read_text()
    for a,b in pairs:
        if s.count(a)!=1:raise ValueError(a)
        s=s.replace(a,b)
    (d/name).write_text(s)
hook('structure.h','hull.inc',
    ('float angle=.47;', 'rampStart=sets[0].tri.size();float angle=theta;'),
    ('F=before;', 'rampEnd=sets[0].tri.size();F=before;'),
    # The barrel is rigid. The rod slides out with the deck-end clevis.
    ('mix(p,end,.541f)','seconds==0?mix(p,end,.541f):p+(end-p).unit()*2.233245217f'),
    ('mix(p,end,.54f)','seconds==0?mix(p,end,.54f):p+(end-p).unit()*2.229117222f'))
hook('bridge.h','house.inc',('j?alarmRed:seal','signalGlass(j)'))
hook('strait.h','bay.inc',('float bend=','x-=seconds*.203f;z-=seconds*.78f;float bend='),
     ('4.91*bend','4.91*bend-seconds*.752f'),('5.238*bend','5.238*bend+seconds*1.02f'))
head='float surfaceHeight(float x,float z){'
body=(src/'strait.h').read_text().split(head)[1].split('}')[0]
path=d/'bay.inc'
path.write_text(path.read_text().replace(head,head+'if(seconds==0){'+body+'}'))
hook('spray.h','sea.inc',('float u=sat(-z/36);','V local=unship(p);float u=sat(-local.z/36);'),
     ('contour(1,u,p.y)','contour(1,u,local.y)'),('abs(x)-beam','abs(local.x)-beam'),
     ('max(z-.57f,-36.f-z)','max(local.z-.57f,-36.f-local.z)'),
     ('fb(x*5,z*21,4)','fb(x*5-seconds*1.24f,z*21-seconds*8.54f,4)'))
hook('maritime.h','shade.inc',('#include "spray.h"','#include "sea.inc"'),
     ('V n=cleanNormal(h),q=p+h.normal*.0011f;', 'V n=cleanNormal(h),q=p+h.normal*.0011f; V worldPoint=p; if(h.mat.k<TYPE)p=paintSpace(p,h.face);'),
     ('float mu=sat','p=worldPoint;float mu=sat'))
hook('camera.h','capture.inc',('#include "weather.h"',''),('#include "maritime.h"',''))
sp.run(['g++','-std=c++17','-w','-O3','-march=native','-ffast-math','-fopenmp','-I.','-I'+str(d),'-I../../lib/cinema','-I../daylight','main.cpp','-l:libembree4.so.4','-o',d/'motion'],check=True)
(d/'rest').mkdir()
sp.run([d/'motion','5'],cwd=d/'rest',check=True)
for f in ('mesh.bin','volume.cfg'):
    sp.run(['cmp',d/'5'/f,d/'rest'/f],check=True)
