"""Compare the apparent main band against a single perspective direction.
Use the actual camera and sun from isolate.py. Angles are measured from left,
toward the lower half of the picture. No path fitting or image transforms.
"""
import hashlib, json
from pathlib import Path
import numpy as np
from PIL import Image

def read(f):return json.loads(f.read_text())
def load(root,key):
 data=read(root/'metrics.json')['headland']['frames']
 f=root/('headland-'+key+'.webp')
 assert hashlib.sha256(f.read_bytes()).hexdigest()==data[key]
 with Image.open(f) as img:return np.asarray(img).astype('f')

def measure(on,off,center):
 assert on.shape==off.shape==(800,1600,3)
 # The output is display encoded, so this is a difference in code levels.
 change=(on-off)@np.array([.2126,.7152,.0722])
 y,x=np.mgrid[:800,:1600]
 angle=np.degrees(np.arctan2(y+.5-center[1],center[0]-x-.5))
 distance=np.hypot(x+.5-center[0],y+.5-center[1])
 pts=[]
 for radius in range(200,601,40):
  keep=(np.abs(distance-radius)<7)&(angle>=21.5)&(angle<37.5)
  idx=(10*(angle[keep]-21.5)).astype(int)
  def avg(z):return np.convolve(np.bincount(idx,weights=z,minlength=160),np.ones(15),'valid')
  means=avg(change[keep])/avg(None)
  j=int(np.argmax(means))
  pts.append([radius,round(21.5+(j+7.5)/10,2),round(float(means[j]),2)])
 a=np.array(pts)
 direction=float(np.median(a[:,1]))
 diff=a[:,0]*np.sin(np.deg2rad(a[:,1]-direction))
 return dict(points=pts,median=round(direction,2),spread=round(float(np.ptp(a[:,1])),2),max_offset_px=round(float(max(abs(diff))),1))

def report():
 root=Path(__file__).resolve().parent
 sun=read(root/'isolate.json')['sunXY']
 rows={'sun':sun,'definition':'radius in pixels, direction in degrees, peak of on minus off in encoded luma levels. Median direction anchors the guide. Sampled in the same sector and annuli on both full size stills.'}
 for key,r in [('previous',root.parents[1]/'sunbreak/review'),('current',root)]:
  rows[key]=measure(load(r,'hero'),load(r,'off'),sun)
 return rows
if __name__=='__main__':
 rows=report()
 Path('review/measure.json').write_text(json.dumps(rows,indent=2)+'\n')
 print(rows)
