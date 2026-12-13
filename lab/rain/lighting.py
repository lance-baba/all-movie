"""Read the real frames and half-float probes collected by capture.py."""
import json, hashlib
from pathlib import Path
import numpy as np
from PIL import Image

out=Path(__file__).resolve().parents[2]/'dist/light03'
regions={'receivers':[dict(id='underside',xywh=[440,236,80,9])],
         'controls':[dict(id='amber',xywh=[452,173,56,8])]}
limits=dict(visible_floor=3,control_max=.6,repeat_max=.5,probe_floor=.005,probe_repeat_max=.0001)
labels=dict(off='off',on='on',repeat='repeat',intervention='dark',intervention_off='darkOff')

def require(test,msg):
    if not test: raise ValueError(msg)

def digest(b):return hashlib.sha256(b).hexdigest()
def write(path,data): path.write_text(json.dumps(data,ensure_ascii=False,indent=2,allow_nan=False)+'\n')
def measure(frames,probes):
    def peak(x):return float(np.max(np.abs(x)))
    def mae(x):return float(np.mean(np.abs(x)))
    def pairs(x):
        return x['on']-x['off'],x['dark']-x['darkOff'],x['on']-x['repeat']
    for v in probes.values():
        require(v.shape==(3,) and np.isfinite(v).all() and (v>=0).all(),'invalid linear probe')
    a,b,r=pairs(probes)
    eps=limits['probe_repeat_max']
    require(max(peak(probes[k]) for k in ['off','darkOff','key'])<=eps,'nonzero off or direct light')
    require(peak(r)<=eps and (a>=b-eps).all() and max(a-b)>=limits['probe_floor'],'linear response')
    require(mae(frames['on']-frames['repeat'])<=limits['repeat_max'],'full replay drift')
    result={}
    for kind in ('controls','receivers'):
        for reg in regions[kind]:
            x,y,w,h=reg['xywh']
            crop={k:v[y:y+h,x:x+w] for k,v in frames.items()}
            for im in crop.values():
                require(im.shape==(h,w,3) and np.mean(((im>8)&(im<247)).all(2))>=.45,'clipped '+reg['id'])
            a,b,r=pairs(crop)
            noise=mae(r)
            require(noise<=limits['repeat_max'],'replay drift')
            if kind=='controls':
                require(max(mae(a),mae(b),mae(a-b),mae(crop['off']-crop['darkOff']))<=limits['control_max'],'control drift')
            else:
                require(min(a.mean(),(a-b).mean())>=max(limits['visible_floor'],noise*3) and b.mean()>=-noise,'response direction or size')
            result[reg['id']]=dict(on_off=round(mae(a),4),dark_on_off=round(mae(b),4),change=round(mae(a-b),4),repeat=round(noise,4))
    return result

def evaluate(scene):
    data=json.loads((out/f'{scene}.json').read_text())
    src=digest((out/'index.html').read_bytes())
    require(src==data['build'],'stale build')
    runs={v['tag']:v for v in data['runs']}
    settings=dict(camera=[[-1.45,.19,0],[-3.72,.895,0],37],width=960,height=480,seed=[573,9,31],
                  time=2.64,exposure=1,viewport=[0,0,960,480],scene=scene,browser=data['browser'],
                  light_isolation='ledge: fixed overhead emitters, sky per set, no wet reflection or rain')
    locked=digest(json.dumps(settings,ensure_ascii=False,sort_keys=True,separators=(',',':')).encode())
    m=dict(schema=1,settings=settings,settings_digest=locked,source_sha256=src,regions=regions,limits=limits,
           probe_id='coping underside near (-3.74,0.90,0) m; normal (0,-1,0); RGBA16F pixel (480,240) GL origin, incident E/pi',
           intervention_description='Road albedo x0.08. Rebake at fixed power. Expect less indirect light underneath, unchanged emissive amber marker.',
           runs={})
    def read(tag,t,skip,**opts):
        entry=runs[tag]
        require(entry['time']==t and entry['skip']==skip and entry['options']==opts and entry['stats']['gl']==0,'unexpected settings '+tag)
        path=out/f'{scene}-{tag}.png'
        require(digest(path.read_bytes())==entry['hash'],'image mismatch')
        with Image.open(path) as im:
            require(im.size==(960,480) and im.format=='PNG','format')
            return np.asarray(im.convert('RGB'),dtype=np.float32)
    frames={};probes={}
    for name,k in labels.items():
        skip='gi' if k in ('off','darkOff') else ''
        opts=dict(view='ledge',dark=k.startswith('dark'))
        frames[k]=read(k,2.64,skip,**opts)
        read(k+'GI',2.64,skip,**opts,channel=1)
        probes[k]=np.array(runs[k+'GI']['stats']['probe'])
        m['runs'][name]=dict(image=f'{scene}-{k}.png',sha256=runs[k]['hash'],source_sha256=src,settings_digest=locked,
                             gl_error=0,enabled=not skip,indirect_rgb=probes[k].tolist())
    read('key',2.64,'',view='ledge',channel=2)
    probes['key']=np.array(runs['key']['stats']['probe'])
    m['direct_rgb']=probes['key'].tolist()
    write(out/f'{scene}-evidence.json',m)
    result=measure(frames,probes)
    for k,reason in [('dark','control drift'),('repeat','full replay drift')]:
        try: measure({**frames,k:np.minimum(255,frames[k]+14)},probes)
        except ValueError as e:require(str(e)==reason,str(e))
        else:raise ValueError('accepted global lift')
    result['rejected_14_levels']=['dark','repeat']
    centers=[]
    for k,t in [('first',3),('moved',3.1)]:
        # Same time and camera in each pair. Positive deltas indicate loss of light.
        delta=read(k+'Off',t,'shadow',view='shadow')-read(k,t,'',view='shadow')
        y,x=np.where(delta.mean(2)>2)
        require(len(x)>500 and (delta.mean(2)<-2).sum()<len(x)*.02,'occlusion')
        centers.append([round(float(x.mean()),2),round(float(y.mean()),2),len(x)])
    require(centers[1][0]-centers[0][0]>10 and centers[1][1]>centers[0][1],'static or reversed occlusion')
    result['shadow_xy_pixels']=centers
    for tag,t in [('wide',2.64),('normal',2.64),('close',2.64),('rear',4.75),('pre',3.22),('post',3.26)]:
        im=read(tag,t,'',view=tag)
        require(im.std()>10 and (im>251).mean()<.08 and im.mean()>10,'check '+tag)
    delta=read('normal',2.64,'',view='normal')-read('normalOff',2.64,'gi',view='normal')
    result['normal_mae']=round(float(abs(delta).mean()),4)
    require(result['normal_mae']>0,'normal view unaffected')
    result['patches']=runs['on']['stats']['patches']
    result['probe_rgb']={k:v.tolist() for k,v in probes.items()}
    return result

if __name__=='__main__':
    result={}
    for scene in ['garage','bridge','tunnel']:
        result[scene]=evaluate(scene)
        print(scene,result[scene])
    write(out/'lighting.json',result)
