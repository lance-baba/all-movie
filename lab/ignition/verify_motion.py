"""Verify rolling lengths on the actual C++ motion path and inter-frame axle poses."""
from pathlib import Path as P
import numpy as np,subprocess as sp,sys,os,json
d=P(sys.argv[1]).resolve()
p=P('review');p.mkdir(exist_ok=True)
src=d/'path.cpp'
src.write_text('''#include "model.h"
#include "../../lib/v10rc/rig.h"
'''.replace('../../lib/v10rc/rig.h',str(P('../../lib/v10rc/rig.h').resolve())).replace('#include "model.h"','#include "model.h"\nfloat aperture;int setID;float remap(float a,float b,float x){return smooth(sat((x-a)/(b-a)));}')+'''
#include "camera.cpp"
int main(){for(setID=2;setID<=3;setID++)for(int i=0;i<360;i++){
 Drive d((i+(setID-2)*360)/24.f);
 printf("%d %.6f %.6f %.6f %.6f",i,d.travel,d.speed,d.heading,d.pitch);
 for(int k=0;k<4;k++){
 auto x=d.part[k+2].pt(hub(k));
 printf(" %.6f %.6f %.6f %.6f %.6f",x.x,x.y,x.z,d.roll[k],d.turn[k]);}
 puts("");}}
''')
sp.run(['g++','-std=c++17','-I.','-I../daylight',src,'-o',d/'path'],check=True)
t=np.loadtxt(sp.check_output([d/'path']).splitlines())
result={}
for label,rows in zip(['harbor','court'],np.split(t,2)):
 wheels=rows[:,5:].reshape(360,4,5)
 lengths=np.linalg.norm(np.diff(wheels[:,:,:3],axis=0),axis=2)
 error=abs(lengths-.318*np.diff(wheels[:,:,3],axis=0))
 report=dict(rolling_error_mm=float(1000*error.max()),contact_plane_error_mm=float(1000*abs(wheels[:,:,1]-.318).max()),travel_m=float(np.ptp(rows[:,1])),max_speed_mps=float(max(rows[:,2])),turn_deg=float(np.rad2deg(abs(wheels[:,:,4]).max())),pitch_deg=float(np.rad2deg(abs(rows[:,4]).max())))
 print(label,report)
 assert report['rolling_error_mm']<.16 and report['contact_plane_error_mm']<.05 and report['turn_deg']>2 and report['pitch_deg']>.1
 result[label]=report
(p/'motion.json').write_text(json.dumps(result,indent=2)+'\n')
