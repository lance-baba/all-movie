"""Short independent 4 spp camera tests. No release or approval."""
from pathlib import Path
import json,sys
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'lib/c17'))
from dual import run,save,RATES
def case(fps):
    doc=json.loads((here/'profile.json').read_text())
    doc['shots']=doc['shots'][:1]
    doc['cuts']=doc['cuts'][:1]
    if fps!=24:
        doc['width']=256
        doc['cuts']=[[0,0]]
        doc['shots'][0]['peak']=.21
    return doc
if __name__=='__main__':
    d=Path(sys.argv[1]).resolve()
    for fps in RATES:
        path=d/f'test{fps}.json'
        save(path,case(fps))
        run(path,'production',fps,d/'bin',d/f'test{fps}')
