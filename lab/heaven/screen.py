"""Check the two local captures. No authority to submit, animate or release."""
import hashlib, json, sys
from pathlib import Path
import numpy as np
from PIL import Image
from review import check_path_lock,check,measure,FRAMES

def audit(folder):
    info=json.loads((folder/'report.json').read_text())
    check(check_path_lock((folder/'track.csv').read_text())==info['camera'],'camera mismatch')
    path=measure((folder/'track.csv').read_text())
    check(info['path']==path,'mismatched path')
    results={}
    for frame in FRAMES:
        def sample(name):
            key=f'{frame:03}-{name}'
            with Image.open(folder/(key+'.png')) as image:
                w=1600 if name=='hero' else 384 if name=='mobile' else 512
                check(image.size==(w,w*9//16) and image.mode=='RGB','wrong format')
                check(hashlib.sha256(image.tobytes()).hexdigest()==info['rgb'][key],key+' pixels')
                return np.asarray(image.resize((320,180),Image.Resampling.LANCZOS),dtype=float)
        ref=sample('air')
        def diff(a,b=ref):return float(np.abs(a-b).mean())
        clay=sample('clay')
        stat=dict(air=diff(sample('clear')),side=diff(sample('side')),detail=diff(sample('hero')),
                  phone=diff(sample('mobile')),left=diff(sample('clay-left'),clay),
                  right=diff(sample('clay-right'),clay),clip=float((ref.min(2)>251).mean()),
                  sigma=float(ref.mean(2).std()))
        results[frame]={k:round(v,4) for k,v in stat.items()}
        check(stat['air']>.5 and stat['side']>1 and stat['detail']<15 and stat['phone']<15
              and stat['left']>1 and stat['right']>1 and stat['clip']<.1 and stat['sigma']>10,
              'technical issue '+str(frame)+str(stat))
    return info,results

if __name__=='__main__':
    a,b=(audit(Path(x)) for x in sys.argv[1:])
    check(a==b,'replay mismatch')
    print(json.dumps(a[1],indent=2))
    print('HOLD: diagnostics only. Artistic and motion approvals absent.')
    sys.exit(3)
