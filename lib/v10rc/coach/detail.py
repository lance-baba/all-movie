"""Measure visible coating and glass responses instead of a whole-frame change."""
from pathlib import Path
import tempfile,subprocess as sp,hashlib
import numpy as np
from PIL import Image
here=Path(__file__).resolve().parent
repo=here.parents[2]

def sample(mask,normal,disabled):
    delta=abs(normal-disabled).mean(axis=2)
    counts={}
    for index,key in enumerate(('enamel','chrome','lens'),1):
        use=mask==index
        area=int(use.sum())
        if area<100:raise ValueError('too few visible pixels for '+key)
        counts[key]={'visible':area,'responding':int((delta[use]>3).sum()),
                     'mae':round(float(delta[use].mean()),4)}
    return counts

def trace(cache,study,cfg):
    with tempfile.TemporaryDirectory() as d:
        binary=Path(d)/'coverage'
        sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',
                '-I'+str(study),'-I'+str(cache),'-I'+str(repo/'lib/cinema'),
                '-I'+str(repo/'lab/daylight'),here/'coverage.cpp',
                '-l:libembree4.so.4','-o',binary],check=True)
        results={}
        for name,sid in cfg['sets'].items():
            raw=sp.check_output([binary,str(sid)])
            mask=np.frombuffer(raw,dtype='u1').reshape(256,512)
            def frame(key):
                with Image.open(cache/str(sid)/(key+'.ppm')) as im:
                    return np.array(im.convert('RGB'),dtype='f')
            base=frame('on')
            counts={key:sample(mask,base,frame(key)) for key in ('surface','reflection')}
            counts['mask']=hashlib.sha256(raw).hexdigest()
            results[name]=counts
        return results
