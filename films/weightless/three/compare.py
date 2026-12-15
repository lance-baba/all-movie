"""Check raw pixels directly. Both paths use the shipped scene and render at 540x960."""
import json,sys,statistics
from pathlib import Path
import numpy as np
from PIL import Image
here=Path(__file__).resolve().parent
prev=here.parent/'webgpu'
gpu,new=map(Path,sys.argv[1:3])
def rows(file):
    return {s['scene']:s for s in json.loads(file.read_text())['results']}
before=rows(prev/'measure.json')
after=rows(new/'time.json')
quality=json.loads((prev/'comparison.json').read_text())
def rgb(p):return np.array(Image.open(p).convert('RGB'),dtype='i2')
result={}
for name in ['alps','dunes','reef']:
    old=before[name]
    row=after[name]
    assert not row['errors'] and not row['delta']['repeat'] and old['identity']==row['identity']
    changes={}
    for k in [0,3,24,29,30,31,35,43,45,59]:
        key={0:'start',59:'end'}.get(k,k)
        diff=abs(rgb(gpu/f'{name}-{k}.png')-rgb(new/f'{name}-{key}.png'))
        changes[k]=[int(diff.any(axis=2).sum()),int(diff.max()),round(float(diff.mean()),8)]
    result[name]=dict(changedPixelsMaxChannelMAE=changes,previousMeanMs24to35=round(statistics.mean(old['times_ms'][24:36]),2),threeMeanMs24to35=row['mean_ms'],previousToOfflineSSIM=quality[name]['ssim'])
print(json.dumps(result,indent=2))
