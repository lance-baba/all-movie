"""Two-set physical repeatability and coverage checks for the carriage experiment."""
from pathlib import Path
import sys
import json
import hashlib
import subprocess as sp
import numpy as np

def need(ok,msg):
    if not ok:raise ValueError('coach inspection: '+msg)

def sha(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()

def verify(report,cfg,records,proof):
    need(report['proof']==proof,'wrong proof')
    need(set(records)==set(cfg['sets'])=={'harbor','court'},'need both sets')
    need(len({s['mesh.bin'] for s in records.values()})==2,'duplicate layouts')
    need(len({s['volume.bin'] for s in records.values()})==2,'same lighting bake')
    here=Path(__file__).resolve().parent
    for f in ('coverage.cpp','detail.py'):
        need(report['inspection_sources'][f]==sha(here/f),'changed diagnostic '+f)
    for name,row in records.items():
        actual=report['sets'][name]
        for k in ('mesh.bin','volume.cfg','volume.bin','hero.ppm'):
            digest=row[k.removesuffix('.ppm')]
            need(actual[k]==[digest,digest],name+' failed replay '+k)
        effects=report['optical_checks'][name]
        for effect in ('surface','reflection'):
            for part in ('enamel','chrome','lens'):
                m=effects[effect][part]
                need(100<=m['visible']<=512*256 and 0<m['responding']<=m['visible']
                     and m['mae']>0,name+' no response '+effect+'/'+part)
        d=row['diagnostic']
        need(len(d['wheel_floor_mm'])==4 and all(abs(x)<=1 for x in d['wheel_floor_mm']),
             name+' wheel clearance')
        need(len(d['views'])==2,'need side camera')
        for v in d['views']:
            for k in ('curved','vehicle','optical'):
                need(5000<v[k]<=512*256,name+' subject not visible '+k)
        # A headlamp close-up need not establish the building. Both parts must
        # be visible within that layout, including the second measured pose.
        for k in ('windows','use','services'):
            need(max(v[k] for v in d['views'])>=500,name+' missing visible asset '+k)
    body=report['vehicle']
    need(body['shared_faces']>100000 and body['appearance_changes']>10000,'missing vehicle or variant')
    need(len(body['xyz_sha256'])==64,'missing position hash')
    need(1.7<body['body_width_m']<2.06 and 4.4<body['length_m']<4.8,'wrong car scale')
    need(0<body['width_with_mirrors_m']-body['body_width_m']<.5,'mirror clearance')

def vehicle(a,b):
    # This study emits 12 triangles for the ground box first, then the coupe.
    # Locate the first layout-specific face in the exact opaque bake stream.
    x,y=[np.memmap(p,dtype='<f4',mode='r').reshape(-1,3,10)[12:] for p in [a,b]]
    n=min(len(x),len(y))
    changes=np.nonzero((x[:n,:,:3]!=y[:n,:,:3]).any(axis=(1,2)))[0]
    need(len(changes)>0,'no layout break')
    cut=int(changes[0])
    need(cut>0,'different vertices at car start')
    points=x[:cut,:,:3].copy()
    xyz=points.reshape(-1,3)
    dims=np.ptp(xyz,axis=0)
    # Door mirrors sit above the beltline. Measure body width below them.
    body_width=np.ptp(xyz[xyz[:,1]<.84,0])
    changed=int((x[:cut,:,6:]!=y[:cut,:,6:]).any(axis=(1,2)).sum())
    return dict(shared_faces=cut,appearance_changes=changed,
                body_width_m=round(float(body_width),4),width_with_mirrors_m=round(float(dims[0]),4),length_m=round(float(dims[2]),4),
                xyz_sha256=hashlib.sha256(points.tobytes()).hexdigest())

def run(a,b,study):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from repeat import compare
    from studio import read
    report=compare(a,b,study)
    cfg=read(study/'profile.json')
    rec=read(study/'review/render.json')
    from coach.detail import trace
    here=Path(__file__).resolve().parent
    report['inspection_sources']={f:sha(here/f) for f in ('coverage.cpp','detail.py')}
    report['optical_checks']=trace(a,study,cfg)
    report['vehicle']=vehicle(a/'2/mesh.bin',a/'3/mesh.bin')
    for cache in (a,b):
        need(sha(cache/'lens')==rec['lens'],'changed executable')
        for name,sid in cfg['sets'].items():
            probe=json.loads(sp.check_output([cache/'lens',str(sid),'probe'],cwd=cache/str(sid)))
            need(probe==rec['sets'][name]['diagnostic'],'changed ray counts '+name)
    verify(report,cfg,rec['sets'],report['proof'])
    path=study/'review/reuse.json'
    result=json.dumps(report,indent=2,sort_keys=True)+'\n'
    if path.exists():need(path.read_text()==result,'study already has a different audit')
    else:path.write_text(result)
    print('PASS repeat and projected coverage',report['vehicle'])

if __name__=='__main__':
    if len(sys.argv)!=4:sys.exit('usage: audit.py capture-cache replay-cache study')
    run(*(Path(x).resolve() for x in sys.argv[1:]))
