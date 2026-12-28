"""Orthographic macro. Coordinate system: x along axle, y down textile, z above it."""
from PIL import Image,ImageDraw
import numpy as np
W,H=720,1280
rng=np.random.default_rng(337)
R=119
Y,X=np.mgrid[:H,:W].astype('f')
def rgb(light,color):
 return np.uint8(np.clip(light[:,:,None]*np.array(color,dtype='f'),0,255))
base=1+.13*np.sin(X*.97+Y*1.55)+.07*np.cos(X*1.65-Y*1.25)+rng.normal(0,.149,X.shape)
base*=1.14+.34*np.sin(Y*.014+X*.006)+.19*np.cos(.03*X-.001*Y)+.20*np.sin(.05*Y+.02*X)
base*=.67+.43*X/W
cloth=rgb(base,(36,32,31))
# Folded edge and stitching
for xx in [14,647]:
 for k in range(22):
  cloth[:,xx+k]=np.uint8(cloth[:,xx+k]*(.37+.94*k/22))
 for i in range(0,H,16):cloth[i:i+9,xx+24:xx+26]=[77,67,61]
N=950
u=np.linspace(-1,1,25)
cx=rng.uniform(102,531,(N,1));cy=rng.uniform(160,1098,(N,1))
for j in range(6):
 cx[80*j:80*j+80]=rng.uniform(147,480)+rng.normal(0,9,(80,1))
 cy[80*j:80*j+80]=rng.uniform(230,1020)+rng.normal(0,11,(80,1))
a=rng.uniform(0,6.28,(N,1));l=rng.uniform(11,53,(N,1))
hx=cx+l*u*np.cos(a)+rng.normal(0,9,(N,1))*u**2
hy=(cy+l*u*np.sin(a)+rng.normal(0,9,(N,1))*u**2)/.866
keep=(hx.min(1)>61)&(hx.max(1)<585)
tones=rng.integers(75,226,N)
def render(u):
 p=np.clip((u-.035)/.86,0,1)
 sy=1190-1260*p*p*(3-2*p)
 y=sy/.866
 # Contact shadow and fibres before rolling
 dy=Y-sy
 shadow=1-.78*np.exp(-((dy-8)/97)**2)*np.clip((X-19)/81,0,1)*np.clip((657-X)/68,0,1)
 image=Image.fromarray(np.uint8(cloth*shadow[:,:,None]))
 d=ImageDraw.Draw(image)
 phi=(hy-y)/R
 yy=.866*(y+R*np.sin(phi))-.5*R*(1-np.cos(phi))
 visible=(phi>=0)&(.866*np.cos(phi)-.5*np.sin(phi)<0)
 for i in np.where((hy.min(1)<y)|(~keep))[0]:
  pts=list(zip(hx[i],hy[i]*.866))
  s=int(tones[i]*max(.35,min(1,(sy-cy[i,0])/105)))
  d.line(pts,(s,int(.91*s),int(.81*s)),width=1+(i%11==0))
 # Ray intersection with cylinder for shading and the moving paper seam
 top=int(sy-R*.5)-120
 v,x=np.mgrid[0:241,0:720].astype('f')
 v=(v+top-sy+.5*R)/R
 nz=np.sqrt(np.maximum(0,1-v*v))
 angle=np.arcsin(np.clip(v,-1,1))
 phase=(angle-y/R+.4+.0005*x)%(2*np.pi)
 edge=np.exp(-((phase-3)/.022)**2)
 li=(.62+.36*nz-.17*v+.054*np.exp(-((v+.41)/.19)**2)-.13*edge+.038*np.exp(-((phase-3.04)/.024)**2))
 li*=.89+.11*x/W
 li+=.015*np.sin(phase*317+x*17.12)
 roll=Image.fromarray(rgb(li,(255,242,218)))
 alpha=Image.fromarray(np.uint8(255*((abs(v)<1)&(x>=58)&(x<592))))
 mid=round(sy-R*.5)
 d.ellipse((39,mid-118,78,mid+118),fill='#d6c09e',outline='#a99174',width=3)
 d.ellipse((47,mid-95,71,mid+95),fill='#493326')
 for j in range(587,720):
  r=95-48*min(1,(j-587)/80)**.47+max(0,j-665)*.093
  for k in range(-int(r),int(r)+1):
   h=k/r;g=(.67+.32*(1-h*h)-.24*h+.25*np.exp(-((h+.56)/.16)**2))*(.7 if j<607 else 1)
   d.point((j,mid+k),(int(g*124),int(g*178),int(g*150)))
 image.paste(roll,(0,top),alpha)
 for i in np.where(visible.any(1)&keep)[0]:
  ids=np.where(visible[i])[0]
  if len(ids)>1:
   c=int(tones[i]*.33+100)
   d.line(list(zip(hx[i,ids],yy[i,ids])),(c,int(.93*c),int(.85*c)),width=1)
 return image
if __name__=='__main__':
 out=Image.new('RGB',(1000,356))
 for j,t in enumerate([0,.31,.5,.66,1]):out.paste(render(t).resize((200,356)),(j*200,0))
 out.save('trial.jpg',quality=94)
