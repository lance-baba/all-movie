"""Reject sampling drift locally against time-matched 49 spp. No artistic release."""
import argparse, json, hashlib
from pathlib import Path
import numpy as np
from PIL import Image

here=Path(__file__).resolve().parent
repo=here.parents[2]
study=repo/'lab/wildflight'
# Normalized rectangles on the uncropped upright gate.
regions={
 'alps':{'sky':(0,0,.64,.155),'sunlit':(.49,.195,.995,.39),'person':(.5,.39,.845,.52),'valley':(.06,.52,.94,.91)},
 'dunes':{'ridge':(.1,.27,.97,.49),'grains':(.02,.64,.97,.94),'person':(.48,.475,.85,.65),'sky':(.1,.05,.9,.18)},
 'reef':{'canopy':(.55,.025,.95,.21),'shoals':(.085,.245,.705,.39),'person':(.19,.445,.48,.636),'sea':(.067,.665,.955,.907),'glint':(0,0,.29,.13)}
}
ladder=[4,9,16,25,36,49]

def check(ok,why):
    if not ok:raise ValueError('HOLD '+why)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def rgb(path):
    with Image.open(path) as pic:
        check(pic.mode=='RGB' and pic.width==2*pic.height,'unexpected gate')
        return np.asarray(pic.transpose(Image.Transpose.ROTATE_270),dtype=np.float32)
def evaluate(name,pairs):
    # Compare signed sampling residuals, not the unregistered motion of the subject.
    peak={}
    prev=None
    for a,b in pairs:
        check(a.shape==b.shape,'different frame sizes')
        h,w,_=a.shape
        e=(a-b)@np.array([.2126,.7152,.0722],dtype=np.float32)
        for label,(x,y,r,t) in dict(full=(0,0,1,1),**regions[name]).items():
            rect=np.s_[int(y*h):int(t*h),int(x*w):int(r*w)]
            d=np.abs(e[rect])
            peak[label]=[max(v,z) for v,z in zip(peak.get(label,[0,0,0]),[
                float(d.mean()),float(np.percentile(d,99)),0 if prev is None else float(np.abs(e[rect]-prev[rect]).mean())])]
        prev=e
    check(bool(peak),'no samples')
    return {k:[round(x,4) for x in v] for k,v in peak.items()}
def choose(name,probe):
    log={}
    for spp in ladder:
        peaks=evaluate(name,probe(spp))
        log[spp]=peaks
        if all(mean<=1.55 and p99<=11 and flicker<=2.0 for mean,p99,flicker in peaks.values()):
            return dict(selected=spp,measurements=log)
    raise ValueError('HOLD reference mismatch')
def controls():
    a=np.full((160,80,3),50,np.float32)
    b=a.copy();b[78:91,18:32]+=30
    assert choose('reef',lambda s:[(b if s<16 else a,a)])['selected']==16
    assert choose('alps',lambda s:[(a+1.25,a),(a-1.25 if s==4 else a,a)])['selected']==9
    assert choose('dunes',lambda s:[(a,a),(a,a)])['selected']==4
    print('PASS localized error, alternating residual, exact control')
def stills(cache,out):
    import subprocess
    root=study/'review'
    rec=json.loads((root/'render.json').read_text())
    check(sha(cache/'lens')==rec['lens'],'wrong executable')
    out.mkdir()
    result={'mode':'same-camera stills only','proof':sha(root/'proof.json'),'meter':sha(Path(__file__)),'sets':{}}
    for name,i in zip(regions,[2,3,4]):
        src=cache/str(i)
        for file in ('mesh.bin','volume.bin','volume.cfg'):
            check(sha(src/file)==rec['sets'][name][file],'different bake')
        ref=root/(name+'-hero.webp')
        check(sha(ref)==json.loads((root/'proof.json').read_text())['review/'+ref.name],'wrong master')
        master=rgb(ref)
        files={}
        def probe(spp):
            if spp==49:
                return [(master,master)]
            dest=out/f'{name}-{spp}.ppm'
            subprocess.run([cache/'lens',str(i),'1600',str(int(spp**.5)),dest,'0','0'],cwd=src,check=True)
            files[str(spp)]=sha(dest)
            return [(rgb(dest),master)]
        row=choose(name,probe)
        row['candidates']=files
        result['sets'][name]=row
        print(name,row['selected'],flush=True)
    (out/'static-report.json').write_text(json.dumps(result,indent=2)+'\n')
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--cache',type=Path)
    parser.add_argument('--out',type=Path)
    args=parser.parse_args()
    controls()
    if args.cache:stills(args.cache.resolve(),args.out.resolve())
