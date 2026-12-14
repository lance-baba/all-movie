from pathlib import Path
import numpy as np, sys
from PIL import Image
import json,hashlib
def load(p):
    return np.asarray(Image.open(p),dtype=np.float32)
regions={'all':(0,0,1600,800),'name':(460,281,727,370),'cab':(375,160,982,415),
    'rail':(850,260,1300,412),'ramp':(280,410,777,684),'water':(520,710,1460,800),'sky':(0,0,350,182)}
def calc(a,b):
    return [round(float(x),4) for x in (-10*np.log10(np.mean((a-b)**2)/65025+1.e-12),np.abs(a-b).mean())]
def subset(a,x,y,w,h):return a[y:h,x:w]
def report(ref,run,frames):
    stats=[]
    for i in frames:
        a,b=[load(p/f'{i}.ppm') for p in (ref,run)]
        stats.append({key:calc(subset(a,*box),subset(b,*box)) for key,box in regions.items()})
    print({k:np.mean([s[k] for s in stats],axis=0).round(3).tolist() for k in regions})
if __name__=='__main__':report(Path(sys.argv[1]),Path(sys.argv[2]),[int(v) for v in sys.argv[3:]])
