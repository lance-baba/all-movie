"""Compare two separate builds to each other AND the archived raw buffers."""
import json,sys
from pathlib import Path
from studio import sha,need,check_source,BAKE,ROOT
def compare(a,b,study):
    cfg,rec,proof=check_source(study)
    result=dict(proof=proof,width=cfg['width'],height=cfg['width']//2,spp=cfg['strata']**2,sets={})
    for name,sid in cfg['sets'].items():
        row=result['sets'][name]={}
        for k in (*BAKE,'hero.ppm'):
            x,y=(d/str(sid)/k for d in (a,b))
            need(not x.samefile(y),'shared input '+name+'/'+k)
            h1,h2=sha(x),sha(y)
            need(h1==h2==rec['sets'][name][k.removesuffix('.ppm')],'drift '+name+'/'+k)
            row[k]=[h1,h2]
    return result
if __name__=='__main__':
    a,b=map(Path,sys.argv[1:3])
    study=Path(sys.argv[3]) if len(sys.argv)>3 else ROOT/'lab/triad'
    print(json.dumps(compare(a,b,study),indent=2))
