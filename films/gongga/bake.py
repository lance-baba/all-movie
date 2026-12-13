"""Relief in metres, 66.5 m spacing, Y up. Seeded sub-grid talus, skylight and sun visibility."""
import numpy as np
from scipy.ndimage import zoom,gaussian_filter
from PIL import Image
from pathlib import Path
import sys
out=Path(sys.argv[1]);out.mkdir(exist_ok=True,parents=True)
rng=np.random.default_rng(67213)
H=np.fromfile('../twenty/assets/gongga.bin','<u2').reshape(512,512).astype('f')
def noise(n,N=2048):
 return zoom(rng.standard_normal((n,n),dtype='f'),N/n,order=1)
n=sum(noise(i)*a for i,a in [(16,.17),(32,.17),(64,.13),(128,.093),(256,.068),(512,.039),(1024,.028),(2048,.018)])
Image.fromarray((np.clip(.5+n,0,1)*255).astype('uint8')).save(out/'n.png')
h=zoom(H,4,order=3)
g=np.hypot(*np.gradient(h))/16.625
h+=np.clip(g+.15,0,1.25)*((.37-abs(noise(128)))*43+noise(256)*19-abs(noise(512))*10+noise(1024)*5+noise(2048)*2)
h[::4,::4].astype('f').tofile(out/'mesh')
gy,gx=np.gradient(h,16.625)
ny=(gx*gx+gy*gy+1)**-.5
rock=h-gaussian_filter(h,3)
ao=np.clip(.70+.15*ny+.025*rock+.005*(h-gaussian_filter(h,18)),.08,1)
ice=np.clip((h-4800)/1160+3.1*(ny-.795)+n*1.45-rock*.037,.0,1.)
ice=ice*ice*(3-2*ice)
direct=np.maximum(0,(gx+.355-.54*gy)*ny/1.19)
horizon=np.full(h.shape,-10,'f')
for d in [3,5,8,12,16,21,27,35,44,55,67,83,103,124,148,176,210,250,300,358,425,512,615,744,900,1100,1300]:
 y=round(d*.54)
 a=horizon[:-y,d:]
 np.maximum(a,(h[y:,:-d]-h[:-y,d:])/(16.625*d),out=a)
light=np.clip((.393-horizon)*14,0.,1.)
def save(name,arr):Image.fromarray((np.clip(np.stack(arr,axis=2),0,1)*255+.5).astype('uint8')).save(out/name,compress_level=1)
save('mount.png',[direct*light,ao,ice,light])
print(h.min(),h.max(),np.mean(ao),np.mean(light))
