"""Measure the difference between the two independently compiled set exports."""
from compare import base, old, load, sha, d
from pathlib import Path
import subprocess as sp, os, hashlib, json, tempfile
import numpy as np

def check():
 a=json.loads(old('review/render.json'))['sets']['headland']
 b=load('review/render.json')['sets']['headland']
 here=Path('../../lib/cinema').resolve()
 for f in ['main.cpp','coast.h','tower.h','camera.h','letters.py']:
  assert old(f)==Path(f).read_bytes(),f
 for f in ['mesh.bin','direction.bin','volume.cfg','volume.bin']:
  assert sha(d/'7'/f)==b[f]
 for f in ['volume.cfg','volume.bin']:assert a[f]==b[f]
 with tempfile.TemporaryDirectory(dir=d) as tmp:
  t=Path(tmp)
  for f in ['main.cpp','coast.h','tower.h','camera.h','weather.h','marine.h','optics.h','ocean.h','shutter.h']:
   (t/f).write_bytes(old(f))
  sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I'+str(here),'-I'+str(Path('../daylight').resolve()),'main.cpp','-l:libembree4.so.4','-o','lens'],cwd=t,check=True)
  # Stream the 263 MiB export rather than retaining a second copy.
  os.mkfifo(t/'mesh.bin')
  digest=hashlib.sha256()
  xyz=rgb=vertices=0
  # Dolly 0 at progress 0.5. Measure the full-resolution projected displacement
  # of exported vertices with no clipping of hidden surfaces by other objects.
  origin=np.array([2.385,6.708,38.2])
  eye=np.array([10.22,12.6205,-2])-origin
  eye/=np.linalg.norm(eye)
  right=np.cross(eye,[0,1,0]);right/=np.linalg.norm(right)
  basis=np.stack((right,np.cross(right,eye),eye),axis=1)
  def project(p):
   x,y,z=((p-origin)@basis).T
   return x*(960/np.tan(np.deg2rad(37)))/z,y*(960/np.tan(np.deg2rad(37)))/z,z
  peak=over=above=large=inview=0
  worst=[]
  with sp.Popen(['./lens'],cwd=t) as p, (t/'mesh.bin').open('rb') as src, (d/'7/mesh.bin').open('rb') as dst:
   while block:=src.read(4000000):
    digest.update(block)
    current=dst.read(len(block))
    assert len(current)==len(block)
    delta=np.abs(np.frombuffer(current,'<f4')-np.frombuffer(block,'<f4')).reshape(-1,10)
    assert np.isfinite(delta).all() and not delta[:,9].any()
    xyz=max(xyz,float(delta[:,:3].max()))
    rgb=max(rgb,float(delta[:,6:9].max()))
    vertices+=len(delta)
    source=np.frombuffer(block,'<f4').reshape(-1,10)[:,:3]
    dest=np.frombuffer(current,'<f4').reshape(-1,10)[:,:3]
    mask=delta[:,:3].max(axis=1)>0
    if mask.any():
     x,y,z=project(source[mask]);u,v,w=project(dest[mask])
     visible=((np.abs(x)<=960)&(np.abs(y)<=480)&(z>0))|((np.abs(u)<=960)&(np.abs(v)<=480)&(w>0))
     shift=np.hypot(x-u,y-v)
     over+=int((visible&(shift>.1)).sum())
     large+=int((visible&(shift>1)).sum())
     above+=int((visible&(shift>1)&(source[mask,1]>0)).sum())
     inview+=int(visible.sum())
     if visible.any() and shift[visible].max()>peak:
      peak=float(shift[visible].max())
      worst=source[mask][visible][shift[visible].argmax()].tolist()
   assert not dst.read(1)
  print('vertices, worst coordinate and colour delta',vertices,xyz,rgb,digest.hexdigest(),flush=True)
  assert p.returncode==0 and digest.hexdigest()==a['mesh.bin']
  assert sha(t/'volume.cfg')==a['volume.cfg']
  (t/'volume.bin').symlink_to(d/'7/volume.bin')
  sp.run(['./lens','0','96'],cwd=t,check=True)
  print('direction',sha(t/'direction.bin'),flush=True)
  assert sha(t/'direction.bin')==a['direction.bin']
  delta=np.abs(np.fromfile(t/'direction.bin','<f4')-np.fromfile(d/'7/direction.bin','<f4'))
  r=dict(reference=base,vertices=vertices,max_xyz_m=xyz,max_material=rgb,
         max_projected_px=peak,worst_xyz=worst,nonidentical_in_view=inview,
         over_01px=over,over_1px=large,over_1px_above_zero=above,
         probe_mean_absolute=float(delta.mean()),probe_max=float(delta.max()),
         cache_sha256={k:[a[k],b[k]] for k in ('mesh.bin','direction.bin')})
  print(r)
  Path('review/rebake.json').write_text(json.dumps(r,indent=2)+'\n')
if __name__=='__main__':check()
