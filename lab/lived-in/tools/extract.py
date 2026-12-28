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
  FILE *fp=fopen(fname.c_str(),"wb");if(!fp)abort();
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

# These boundaries split the very same set build into separate Blender objects.
def parts(header,entries):
 rewrite(header,[(cue, ' flushPart("'+label+'");\n'+cue) for cue,label in entries])
parts('everyday.h',[
 (' box({2.856,1.496,-3.124}', 'Windowsill plants'),
 (' for(int i=0;i<11;i++)pipe', 'Class notices'),
 (' notebook({1.018', 'Teacher desk items'),
 (' marker({1.245','Geometry book'),
 (' soft({1.225','Yellow pencil'),
 (' flask({.735','Eraser'),
 (' notebook({-1.062','Green bottle'),
 (' marker({-.83','Second notebook'),
 (' flask({-1.244','Red pencil'),
 (' flask({1.234','Copper bottle'),
 (' kids::bag({1.83','Blue bottle'),
 (' kids::bag({-1.837','Red backpack'),
 ('   notebook(p+V(.057','Display books'),
 ('   V q=p+V(-.301','Open book'),
 (' // Reading seats','Table display'),
 (' Frame f=pose({3.382','Reading stools'),
 (' for(int k=0;k<2;k++){\n  float x=2.587','Bicycle'),
 (' leaves({1.66','Cycle stands'),
 (' // A rolled','Leaves'),
 (' V p(1.819','Umbrella')
])
parts('trail.h',[
 (' flask({-1.52','Canvas bag'),
 (' hat({-1.183','Beach bottle'),
 (' // Sand moulds','Sun hat'),
 (' // Small beach','Sandcastle'),
 (' prints({.454','Sandals'),
 (' // Weathered','Hiking prints'),
 (' // Pack-sized','Route sketch'),
 (' // Two hiking','Bedroll'),
 (' for(int i=0;i<42;i++){','Walking poles'),
 (' Frame h=pose({2.08','Snow tracks'),
 (' for(int s:{1,-1}){\n  pipe({.698','Wood rack'),
 (' Frame f=pose({1.798','Porch sconces'),
 (' for(int s:{1,-1}){\n  Frame mitten','Sled and rope'),
 (' for(int i=0;i<12;i++)oval({.53','Mittens')
])
parts('neighbors.h',[
 (' // Job slip','Tape dispenser'),
 (' for(int n=0;n<7;n++)soft','Order slip'),
 (' mug({-.159','Mailers'),
 (' for(int j=0;j<3;j++){\n  V a(.018','Scissors and cup'),
 (' // A pinboard','Label rolls'),
 (' soft({-2.677','Staff board'),
 (' for(int s:{-1,1})herb','Open sign'),
 (' Frame stall=pose({-1.705','Window plants'),
 (' // Folded paper','Large basket'),
 (' basket({2.624','Bag rack')
])
# Separate the students, parcel shop actors and carts at existing pose boundaries.
src=src.replace('#include "camera.h"',P('camera.h').read_text().replace(';student(', ';flushPart("Actor A");student('))
src=src.replace('F=f;}\n if(beat!=1)street::actor(0);street::actor(1);','F=f;flushPart("Flatbed");}\n if(beat!=1)street::actor(0);flushPart("Zhou");street::actor(1);')
parts('props.h',[(' Frame f=place({0,.173,.52});','Hand cart'),(' F=f;\n}\n// A parcel','Orange tray')])
parts('people.h',[(' float smile[5][2]', 'Boxes')])
src+='''
int main(int argc,char**argv){
 const char* last[]={"Blue backpack","Book cart","Beach tracks","Stones","Loose snow","Poster and bolts","Packing bin","Small basket"};
 stageId=atoi(argv[1]);setBuild();flushPart("Location");
 addProps();flushPart(last[stageId]);actors();flushPart(stageId<6?"Actor B":"Mira");
 printf("%f %f %f\\n",sun.x,sun.y,sun.z);
 for(int i:{0,1,15}){
  if(stageId<6)townCamera(i);else cornerCamera(i);
  if(i==15)focusOnItem();
  printf("%d %f %f %f %f %f %f %f\\n",i,eye.x,eye.y,eye.z,target.x,target.y,target.z,fov);
 }
}
'''
(w/'studio.cpp').write_text(src)
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',*(f'-I{x}' for x in (p,d,p/'../../lib/cinema',p/'../daylight')),w/'studio.cpp','-l:libembree4.so.4','-o',w/'studio'],check=True)
letters=np.fromfile(d/'letters','u1').reshape(64,256,1024)
for id in range(64):
 im=Image.new("RGBA",(1024,256),"white")
 im.putalpha(Image.fromarray(letters[id]))
 im.save(w/f'word{id}.png')

for key,n in json.loads(P('profile.json').read_text())['sets'].items():
 if os.getenv('ONLY') and key not in os.environ['ONLY'].split():continue
 folder=w/key
 folder.mkdir(exist_ok=True)
 if any(folder.glob('*.bin')):
  assert not (w/(key+'.prior')).exists()
  folder.rename(w/(key+'.prior'))
  folder.mkdir()
 with open(folder/'cameras.txt','w') as f:sp.run([w/'studio',str(n)],cwd=folder,stdout=f,check=True)
 rows=[]
 for file in folder.glob('*-0.bin'):
  a=np.fromfile(file,'<f').reshape(-1,13)
  rows.append(a[(a[:,12]!=6)&(a[:,12]!=9)])
 a=np.vstack(rows)
 baked=np.fromfile(d/str(n)/'mesh.bin','<f').reshape(-1,3,10)
 q=a[:,:9].reshape(-1,3,3)
 q=q[(np.abs(q.mean(1))<[18,1e7,20]).all(axis=1)&(q.mean(1)[:,1]<=18)]
 assert len(q)==len(baked),(len(q),len(baked))
 assert np.allclose(q.astype('f8').sum((0,1)),baked[:,:,:3].astype('f8').sum((0,1)),rtol=.000001)
 print(key,len(q),'opaque faces checked')
