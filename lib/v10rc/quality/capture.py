"""Collect geometry only. No command here writes an editorial decision."""
from pathlib import Path
import json, re, sys, tempfile
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import numpy as np
from quality import guard as g
from quality.shapes import measure,validate

def capture(study, cache):
    cfg=g.read(study/'profile.json')
    proof=study/'review/proof.json'
    assets=g.read(g.HERE/'assets.json')
    subjects=g.inventory(cfg,g.sha(proof) if proof.exists() else None,assets)
    target=study/'review/objects'
    target.parent.mkdir(exist_ok=True)
    g.need(not target.exists(),'use a fresh study')
    data=dict(inventory=g.fingerprint(subjects),checker=g.sha(g.HERE/'shapes.py'),sets={})
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        out=Path(tmp)/'objects'
        out.mkdir()
        for name,items in subjects.items():
            g.need(re.fullmatch('[a-zA-Z0-9_-]+',name),'unsafe set')
            (out/name).mkdir()
            path=cache/str(int(cfg['sets'][name]))/'mesh.bin'
            mesh=np.memmap(path,mode='r',dtype='<f4').reshape(-1,3,10)
            row=data['sets'][name]=dict(mesh=g.sha(path),objects={})
            for key,spec in items.items():
                observed,sheet=measure(mesh,spec)
                validate(observed,spec)
                row['objects'][key]=observed
                sheet.save(out/name/(key+'.png'))
        (out/'measured.json').write_text(json.dumps(data,indent=2)+'\n')
        out.rename(target)
    print('Inspect shapes before shading:',target)

if __name__=='__main__':
    try:
        capture(Path(sys.argv[1]),Path(sys.argv[2]))
    except (ValueError,KeyError,IndexError,TypeError,OSError) as e:
        sys.exit('HOLD '+str(e))
