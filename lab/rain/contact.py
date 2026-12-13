"""Measure static tire contact through one complete wheel turn (meters)."""
from pathlib import Path
import numpy as np,gzip,struct
def check():
 raw=gzip.decompress(Path(__file__).with_name('car.gz').read_bytes())
 offset=0;measurements={}
 while offset<len(raw):
  material,w,n,k=struct.unpack_from('<4i',raw,offset);offset+=16
  if material==19:
   _,y,z=(np.frombuffer(raw,dtype='<i2',count=n*3,offset=offset).reshape(-1,3)/10000).T
   y-=.38376;z-=[1.48568,1.48397,-1.31406,-1.31406][w]
   gap=[.38396+(y*np.cos(theta)-z*np.sin(theta)).min() for theta in np.linspace(0,2*np.pi,361)]
   measurements[w]=[round(min(gap)*1000,3),round(max(gap)*1000,3)]
  offset+=n*12+k*4
 assert len(measurements)==4 and np.max(np.abs(list(measurements.values())))<2.5,measurements
 return measurements
if __name__=='__main__':print(check())
