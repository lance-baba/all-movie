from pathlib import Path
import os,json,numpy as np
from PIL import Image
b=Path(os.environ['B'])
def frames(n):
 return np.stack([np.asarray(Image.open(b/f'test{n}/{i}.ppm').crop((140,740,600,980)),float) for i in range(317,322)])
ref=frames(128)
data={}
for n in [8,16,32,128]:
 ts=np.array([list(map(float,line.split()[-2:])) for line in (b/f'test{n}/log').read_text().splitlines() if line.startswith('TIME ')])
 assert len(ts)==5
 d=frames(n)-ref
 data[n]=dict(render_s=float(ts[:,0].mean()),filter_tonemap_s=float(ts[:,1].mean()),rmse=float(np.sqrt(np.mean(d*d))),delta_rmse=float(np.sqrt(np.mean(np.diff(d,axis=0)**2))),times=ts.tolist())
 print(n,*[round(x,4) for x in list(data[n].values())[:4]])
Path('review/benchmark.json').write_text(json.dumps(data,indent=2)+'\n')
