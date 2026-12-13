"""Two diffuse returns at six signed axes. Exact triangle occlusion per segment."""
import json,numpy as np, tempfile,subprocess,sys,hashlib
from pathlib import Path
from embreex import rtcore_scene,mesh_construction
from scipy.ndimage import gaussian_filter
root=Path(__file__).parent.resolve()
cfg=json.loads((root/'profile.json').read_text())
def extract(name):
 with tempfile.TemporaryDirectory() as tmp:
  for s in ['profile.json','world.js','sets.js','triangle.mjs','../../vendor/three.js']:
   f=root/s
   txt=f.read_text()
   if s not in ('profile.json','../../vendor/three.js'):
    for k in ['world','sets','three']:txt=txt.replace("from '"+k+"'","from './"+k+".mjs'")
   (Path(tmp)/f.name.replace('.js','.mjs') if s!='profile.json' else Path(tmp)/s).write_text(txt)
  subprocess.run(['node','triangle.mjs',name],cwd=tmp,check=True)
  return np.fromfile(Path(tmp)/'mesh.f32','<f4').reshape(-1,13)

def normalize(q):return q/np.maximum(1e-8,np.linalg.norm(q,axis=-1,keepdims=True))
def dot(a,b):return (a*b).sum(axis=-1)
def trace(name,N=192,*,floor_factor=1.,occlude=True,save=True):
 r=cfg['rooms'][name]
 data=extract(name)
 require_finite=np.isfinite(data).all()
 if not require_finite:raise ValueError("non-finite mesh")
 data[data[:,12]==1,9:12]*=floor_factor
 s=rtcore_scene.EmbreeScene()
 m=mesh_construction.TriangleMesh(s,data[:,:9].reshape(-1,3,3).copy())
 rng=np.random.default_rng(cfg['seed'])
 X,Y,Z=18,9,30
 extent=np.array([r['width'],r['height'],r['length']],np.float32)
 z,y,x=np.mgrid[0:Z,0:Y,0:X]
 cells=(np.column_stack([x.ravel(),y.ravel(),z.ravel()])+.5)/[X,Y,Z]*extent-extent*[.5,0,.5]
 sun=normalize(np.array(r['sun'],np.float32))
 key=np.array(r['key'],np.float32)
 sky=np.array(r['sky'],np.float32)
 def radiance(o,d):
  rec=s.run(o,d,output=1)
  hit=rec['primID']>=0
  a=rec['primID'][hit]
  n=normalize(rec['Ng'][hit])
  n[dot(n,d[hit])>0]*=-1
  p=o[hit]+rec['tfar'][hit,None]*d[hit]+n*.007
  direct=sky*(.38+.26*n[:,1:2])
  def source(d,power,limit=None):
   nd=dot(d,n)
   mask=nd>0
   if not mask.any():return
   info=s.run(p[mask],d[mask],output=1)
   clear=info['primID']==-1 if limit is None else info['tfar']>=limit[mask]-.02
   if not occlude:clear[:]=True
   direct[mask]+=(nd[mask]*clear)[:,None]*(power if limit is None else power[mask])
  source(np.broadcast_to(sun,p.shape).copy(),key)
  for lamp in r['lights']:
   v=np.array(lamp[:3],np.float32)-p
   d2=dot(v,v)
   source(normalize(v),np.array(lamp[3:],np.float32)/(.48+d2[:,None]),np.sqrt(d2))
  return hit,p,n,data[a,9:12],direct,data[a,12]
 accum=[]
 for start in range(0,len(cells),360):
  b=cells[start:start+360];size=len(b)
  o=np.repeat(b,N,axis=0).astype('f')
  # Stratified Fibonacci rays. Rotate azimuth per grid cell.
  i=np.arange(N)
  a=i*2.39996323+rng.uniform(0,6.28,(size,1))
  h=np.broadcast_to(1-2*(i+.5)/N,a.shape)
  rad=np.sqrt(1-h*h)
  d=np.stack([np.cos(a)*rad,h,np.sin(a)*rad],2).reshape(-1,3).astype('f')
  hit,p,n,rho,e,floor=radiance(o,d)
  # A uniform point on the unit sphere offset by the normal generates a cosine lobe.
  d2=normalize(n+normalize(rng.standard_normal(p.shape,dtype=np.float32)))
  hit2,_,_,rho2,e2,floor2=radiance(p,d2)
  first=rho*e
  second=np.zeros_like(first);second[hit2]=rho[hit2]*rho2*e2
  # Keep separate coefficients for paths touching the ground for physical retests.
  other=first*(1-floor[:,None]);ground=first*floor[:,None]
  f=np.maximum(floor[hit2],floor2)[:,None]
  other[hit2]+=second[hit2]*(1-f);ground[hit2]+=second[hit2]*f
  values=np.zeros((size*N,9),np.float32)
  values[hit]=np.column_stack([other,ground,second])
  weights=np.maximum(np.column_stack((d[:,0],-d[:,0],d[:,1],-d[:,1],d[:,2],-d[:,2])),0)
  accum.append((weights.reshape(size,N,6).transpose(0,2,1)@values.reshape(size,N,9))*(4/N))
 raw=np.concatenate(accum).reshape(Z,Y,X,6,9)
 smooth=gaussian_filter(raw,(.46,.49,.52,0,0))
 assert np.isfinite(smooth).all() and smooth.min()>=0
 if not save:return smooth
 folder=root/'cache';folder.mkdir(exist_ok=True)
 encoded=np.rint(np.clip(np.sqrt(smooth.transpose(0,3,1,2,4)),0,1)*255).astype('u1')
 buf=encoded[:,:,:,:,:6].reshape(Z,6,Y,X,2,3).transpose(4,0,1,2,3,5).tobytes()
 (folder/(name+'.bin')).write_bytes(buf)
 # Deterministic source intervention on the first/both returns on this planar ground.
 report={'mesh_sha256':hashlib.sha256(data.tobytes()).hexdigest(),'rays_per_cell':N,'cells':len(cells),'triangles':len(data),'cache_sha256':hashlib.sha256(buf).hexdigest(),'mean_rgb':[a.mean((0,1,2,3)).tolist() for a in np.split(smooth,3,axis=4)],'clipped':float(np.mean(smooth[...,:6]>1))}
 (folder/(name+'.json')).write_text(json.dumps(report,indent=2)+'\n')
 print(name,report,flush=True)
if __name__=='__main__':
 for name in sys.argv[1:] or cfg['rooms']:trace(name,192)
