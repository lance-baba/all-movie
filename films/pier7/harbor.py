"""Procedural dock, beacons and industrial shoreline. Metres. Sea level zero."""
import numpy as np
from math import pi,cos,sin
from mesh import Mesh
dark=[.028,.035,.039];red=[.41,.033,.011];gold=[1,.435,.146];grey=[.28,.255,.21]
class Builder:
 def __init__(self):self.m=Mesh();self.info=[]
 def add(self,c,k):self.info.append((c,k))
 def box(self,p,d,c=grey,k=0):
  self.m.body(p,np.array(d)*.5,0,.06,N=4);self.add(c,k)
 def cyl(self,p,q,r,c=dark,k=0):
  self.m.tube([p,q],r,0);self.add(c,k)
 def sphere(self,p,d,c,k):
  self.m.body(p,d,0,1,N=6);self.add(c,k)
 def data(self):
  assert len(self.info)==len(self.m.parts)
  for part,(color,kind) in zip(self.m.parts,self.info):
   part[:,6:9]=color;part[:,9]=kind
  return self.m.data()
def pier():
 b=Builder();box=b.box;rod=b.cyl
 for l in range(15):
  x=.25-l*3
  box([x,1.79,0],[3.13,.64,5.65])
  for s in [-1,1]:
   z=s*2.38
   rod([x,-1,z],[x,1.61,z],.32,grey)
   box([x,1.36,z],[1,.32,.88])
   box([x,1.72,s*2.84],[.41,1.38,.19],dark)
   rod([x,2,z],[x,3.06,z],.034)
   for y in [2.54,3.04]:rod([x,y,z],[x-3,y,z],.027)
   if l%2==0:
    box([x,2.17,z*.76],[.47,.12,.51],dark)
    rod([x,2.16,z*.76],[x,2.54,z*.76],.141)
    b.sphere([x,2.54,z*.76],[.19,.043,.19],dark,0)
  if l%3==2:
   z=-2.3
   rod([x,2,z],[x,6.43,z],.06)
   rod([x,2,z],[x,2.85,z],.127)
   rod([x,6.43,z],[x,6.43,-1.6],.043)
   rod([x,6.42,-1.6],[x,6.1,-1.6],.031)
   b.sphere([x,6.1,-1.6],[.28,.102,.28],dark,0)
   b.sphere([x,5.97,-1.6],[.119,.143,.119],gold,3)
 # Tall taper of a marine lantern with a heavy cast gallery and glazed lamp.
 for i in range(14):
  a=i*pi/7;d=np.array([cos(a),0,sin(a)])
  e=np.array([cos(a+pi/7),0,sin(a+pi/7)])
  rod([0,2.08,0],[0,6.69,0],.877,red) if i==0 else None
  rod(d*1.19+[0,6.56,0],d*1.19+[0,7.41,0],.024)
  for y in [6.98,7.41]:rod(d*1.19+[0,y,0],e*1.19+[0,y,0],.015)
  rod(d*.73+[0,6.69,0],d*.73+[0,8.25,0],.032)
  rod(d*.55+[0,5.25,0],d*1.21+[0,6.56,0],.054)
 b.sphere([0,6.62,0],[1.35,.137,1.35],dark,0)
 b.sphere([0,8.27,0],[.92,.34,.92],dark,0)
 rod([0,8.47,0],[0,9,0],.034)
 b.sphere([0,8.98,0],[.115,.115,.115],dark,0)
 rod([0,6.75,0],[0,8.25,0],.38,red,4)
 for y in np.arange(6.88,8.22,.16):rod([0,y,0],[0,y+.026,0],.394,dark)
 for z in [-.2,.2]:rod([.919,2.1,z],[.919,6.61,z],.028)
 for y in np.arange(2.31,6.61,.31):rod([.921,y,-.2],[.921,y,.2],.021)
 box([-.932,3.12,0],[.284,1.04,.63],red)
 return b.data()
def coast():
 b=Builder();rng=np.random.default_rng(67213)
 for i in range(61):
  x=i*4.7-140;z=rng.uniform(-94,-68);h=rng.uniform(1.7,6.1)
  b.box([x,h*.5-1,z],[6,h+2,7],dark)
  for j in range(3):
   if rng.random()<.5:continue
   b.box([x+j*1.27-1.3,h-.8,z+3.5],[.45,.32,.27],gold if i%4 else [.48,.8,1],3)
  if i%9==4:
   H=h+rng.uniform(7,19)
   for s in [-1,1]:
    b.cyl([x+s*2,0,z],[x,H,z],.32)
    b.cyl([x,H,z],[x+9*s,H+s*3,z],.193)
    b.cyl([x,H+4,z],[x+9*s,H+s*3,z],.062)
   b.cyl([x,H,z],[x,H+4,z],.14)
   b.cyl([x+8,H+2.63,z],[x+8,H-5,z],.055)
   b.sphere([x,H+4,z],[.16,.15,.16],red,3)
 return b.data()
def wall():
 b=Builder();rng=np.random.default_rng(992)
 for i in range(255):
  x=12+rng.uniform(0,5);z=rng.random()*35+1
  y=rng.uniform(-.54,.67)+.85*(x-12)
  b.m.body([x,y,z],rng.uniform(.53,1.65,3),0,.57,N=4)
  b.m.parts[-1][:,:3]+=rng.uniform(-.16,.16,b.m.parts[-1][:,:3].shape)
  b.add([.11,.12,.117],0)
 return b.data()
