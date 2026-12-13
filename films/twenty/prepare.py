"""One-time conversion of Terrarium to little-endian metres and tileable fBm."""
import sys
from pathlib import Path
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
src=Path(sys.argv[1])
h=np.vstack([np.hstack([np.asarray(Image.open(src/f'{x}-{y}.png')).astype(float) @ [256,1,1/256]-32768 for x in [1603,1604]]) for y in [846,847]])
print(h.min(),h.max(),np.unravel_index(h.argmax(),h.shape))
h.round().astype('<u2').tofile('assets/gongga.bin')
rng=np.random.default_rng(101)
n=rng.normal(size=(512,512))
noise=np.zeros_like(n)
for j in [1,2,4,8,16,32,64]:
 a=gaussian_filter(n,j,mode='wrap')
 noise+=a/a.std()*j**.39
Image.fromarray((np.clip(.5+noise/noise.std()*.18,0,1)*255).astype('uint8')).save('assets/vapor.png')
