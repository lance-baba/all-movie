"""Test the sampling detector on the previously screened 12 fps pilot only."""
import json,os,sys,subprocess as sp
from pathlib import Path
from meter import here,sha,check,regions,choose,rgb
film=here.parent
pilot=Path(sys.argv[1]).resolve()
dst=Path(sys.argv[2]).resolve()
cache=Path(os.environ['D']).resolve()
bind=json.loads((pilot/'binding.json').read_text())
check(sha(pilot/'pilot')==bind['renderer'],'old renderer mismatch')
check(all(sha(film/k)==v for k,v in bind['sources'].items()),'old film drift')
lab=here.parents[2]/'lab/weightless'
check(sha(lab/'review/approval.json')==bind['approval'],'original art approval missing')
check(sha(lab/'review/proof.json')==bind['proof'],'wrong original')
report=json.loads((lab/'review/render.json').read_text())
dst.mkdir()
env=dict(os.environ,pilot=str(pilot))
out=dict(study='original weightless, not wildflight',renderer=bind['renderer'],meter=sha(here/'meter.py'),frames=[29,30,31],fps=12,gate=[224,448],sets={})
for i,name in enumerate(regions,2):
    for f in ('mesh.bin','volume.bin','volume.cfg'):
        check(sha(cache/str(i)/f)==report['sets'][name][f],'different cache')
    hashes={}
    def shoot(spp):
        d=dst/f'{name}-{spp}'
        d.mkdir()
        sp.run(['bash',film/'try.sh',str(i),'448',str(spp),'29','3',d],env=env,check=True)
        files=[d/f'{k}.ppm' for k in out['frames']]
        hashes[spp]=[sha(p) for p in files]
        check(len(set(hashes[spp]))==3,'duplicate time')
        return [rgb(p) for p in files]
    ref=shoot(49)
    def probe(spp):return zip(ref if spp==49 else shoot(spp),ref)
    row=choose(name,probe)
    # Comparator self-check. Inject time-varying luminance errors in a copy of
    # a real reference strip. Mean and p99 individually remain within limits.
    def alternate(spp):
        return zip([a+(1.3 if k%2 else -1.3) for k,a in enumerate(ref)] if spp==4 else ref,ref)
    injected=choose(name,alternate)
    check(injected['selected']==9,'unseen temporal fault')
    row['injected_control']=injected['measurements'][4]['full']
    row['frames']=hashes
    out['sets'][name]=row
    print(name,row['selected'],row['injected_control'],flush=True)
(dst/'temporal.json').write_text(json.dumps(out,indent=2)+'\n')
