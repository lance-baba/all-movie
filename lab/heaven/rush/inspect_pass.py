"""Audit two physical captures, all views, the old veto list and a manual review."""
import sys,hashlib,json,subprocess
from pathlib import Path
import numpy as np
from PIL import Image
from capture import HERE,ROOT,LAB,signature,FRAMES,LABELS,review,check
from capture import PATH_LOCK,check_path_lock
from shape import OBJECTS
sys.path.insert(0,str(ROOT/'lib/v10rc'))
import sky,sky_screen,veto_sky
from sky import read,digest,sha

def trajectory(log):
    check_path_lock(log)
    a=np.array([list(map(float,l.split(',')[1:])) for l in log.splitlines() if l.startswith('pass,')])
    check(a.shape==(577,9) and np.isfinite(a).all() and np.array_equal(a[:,0],np.arange(577)),'trajectory')
    b=a[165:326]
    speed=np.linalg.norm(np.diff(b[:,3:6],axis=0),axis=1)*24
    check(23<b[:,1].min()<32 and b[:,2].min()>12 and speed.max()<80,'route intrusion or jump')
    check(abs(a[222,7])<.13 and a[247,6]<43 and a[258,7]<-.35 and a[275,6]<0,'missing passage')
    return dict(samples=len(a),closest=float(b[:,1].min()),obstacle=float(b[:,2].min()),
                max_speed=round(float(speed.max()),3),track=digest(a.tolist()))

def inspect(folder):
    stamp=signature()
    form={}
    for name,*_ in OBJECTS:
        p=folder/'forms'/(name+'.png')
        with Image.open(p) as im:
            check(im.size==(512,864) and im.mode=='RGB','wrong form')
            form[name]=sha(p)
    calibration=sky.calibrate(folder/'preview')
    captures=[]
    for mode in ['ref','replay']:
        base=folder/mode
        report=read(base/'report.json')
        check(report['reference'] is (mode=='ref') and report['source']==stamp and report['status']=='STILLS_ONLY','source or mode')
        log=(base/'track.csv').read_text()
        track=trajectory(log)
        check(report['path']==review.measure(log) and report['camera']==PATH_LOCK,'baseline path')
        check([int(l.split()[1]) for l in log.splitlines() if l.startswith('done ')]==list(FRAMES),'capture order')
        rgb={}
        metrics={}
        for f in sorted(FRAMES):
            images={}
            for label,width in zip(LABELS,[1600]+[512]*6+[384]):
                key=f'{f:03}-{label}'
                with Image.open(base/(key+'.png')) as im:
                    check(im.size==(width,width*9//16) and im.mode=='RGB','invalid size')
                    rgb[key]=hashlib.sha256(im.tobytes()).hexdigest()
                    images[label]=np.asarray(im.resize((320,180),Image.Resampling.LANCZOS),float)
            def delta(label,ref='air'):return float(np.abs(images[label]-images[ref]).mean())
            m=dict(air=delta('clear'),parallax=delta('side'),detail=delta('hero'),phone=delta('mobile'),
                   left=delta('clay-left','clay'),right=delta('clay-right','clay'),
                   clip=float((images['air'].min(2)>251).mean()),sigma=float(images['air'].std()))
            check(m['air']>.5 and min(m['parallax'],m['left'],m['right'])>1 and
                  max(m['detail'],m['phone'])<15 and m['clip']<.1 and m['sigma']>10,'view veto '+str(f)+str(m))
            metrics[str(f)]={k:round(v,5) for k,v in m.items()}
        check(rgb==report['rgb'],'pixels changed')
        check(not veto_sky.rejected({k+'.png':[0,0,h] for k,h in rgb.items()}),'prior veto')
        captures.append(dict(rgb=rgb,metrics=metrics,path=track))
    check(captures[0]==captures[1],'clean replay mismatch')
    check(not (folder/'ref/heaven').samefile(folder/'replay/heaven'),'duplicate run')
    return dict(**captures[0],source=stamp,calibration=calibration,forms=form,
                policy=digest([sha(Path(__file__)),sha(Path(sky_screen.__file__)),sha(LAB/'forms.py'),sha(HERE/'shape.py')]))

def run(cmd,folder,out=None):
    data=inspect(folder)
    if cmd=='screen':
        (folder/'screen.json').write_text(json.dumps(data,indent=2))
        print('Technical only',digest(data),data['path'])
        return
    check(cmd=='submit' and out and not out.exists(),'require fresh output')
    check(read(folder/'screen.json')==data and read(HERE/'evidence.json')==data,'changed or unknown capture')
    review_data=read(HERE/'internal.json')
    sky_screen.decision(review_data,data)
    check(set(review_data['forms'])==set(data['forms']),'form review incomplete')
    for obj in review_data['forms'].values():
        check(obj['passed'] is True and obj['note'].strip(),'object veto')
    out.mkdir(parents=True)
    for f in sorted(FRAMES):
        for name in ('hero','side','mobile'):
            key=f'{f:03}-{name}'
            with Image.open(folder/'ref'/(key+'.png')) as im:
                raw=im.tobytes()
                check(hashlib.sha256(raw).hexdigest()==data['rgb'][key],'export mismatch')
                Image.frombytes('RGB',im.size,raw).save(out/(key+'.png'))
    print('Local stills only. No motion approval.')
if __name__=='__main__':run(sys.argv[1],*map(Path,sys.argv[2:]))
