import numpy as np,subprocess as sp
import collections,itertools
from frames import *
def nx(pre,ns):
 data=sp.check_output(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+films[pre]+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in ns)+"'",'-fps_mode','passthrough','-pix_fmt','rgb24','-f','rawvideo','-'])
 return dict(zip(ns,np.frombuffer(data,dtype=np.uint8).reshape((-1,1280,720,3))))
def clusters(bits):
 return [(v,len(list(g))) for v,g in itertools.groupby(bits)]
def runs(bits,m):
 p=0;r=[]
 for v,n in clusters(bits):
  if n>=m and v:r.append((p,p+n))
  p+=n
 return r
if __name__=='__main__':
 a=nx('o',[206,208,215,217,222,223,225,228])
 for n,M in a.items():
  R,G,B=np.moveaxis(M,2,0).astype(int)
  mask=((R>145)&(G>133)&(B<90)&(G-B>85)&(G>R*.78)&(G<=R*1.3))
  print(n,[(x,runs(mask[:,x],6)) for x in (220,310,435)],'colors',[list(M[y,310].astype(int))for y in range(740,911,30)]if n in(222,217)else'')
