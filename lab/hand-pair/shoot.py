import sys,os,json
from pathlib import Path
import numpy as np
sys.path.insert(0,'../..')
from lib.hand_pair import pose,SEGMENTS,FPS,DURATION
from lib.hand_motion.research.fit import sdf,links

def track(hand,center):
    a=hand['arm']
    return np.vstack([hand['basis'].T,a.wrist,hand['joints'].reshape(20,3),center,[0,1,0],
                      a.elbow,a.shoulder,np.r_[hand['drive'],0].reshape(2,3)])

def metrics(p):
    l,r=p['left'],p['right']
    a,ra=links(l['joints']);b,rb=links(r['joints'])
    def shape(c,h,w):return dict(center=c,axis=np.array([0,1,0]),radius=w,height=h)
    body=shape(p['bottle'],144,38)
    neck=shape(p['bottle']+[0,90,0],36,25)
    lid=shape(p['cap'],37,30)
    floor=min((a[...,1]-ra).min(),(b[...,1]-rb).min())
    a=a.reshape(-1,3);b=b.reshape(-1,3);ra=ra.ravel();rb=rb.ravel()
    between=(np.linalg.norm(a[:,None]-b[None,:],axis=-1)-ra[:,None]-rb[None,:]).min()
    return [floor,between,(sdf(a,body)-ra).min(),(sdf(b,lid)-rb).min(),(sdf(b,body)-rb).min(),
        (sdf(a,lid)-ra).min(),(sdf(b,neck)-rb).min(),l['arm'].bend,r['arm'].bend,
        l['arm'].elbow[1],r['arm'].elbow[1]]

if __name__=='__main__':
    poses=[pose(i/FPS) for i in range(int(DURATION*FPS))]
    data=np.array([np.vstack([track(p['left'],p['bottle']),track(p['right'],p['cap']),
                              [p['angle'],0,0]]) for p in poses],'<f4')
    assert data.shape==(216,61,3) and np.isfinite(data).all()
    data.tofile(Path(os.environ['B'])/'track.bin')
    values=np.array([metrics(p) for p in poses])
    if (values[:,:7].min()<-.1 or values[:,7:9].max()>46 or values[:,9:].min()<65
            or not np.isfinite(values).all()):
        raise ValueError('contact or range violation')
    if any(p['loosen']>.001 and p['phase']=='turn' for p in poses):
        raise ValueError('lid moved without grip')
    for n,x in enumerate(values.T):
        print(n,round(x.min(),2),x.argmin(),round(x.max(),2),x.argmax())
    Path('monitor.json').write_text(json.dumps([[SEGMENTS.index(p['phase']),round(p['angle'],1),
        *np.round(p['glove'],2),round(p['sourceTime'],2),round(p['loosen'],2)] for p in poses],separators=(',',':'))+'\n')
