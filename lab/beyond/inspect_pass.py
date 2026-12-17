"""Only approved individual frames can leave the stills study."""
from pathlib import Path
import sys, json, hashlib
import numpy as np
from PIL import Image
from capture import HERE, FRAMES, VIEWS, signature, sha
sys.path.insert(0,str(HERE.parents[1]/'lib/v10rc'))
from sky import calibrate, read, digest
import sky_screen, veto_sky

def need(ok, message):
    if not ok:
        raise ValueError(message)

def inspect(d):
    calibration=calibrate(d/'base/base/preview')
    a,b=d/'ref',d/'replay'
    need(not (a/'heaven').samefile(b/'heaven') and sha(a/'heaven')==sha(b/'heaven'),'build mismatch')
    need(read(a/'source.json')==read(b/'source.json')==signature(),'source changed')
    for name in ('forms.png','path'):
        need(sha(a/name)==sha(b/name),'changed '+name)
    rows=(a/'path').read_text().splitlines()
    need(not any(r.startswith('hit ') for r in rows),'route contact')
    path=np.array([[float(x) for x in r.split()[1:]] for r in rows if r.startswith('cam ')])
    need(path.shape==(889,7) and np.isfinite(path).all() and max(abs(path[:,0]-np.arange(889)/24))<.00001,'route clock')
    angle=np.degrees(np.arccos(np.clip((path[:-1,-3:]*path[1:,-3:]).sum(1),-1,1)))
    step=np.linalg.norm(np.diff(path[:,1:4],axis=0),axis=1)
    need(angle.max()<2.5 and step.max()<3.1,'discontinuity')
    rgb,metrics={},{}
    for folder in (a,b):
        need([int(r.split()[1]) for r in (folder/'take.log').read_text().splitlines() if r.startswith('done ')]==FRAMES,'frame list')
    for f in FRAMES:
        imgs={}
        for view in VIEWS:
            key=f'{f}-{view}.png'
            w=1600 if view=='hero' else 384
            with Image.open(a/key) as img:
                need(img.size==(w,w*9//16) and img.mode=='RGB' and sha(a/key)==sha(b/key),'view mismatch '+key)
                rgb[key]=hashlib.sha256(img.tobytes()).hexdigest()
                imgs[view]=np.array(img.resize((320,180)),float)
        delta=lambda i,j='mobile':float(np.abs(imgs[i]-imgs[j]).mean())
        m=dict(air=delta('clear'),side=delta('side'),clay=delta('clayLeft','clay'),
               phone=delta('hero'),sigma=float(imgs['hero'].std()),clip=float((imgs['hero'].min(2)>251).mean()))
        need(min(m['side'],m['clay'],m['air'])>.5 and m['phone']<15 and m['sigma']>10 and m['clip']<.1, str((f,m)))
        metrics[str(f)]={k:round(v,5) for k,v in m.items()}
    need(not veto_sky.rejected({k:[0,0,v] for k,v in rgb.items()}),'known veto')
    return dict(source=signature(),calibration=calibration,forms=sha(a/'forms.png'),rgb=rgb,metrics=metrics,
                path=sha(a/'path'),angle=round(float(max(angle)),5),step=round(float(max(step)),5),policy=sha(Path(__file__)))

def run(cmd,d,out=None):
    data=inspect(d)
    if cmd=='screen':
        (d/'screen.json').write_text(json.dumps(data,indent=2))
        print('Technical stills only', digest(data))
        return
    need(cmd=='submit' and out and not out.exists(),'fresh stills directory required')
    need(data==read(d/'screen.json')==read(HERE/'evidence.json'),'stale screen')
    review=read(HERE/'internal.json')
    selection=review['selected']
    need(len(selection)==len(set(selection))>0 and set(selection)<=set(data['metrics']),'invalid selection')
    need(review['forms'].strip(),'forms not reviewed')
    sky_screen.decision(review,dict(data,metrics={f:data['metrics'][f] for f in selection}))
    out.mkdir()
    for f in selection:
        name=f+'-hero.png'
        with Image.open(d/'ref'/name) as im:
            need(hashlib.sha256(im.tobytes()).hexdigest()==data['rgb'][name],'export drift')
            im.save(out/name)
    print('Local frames only',selection)
if __name__=='__main__':run(sys.argv[1],*map(Path,sys.argv[2:]))
