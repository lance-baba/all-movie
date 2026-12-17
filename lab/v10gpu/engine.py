"""Shared deterministic ray workload. Dr.Jit compiles for LLVM/Embree or CUDA/OptiX."""
import sys,time,json,gzip,hashlib,statistics
from pathlib import Path
import numpy as np
from PIL import Image
import mitsuba as mi
import drjit as dr

def main(backend,name,out,runs):
    mi.set_variant({'cpu':'llvm_ad_rgb','gpu':'cuda_ad_rgb'}[backend])
    V=mi.Vector3f
    t=time.perf_counter
    start=t()
    folder=Path(__file__).parent/'packs'
    raw=gzip.decompress((folder/(name+'.gz')).read_bytes())
    digest=hashlib.sha256(raw).hexdigest()
    if digest!=json.loads((folder/'lock.json').read_text())[name]:raise ValueError('scene drift')
    view=np.frombuffer(raw,'<f4',count=18).reshape(6,3)
    faces=np.frombuffer(raw,'<f4',offset=72).reshape(-1,13)
    if not np.isfinite(faces).all():raise ValueError('invalid geometry')
    mesh=mi.Mesh(name,len(faces)*3,len(faces))
    params=mi.traverse(mesh)
    params['vertex_positions']=faces[:,:9].copy().ravel()
    params['faces']=np.arange(len(faces)*3,dtype=np.uint32)
    params.update()
    scene=mi.load_dict({'type':'scene','asset':mesh})
    pigment=V(np.clip(faces[:,9:12].T.copy(),.006,1))
    labels=mi.Float(faces[:,12].copy())
    o,f,r,b,sun=[V(*map(float,a)) for a in view[:5]]
    slope=float(view[5,0])
    w,h=640,360
    def frame():
        idx=dr.arange(mi.UInt,w*h*4)
        x=mi.Float(idx%1280)-639.5
        y=359.5-mi.Float(idx//1280)
        d=dr.normalize(f+(r*x+b*y)*(slope/640))
        def hit(p,d):
            si=scene.ray_intersect(mi.Ray3f(p,d))
            valid=si.is_valid()
            i=dr.select(valid,si.prim_index,0)
            n=dr.select(valid,si.n,V(0,1,0))
            n=dr.select(dr.dot(n,d)>0,-n,n)
            q=dr.select(valid,si.p,o)+n*.003
            return valid,n,q,dr.gather(V,pigment,i),dr.gather(mi.Float,labels,i)
        good,n,q,col,k=hit(o,d)
        visible=~scene.ray_test(mi.Ray3f(q,sun))
        diffuse=dr.maximum(0,dr.dot(n,sun))*visible
        env=dr.normalize(n+V(.24,.78,0))
        near,_,_,bounce,_=hit(q,env)
        ambient=dr.select(near,bounce*.42+V(.055,.065,.085),V(.36,.45,.56))
        reflected=d-2*dr.dot(d,n)*n
        surface,_,_,refl,_=hit(q,reflected)
        sky=V(.58,.73,.96)
        mirror=dr.select(surface,refl,sky)
        fresnel=.036+.86*(1-dr.clip(-dr.dot(d,n),0,1))**5
        shine=dr.maximum(0,dr.dot(reflected,sun))**48
        gloss=dr.select((k==10)|(k==14),.67,.11) if name=='bath' else .14
        light=col*(ambient+V(3.6,2.87,1.94)*diffuse)
        linear=dr.select(good,light+gloss*(mirror*fresnel+shine*visible),sky)
        # Resolve 4 samples in linear space, tone-map on the chosen backend.
        j=dr.arange(mi.UInt,w*h)
        base=(j//w)*2560+(j%w)*2
        c=sum(dr.gather(V,linear,base+a) for a in [0,1,1280,1281])*.25
        c=dr.sqrt(c/(1+c))
        dr.eval(c)
        dr.sync_thread()
        return c
    def one():
        t0=t()
        c=frame()
        traced=t()
        a=c.numpy().T.copy().reshape(h,w,3)
        return a,[traced-t0,t()-t0]
    t0_load=t()-start
    first,cold=one()
    times=[]
    for _ in range(int(runs)):
        a,elapsed=one()
        times.append(elapsed)
        if not np.isfinite(a).all() or a.std()<.01 or not np.allclose(a,first,atol=1e-5):raise ValueError('unstable frame')
    prefix=Path(out)/(name+'-'+backend)
    np.save(prefix,a)
    Image.fromarray(np.rint(a*255).astype('uint8')).save(prefix.with_suffix('.png'))
    result=dict(variant=mi.variant(),scene=name,triangles=len(faces),sha256=digest,
                load_s=t0_load,cold_s=cold[1],samples_s=times,
                median_s=statistics.median(row[1] for row in times))
    prefix.with_suffix('.json').write_text(json.dumps(result,indent=2))
    print(name,backend,result['triangles'],result['median_s'],flush=True)
if __name__=="__main__":main(*sys.argv[1:])
