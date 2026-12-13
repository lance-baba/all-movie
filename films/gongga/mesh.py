"""Deterministic metre-scale scree, field equipment, and river mesh."""
import numpy as np
from functools import lru_cache
from numpy import sin,cos,pi
@lru_cache(None)
def grid(w,h):
 i=(np.arange(w*h).reshape(h,w)[:-1,:-1,None]+np.array([0,1,w,1,w+1,w])).astype('i')
 u,v=np.meshgrid(np.linspace(0,1,w),np.linspace(0,1,h))
 return u,v,i.flatten()
def unit(a):return a/np.maximum(1e-7,np.linalg.norm(a,axis=-1,keepdims=True))
class Mesh:
 def __init__(self):self.parts=[];self.idx=[];self.count=0
 def patch(self,a,u,v,k,col=1,n=None):
  if n is None:n=unit(np.cross(np.gradient(a,axis=1),np.gradient(a,axis=0)))
  vert=np.concatenate((a,n,np.stack([u,v,u*0+k,v*0+col],-1)),axis=-1).reshape(-1,10)
  self.parts.append(vert.astype('f'));self.idx.append(grid(*u.shape[::-1])[2]+self.count);self.count+=len(vert)
 def body(self,o,r,k,e=.38,shade=1,N=40):
  u,v,_=grid(N*2+1,N+1);p=u*2*pi;t=(v-.5)*(pi-.0001)
  b=lambda x:np.sign(x)*abs(x)**e
  a=np.stack([b(cos(t))*b(sin(p)),b(sin(t)),b(cos(t))*b(cos(p))],-1)
  if k in [2,3]:
   a*=1+(np.sin(a*23.+np.roll(a,1,-1)*7)*np.cos(np.roll(a,2,-1)*17))*.014
  self.patch(a*r+o,u,v,k,shade)
 def tube(self,pts,r,k):
  a=np.array(pts);d=unit(np.gradient(a,axis=0))
  x=unit(np.cross(d,[0,1,0] if abs(d[0,1])<.95 else [0,0,1]));y=np.cross(d,x)
  u,v,_=grid(10,len(a));p=2*pi*u[...,None]
  self.patch(a[:,None,:]+r*(cos(p)*x[:,None,:]+sin(p)*y[:,None,:]),u,v,k)
 def data(self):return np.vstack(self.parts),np.concatenate(self.idx)
def pack(m):
 m.body((0,.125,0),(.19,.132,.377),2)
 m.body((0,.203,-.012),(.153,.092,.22),2,.57,.86)
 m.body((0,.184,-.292),(.194,.109,.11),2,.46,.97)
 m.body((0,.094,.26),(.192,.076,.125),3,.45,.56)
 p=np.linspace(0,2*pi,112)
 for side in [-1,1]:
  m.body((side*.174,.121,.058),(.048,.084,.174),2,.42,.61,19)
  for z in [-.19,-.14,.139]:
   m.body((side*.192,.14,z),(.017,.085,.014),4,.4,1,10)
  m.tube([(side*.14,.216,-.215),(side*.157,.223,-.12),(side*.153,.223,.112),(side*.127,.212,.194)],.004,4)
  for j in range(7):
   m.tube([(side*.166,.217,-.16+j*.04),(side*.206,.177,-.14+j*.04)],.0021,5)
 for z in [.123,-.118]:
  m.body((0,.15,z),(.192,.142,.018),4,.52,1,30)
  m.body((.043,.294,z),(.038,.009,.026),6,.28,1,18)
  for x in [.012,.07]:
   m.body((x,.302,z),(.004,.002,.017),4,.32,1,8)
  m.body((.042,.304,z),(.011,.0015,.012),4,.34,1,10)
  for d in [-1,1]:m.tube([(-.101,.28,z+.014*d),(-.064,.289,z+.014*d),(.001,.29,z+.014*d)],.00065,5)
 for x in [-.064,.064]:
  m.body((x,.282,-.259),(.016,.008,.091),4,.31,1,18)
  m.body((x,.293,-.224),(.021,.008,.023),6,.32,1,12)
 u,v,_=grid(45,9)
 a=np.stack([.071+.295*u,.298-.085*u*u+v*.0001,.126+.027*(v-.5)+.058*u],-1)
 m.patch(a,u,v,7)
 m.tube([(-.06,.187,-.4),(-.054,.188,-.468),(0,.192,-.486),(.054,.188,-.468),(.06,.187,-.4)],.007,4)
def tent(m):
 u,v,_=grid(100,90)
 a=(v-.5)*pi
 xyz=np.stack([1.1*(u*2-1)*(.89+.17*abs(sin(a))),1.03*cos(a)*(1-.42*(2*u-1)**2),.925*sin(a)],-1)
 xyz[:,:,1]+=.02+.013*sin(u*71+v*19)*cos(a)
 m.patch(xyz,u,v,9)
 for d in [-1,1]:
  w,q,_=grid(45,55);b=(q-.5)*pi
  m.patch(np.stack([d*1.1*(.89+.17*abs(sin(b)))+.0*w,.021+w*.6*cos(b),.925*sin(b)],-1),w,q,9)
  i=np.arange(len(a));m.tube(xyz[i,i if d==1 else 99-i]+[0,.026,0],.014,4)
  for side in [-1,1]:
   m.tube([[.85*d,.5,.52*side],[1.45*d,.02,1.3*side]],.004,5)
def local(scene):
 m=Mesh();rng=np.random.default_rng(67213)
 river=scene=='river'
 def bed(x,z):
  if river:return -.28+.35*np.maximum(0,abs(x)-.91)
  return -.023+np.maximum(0,np.hypot(x,z)-1.1)*(.12+.065*np.sin(x+z*.56))
 u,v,_=grid(95,95);x=(u-.5)*25;z=(.5-v)*25
 m.patch(np.stack([x,bed(x,z),z],-1),u,v,1)
 if river:
  u,v,_=grid(160,260)
  m.patch(np.stack([(u-.5)*4.9,u*0,(.5-v)*17],-1),u,v,8)
 elif scene=='camp':tent(m)
 elif scene!='plain':pack(m)
 for count,d,r,N in [(670,11,.39,10),(680,3.1,.16,7),(868,1.35,.052,6)]:
  for x,z,s in rng.uniform(-1,1,(count,3)):
   x*=d;z*=d;rad=(.59+.4*s)*r
   if abs(x)<.22+rad and abs(z)<.41+rad:continue
   if not river and abs(z)<1.+rad and abs(x)<1.2+rad and (scene=='camp' or rad>.11):continue
   if river and (abs(x)<1.27 or abs(x-1.45)<.7 and -1.2<z<1.3):continue
   if not river and abs(x)<3 and abs(z)<5 and rad>.15:continue
   u,v,_=grid(N+1,N);a=2*pi*u;b=(v-.5)*3.139
   dirs=np.stack([np.sin(a)*np.cos(b),np.sin(b),np.cos(a)*np.cos(b)],-1)
   vertex=np.sign(dirs)*abs(dirs)**rng.uniform(.63,1.18)
   distort=rng.uniform(.76,1.17,u.shape);distort[:,-1]=distort[:,0]
   vertex*=distort[...,None]
   vertex[:,:,1]+=vertex[:,:,0]*rng.uniform(-.35,.35)
   vertex*=rad*np.array([1,rng.uniform(.44,1.13),rng.uniform(.61,1.24)])
   m.patch(vertex+[x,bed(x,z)-rad*.17,z],u,v,1,rng.uniform(.38,1.43))
 return m.data()
