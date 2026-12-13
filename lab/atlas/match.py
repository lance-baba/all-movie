"""Check independent interpolation and optionally compare against a prior audit."""
import argparse,json
from pathlib import Path
import numpy as np
from PIL import Image
from continuity import check_probe
from proof import digest,require
from build import profile,out

def compare(scene,report,folder):
    rows={}
    for k,run in report['runs'].items():
        name=f'{scene}-{k}.png'
        first,second=folder/name,out/'proof'/name
        require(first.resolve()!=second.resolve(),'need another run')
        require(digest(second)==run['sha256'],'capture mismatch')
        with Image.open(first) as a,Image.open(second) as b:
            require(a.size==b.size and a.mode==b.mode=='RGB','format mismatch')
            error=np.abs(np.asarray(a,dtype='int16')-np.asarray(b,dtype='int16'))
            rows[k]=dict(previous=digest(first),current=digest(second),mae=float(error.mean()),max_abs=int(error.max()))
    return dict(scene=scene,identical=sum(v['previous']==v['current'] for v in rows.values()),images=rows)
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--previous',type=Path)
    arg.add_argument('--scene',default='rail',choices=list(profile['rooms']))
    args=arg.parse_args()
    data={s:json.loads((out/f'{s}.json').read_text()) for s in profile['rooms']}
    tests={s:check_probe(s,r,data[s]) for s,r in profile['rooms'].items()}
    print('max interpolation error',tests)
    (out/'sampler.json').write_text(json.dumps(tests,indent=2)+'\n')
    if args.previous:
        result=compare(args.scene,data[args.scene],args.previous)
        print('cross-run identical',result['identical'],'of',len(result['images']))
        (out/'crossrun.json').write_text(json.dumps(result,indent=2)+'\n')
        require(max(x['mae'] for x in result['images'].values())<=.06,'cross-run drift')
