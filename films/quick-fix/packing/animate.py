import ctypes as ct,numpy as np,sys,os
from math import pi
from PIL import Image
from pathlib import Path
src=Path('scene.py').read_text()
exec(src[src.index('def sp('):src.index('objects=[mesh')])
index=np.array(faces)[:,[0,1,2,0,2,3]].reshape(-1)
engine=ct.CDLL('./light.so').render
engine.argtypes=[ct.c_int,ct.c_float,ct.c_void_p,ct.c_int,ct.c_void_p]
engine.restype=None
def draw(i):
 t=float(smooth((i-4)/79))**.79
 layers=[]
 for k in [0,1]:
  p=vertex(t,k).reshape(97,224,3)
  n=np.cross(np.roll(p,-1,axis=1)-np.roll(p,1,axis=1),np.gradient(p,axis=0))
  n/=np.maximum(1e-10,np.linalg.norm(n,axis=-1,keepdims=True))
  layers.append(np.column_stack((p.reshape(-1,3),n.reshape(-1,3),np.tile([10 if k else 7,0],(p.size//3,1))))[index])
 d=np.square(p[:,:,0]-.77)+np.square(p[:,:,1]+.35)
 height=float(np.max(p[:,:,2]-.48*d))-.023
 tri=np.vstack(layers).astype('f',order='C');pixels=np.empty((1280,720,3),np.uint8)
 engine(i,height,tri.ctypes.data,len(tri),pixels.ctypes.data)
 Image.fromarray(pixels).save(f'frames/{i:03d}.png',compress_level=1)
for f in list(map(int,sys.argv[1:])) or range(144):draw(f)
