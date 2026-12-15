"""12 Hz quality experiment. All inputs are the signed still build or original route."""
from probe import *
from meter import evaluate
from PIL import Image
import time
def save(folder,record):
    (folder/'record.json').write_text(json.dumps(record,indent=2)+'\n')
def run(exe,source,folder,mode,ids):
    data=json.loads((source/'probes.json').read_text())
    check(data['binding']==ready(exe) and sha(here/'probe.py')==data['code'],'stale proof')
    for i in ids:
        tm=time.monotonic()
        name=list(regions)[i-2]
        row=data['sets'][name]
        for f,digest in row['samples'].items():check(sha(source/name/f)==digest,'unbound sample')
        check(sha(source/('geometry'+str(i))/'mesh.bin')==row['geometry']['sha'],'geometry')
        first=row['frames'][0]
        tier=row['tiers']['selected']
        dest=folder/(mode+str(i))
        entry=dict(name=name,proof=sha(source/'probes.json'),phase=mode,rate=12,script=sha(Path(__file__)))
        if mode=='controls':
            dest.mkdir()
            ref=rgb(source/name/f'{first+1}.ppm.9')
            delta={}
            for m in [1,2,4,8,16,32]:
                shoot(exe,i,448,9,first+1,1,dest/str(m),m)
                diff=float(np.abs(ref-rgb(dest/str(m)/(str(first+1)+'.ppm'))).mean())
                check(diff>0,'unchanged switch '+str(m))
                delta[m]=round(diff,6)
            entry['delta']=delta
        elif mode=='adaptive':
            check(i==4,'adaptive only for water')
            shoot(exe,i,448,49,first,3,dest,ADAPT='1')
            quality=evaluate(name,[(rgb(dest/f'{k}.ppm'),rgb(source/name/f'{k}.ppm.49')) for k in row['frames']])
            entry.update(quality=quality,qualified=all(x<=1.55 and y<=11 and z<=2.0 for x,y,z in quality.values()))
        elif mode=='trial':
            ctrl=json.loads((folder/f'controls{i}/record.json').read_text())
            check(ctrl['proof']==entry['proof'] and min(ctrl['delta'].values())>0,'controls')
            static=json.loads((here/'static-report.json').read_text())
            spp=max(static['sets'][name]['selected'],tier)
            flags={}
            if i==4:
                opt=json.loads((folder/'adaptive4/record.json').read_text())
                check(opt['proof']==entry['proof'],'unbound adaptive test')
                if opt['qualified']:flags['ADAPT']='1'
            entry.update(spp=spp,adaptive=bool(flags),width=1088)
            print(name,spp,flags,flush=True)
            shoot(exe,i,1088,spp,0,60,dest,**flags)
        else:raise ValueError(mode)
        entry.update(seconds=round(time.monotonic()-tm,3),files={str(f.relative_to(dest)):sha(f) for f in sorted(dest.rglob('*.ppm'))})
        save(dest,entry)
        print(name,mode,entry['seconds'],flush=True)
if __name__=='__main__':
    run(*map(lambda p:Path(p).resolve(),sys.argv[1:4]),sys.argv[4],list(map(int,sys.argv[5:])))
