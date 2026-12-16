"""Extract head only. Run on pinned MakeHuman data without running MakeHuman."""
import hashlib,json,sys
from pathlib import Path
import numpy as np
def extract():
 v=[];groups={};group=''
 for l in Path('base.obj').read_text().splitlines():
  a=l.split()
  if not a:continue
  if a[0]=='v':v.append(list(map(float,a[1:4])))
  if a[0]=='g':group=a[1]
  if a[0]=='f':groups.setdefault(group,[]).append([int(i.split('/')[0])-1 for i in a[1:]])
 return np.array(v),groups
def target(key):
 d=np.zeros_like(v);rows=np.loadtxt(key+'.target');d[rows[:,0].astype(int)]=rows[:,1:];return d
def both(key):
 return target(key.replace('*','left'))+target(key.replace('*','right'))
v,g=extract()
young=v+target('asian-male-young')
quads=np.array(g['body'])
quads=quads[young[quads,1].max(1)>5.59]
idx,faces=np.unique(quads.flatten(),return_inverse=True)
faces=faces.reshape(-1,4)
data={}
for who in ('young','old'):
 person=v+target('asian-male-'+who)
 eye=person[np.unique(g['joint-l-eye'])].mean(0)
 scale=np.array([.030/eye[0],.105,-.100])
 data[who]=((person[idx]-[0,eye[1],eye[2]])*scale-[0,0,.078]).astype('f')
for k,name in [('closure','eye-*-closure'),('wide','eye-*-opened-up'),('slit','eye-*-slit'),('lift','eyebrows-*-up'),('inner','eyebrows-*-inner-up'),('down','eyebrows-*-down'),('smile','mouth-corner-puller'),('jaw','mouth-open'),('press','mouth-compression')]:
 data[k]=((both(name) if '*' in name else target(name))[idx]*[.102,.105,-.100]).astype('f')
np.savez_compressed('hm08.npz',faces=faces.astype('i'),**data)
print(len(idx),len(faces),data['young'].min(0),data['young'].max(0))
