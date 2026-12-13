"""Create an isolated animated variant from the locked still renderer."""
from pathlib import Path
import os,subprocess as sp
out=Path(os.environ['D']).resolve()
base=Path('../../lab/daylight')
def adapt(name,*changes):
 s=(base/name).read_text()
 for a,b in changes:
  assert s.count(a)==1,(name,a)
  s=s.replace(a,b)
 (out/name).write_text(s)
adapt('model.h',('Mesh sets[3];','Mesh sets[4];\nbool windy=false;'),('auto &s=sets[m.k','auto &s=sets[windy?3:m.k'))
adapt('green.h',(' Frame old=place(p,X*(h/8)',' windy=near && p.z>-12 && p.x<12; Frame old=place(p,X*(h/8)'),(' F=old;',' F=old;windy=false;'))
adapt('park.h',(' willow({-8.28,.07,-4.63});',' windy=true;willow({-8.28,.07,-4.63});windy=false;'))
for n in ('tower.h','lane.h'):adapt(n)
adapt('light.h',('void commit(){','#include "wind.h"\nvoid commit(){'),('i<3;i++','i<4;i++'),
 ('auto idx=', 'if(i==3)animate(g,s.tri);\n auto idx='),('g,i?2:1','g,(i==1||i==2)?2:1'),
 ('b.z,0,maxd','b.z,rayTime,maxd'),
 ('return N(x*1.3,z*5)*.4+N(x*3+z*.7,z*13)*.29+N(x*6-z*2,z*24)*.19+N(x*13,z*48)*.12;', '''float a=waveTime;
 return N(x*1.3-a*.47,z*5+a*.79)*.4+N(x*3+z*.7+a*.58,z*13-a*1.28)*.29+
 N(x*6-z*2-a*.82,z*24+a*1.34)*.19+N(x*13+a*1.16,z*48-a*2.24)*.12;'''),
 ('if(k==LIGHT)return','if(depth==0){surface=(p-viewOrigin).dot(viewAxis);kind=r.hit.geomID==3?50:k;}\n if(k==LIGHT)return'),
 ('if(k==WATER){\n float a=', 'if(k==WATER){\n float a='))
sp.run(['python',base/'type.py',out],check=True)
sp.run(['g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-I'+str(out),'-I.', 'camera.cpp','-l:libembree4.so.4','-o',out/'shoot'],check=True)
