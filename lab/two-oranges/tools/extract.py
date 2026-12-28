"""Extract frozen geometry groups. Do not modify rendering sources."""
import os,json,subprocess as sp,hashlib
from pathlib import Path as P
from PIL import Image
import numpy as np
p=P.cwd()
d=P(os.environ['D']).resolve()
w=d/'interchange'
w.mkdir(exist_ok=True)
for a,b in json.loads(P('lock.json').read_text())['files'].items():
 assert hashlib.sha256(P(a).read_bytes()).hexdigest()==b,a
src=P('main.cpp').read_text()
src=src[:src.index('int main(')]
# Capture spans between groups. The shop sequence remains identical to the tracer.
src=src.replace('#include "stock.h"',r'''
int count0[3]={0};
void flushPart(const char *name){
 for(int g=0;g<3;g++){
  auto &q=sets[g];
  if(count0[g]==q.tri.size())continue;
  string fname=string(name)+"-"+to_string(g)+".bin";
  FILE *fp=fopen(fname.c_str(),"wb");
  for(int i=count0[g];i<q.tri.size();i++){
   Face f=q.tri[i];M m=q.mat[i];
   float raw[13]={f.a.x,f.a.y,f.a.z,f.b.x,f.b.y,f.b.z,f.c.x,f.c.y,f.c.z,m.c.x,m.c.y,m.c.z,(float)m.k};
   fwrite(raw,sizeof raw,1,fp);
  }
  count0[g]=q.tri.size();
  fclose(fp);
 }
}
#include "stock.h"''')
def rewrite(header,changes):
 global src
 s=P(header).read_text()
 for before,after in changes:
  assert s.count(before)==1,before
  s=s.replace(before,after)
 src=src.replace('#include "'+header+'"',s)
rewrite('props.h',[(' cart(.347,h);',' cart(.347,h);flushPart("Cart");'),(' if(load==1){',' flushPart(beat?"Flatbed":"Parked");if(load==1){')])
rewrite('people.h',[(' Frame neck=pose',' flushPart(give?"Stack":beat==1?"Stack":beat==2?"Oranges":beat==3?"Parcel":"Orange");\n Frame neck=pose'),(' F=neck;', ' F=neck;flushPart(id?"MiraHead":"ZhouHead");')])
rewrite('shop.h',[(' route();',' route();flushPart("Street");'),(' placard({0,2.553',' flushPart("Sorting");placard({0,2.553'),(' Frame c=pose({-1.87',' flushPart("Structure");Frame c=pose({-1.87'),(' Frame locker=pose',' flushPart("Counter");Frame locker=pose'),(' Frame stall=pose',' flushPart(i==1?"FruitLeft":"Frame");Frame stall=pose')])
src+='''
int main(int argc,char**argv){
 beat=atoi(argv[1]);loc=beat==2||beat==4;scene=2;stepSize=.168;seed=8069;home::begin();
 sun=V(-.42,loc?.427f:1.24f,1).unit();
 street::shop();flushPart(loc?"FruitRight":"Lockers");
 if(beat==0){Frame f=pose({1.164,0,-.534},.28,0);street::porter(1.043,0);F=f;}
 for(int i:{0,1}){if(!i&&beat==1)continue;street::actor(i);flushPart(i?"Mira":"Zhou");}
 printf("%f %f %f\\n",sun.x,sun.y,sun.z);
 for(int i=0;i<=10;i++){
  camera(i);printf("%d %f %f %f %f %f %f %f\\n",i,eye.x,eye.y,eye.z,target.x,target.y,target.z,fov);
 }
}
'''
(w/'studio.cpp').write_text(src)
sp.run(['g++','-w','-std=c++17','-O2','-ffast-math','-fopenmp',*(f'-I{x}' for x in (p,d,p/'../../lib/cinema',p/'../daylight')),w/'studio.cpp','-l:libembree4.so.4','-o',w/'studio'],check=True)
letters=np.fromfile(d/'letters','u1').reshape(64,256,1024)
for id in range(20,44):
 im=Image.new("RGBA",(1024,256),"white")
 im.putalpha(Image.fromarray(letters[id]))
 im.save(w/f'word{id}.png')
for n,key in enumerate(['stack','loaded','gift','big','single']):
 folder=w/key
 folder.mkdir(exist_ok=True)
 with open(folder/'cameras.txt','w') as f:sp.run([w/'studio',str(n)],cwd=folder,stdout=f,check=True)
 # Same triangle stream as the original opaque scene, independent of the grouping.
 rows=[]
 for file in folder.glob('*-0.bin'):
  a=np.fromfile(file,'<f').reshape(-1,13)
  rows.append(a[a[:,12]!=6])
 a=np.vstack(rows)
 baked=np.fromfile(d/str(n)/'mesh.bin','<f').reshape(-1,3,10)
 q=a[:,:9].reshape(-1,3,3)
 q=q[(np.abs(q.mean(1))<[18,1e7,20]).all(axis=1)&(q.mean(1)[:,1]<=18)]
 assert len(q)==len(baked),(len(q),len(baked))
 assert np.allclose(q.astype('f8').sum((0,1)),baked[:,:,:3].astype('f8').sum((0,1)),rtol=.000001)
 print(key,len(q),'non-leaf opaque faces checked')
