"""Render one complete performance. Use small process batches for the Embree renderer."""
import sys,os,subprocess as sp,json
from pathlib import Path
d=Path(os.environ['D']).resolve()
n=json.load(open('profile.json'))['frames']
frames=list(range(n)) if len(sys.argv)==1 else list(map(int,sys.argv[1:]))
for j in range(0,len(frames),32):
 sp.run([d/'movie','450',*map(str,frames[j:j+32])],cwd=d/'stage',check=True)
