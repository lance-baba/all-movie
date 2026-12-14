"""Offline, numeric checks of the lorry bind pose and candidate drive law. No movie rendering."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,subprocess as sp
import numpy as np
here=Path(__file__).resolve().parent
root=here.parents[1]
study=root/'lab/ferry'
source=root/'lib/actions/candidates/ignition-coupe-v1/drive.h'
def adapt():
    body=source.read_text()
    for original,repl in [('2.542f','3.410f'),('.318f','.413f'),('-.75f:.75f','-.855f:.855f'),('-3.417','-4.42'),('-.875f','-1.01f'),('0,.36,-2.14','0,.59,-2.715')]:
        assert original in body
        body=body.replace(original,repl)
    # Original candidate pose solver, on a short, flat approach to the ferry ramp.
    return body[:body.index('float distanceAt')]+"""
float distanceAt(float t){
 const float cruise=3.41f/1.28f;
 float u=sat((t-28.10f)/2.31f);
 return cruise*(min(28.1f,t)-26.1f+2.31f*u*(1-u*u*(1-.5f*u)));
}
float curvature(float s){return -.026f*remap(-.1,-1.58,s);}
"""+body[body.index('struct Drive'):]
def check():
    with TemporaryDirectory() as d:
        path=Path(d)
        (path/'drive.h').write_text(adapt())
        program=path/'test.cpp'
        program.write_text("""#include "model.h"
int setID=3;
float remap(float a,float b,float x){return smooth(sat((x-a)/(b-a)));}
#include "drive.h"
int main(){
 for(int i=600;i<=780;i++){
  Drive pose(i/24.f);
  printf("%d %.8f %.8f",i,pose.travel,pose.speed);
  for(int k=0;k<4;k++){
   V p=pose.part[k+2].pt(hub(k));
   printf(" %.8f %.8f %.8f %.8f %.8f",p.x,p.y,p.z,pose.roll[k],pose.turn[k]);
  }
  puts("");
 }
}""")
        sp.run(['g++','-std=c++17','-I'+str(root/'lab/daylight'),program,'-o',path/'rig'],check=True)
        track=np.loadtxt(sp.check_output([path/'rig']).splitlines())
    axle=track[:,3:].reshape(len(track),4,5)
    wheel_delta=np.linalg.norm(np.diff(axle[:,:,:3],axis=0),axis=2)
    err=float(abs(wheel_delta-.413*np.diff(axle[:,:,3],axis=0)).max()*1000)
    contact=float(abs(axle[:,:,1]-.413).max()*1000)
    # The first and second axles pass the same transverse seam.
    crossings=[float(np.interp(-1.01,axle[:,i,2],track[:,0]/24)) for i in (0,1)]
    assert err<.10 and contact<.01 and np.allclose(crossings,[26.1,27.38],atol=.006)
    return dict(origin=str(source.relative_to(root)),sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
        study=hashlib.sha256((study/'lorry.h').read_bytes()).hexdigest(),fps=24,range=[600,780],
        axle_distance_m=3.41,track_m=1.71,tire_radius_m=.413,rolling_error_mm=err,flat_plane_error_mm=contact,
        seconds=crossings,nearest_frames=[round(t*24) for t in crossings],
        status='Numerical preflight only. No wheel mesh clearance, ramp slope, or visual motion approval.')
if __name__=='__main__':print(json.dumps(check(),indent=2))
