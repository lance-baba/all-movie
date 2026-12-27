"""Make a compact binary of poses for the review page and an independent Python kit."""
import sys,json
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import numpy as np
sys.path.insert(0,'../..')
from lib.hand_motion import CATALOG,sample,ROOT,_contacts,TRACE
from lib.hand_motion.__main__ import encode
def pack():
    labels=[]
    data=[]
    for action,row in CATALOG.items():
        fitted=row['key'] in _contacts()
        presets=list(row['variants']) + (['fit'] if fitted else [])
        labels.append(dict(id=action,title=row['title'],key=row['key'],count=row['accepted'],
                           default=row['default'],variants={},fit=fitted))
        for version in presets:
            variant=row['default'] if version=='fit' else version
            timing=row['variants'][variant]['selected_seconds']
            times=np.interp(np.arange(97),[0,36,60,96],np.cumsum([0]+timing)/sum(timing))
            labels[-1]['variants'][version]=dict(offset=len(data),duration=round(sum(timing),3),phase=timing)
            for u in times:
                pose=sample(action,min(1,u),variant=variant,contact=version=='fit')
                data.append(np.vstack([pose['joints'].reshape(-1,3),pose['wrist']]))
            if version=='fit':
                labels[-1]['prop']=sample(action,.5,contact=True)['prop']
    raw=(np.array(data)*100).round()
    if abs(raw).max()>=32768:raise ValueError('position overflow')
    raw.astype('<i2').tofile('motions.bin')
    Path('catalog.json').write_text(json.dumps(dict(data=labels,license=TRACE['license'],
        source=TRACE['source']),ensure_ascii=False,default=encode)+'\n')
    with ZipFile('hand-motion-kit.zip','w',ZIP_DEFLATED) as z:
        for f in sorted(ROOT.rglob('*')):
            if f.suffix in ('.py','.md','.json','.npz','.txt'):
                z.write(f,Path('lib/hand_motion')/f.relative_to(ROOT))
        z.writestr('README.md',(ROOT/'README.md').read_text().replace('(research/NOTES.md)','(lib/hand_motion/research/NOTES.md)'))
        z.write(ROOT/'CREDITS.md','CREDITS.md')
        for f in ('index.html','motions.bin','catalog.json','viewer.js','style.css','poster.jpg','demo.mp4'):
            z.write(f,'preview/'+f)
if __name__=='__main__':pack()
