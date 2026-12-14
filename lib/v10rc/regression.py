"""Check immutable references and replay release controls. Never issue approval."""
from pathlib import Path
import sys, re, tempfile, json, subprocess as sp
from studio import render,ROOT,HERE,read,need,sha,check_source,BAKE

def old_failure():
    # This adapter only describes the archived 12-shot sequence.
    root=ROOT/'films/twice'
    cuts=read(root/'profile.json')['cuts']
    new={int(k) for k in re.findall(r'case (\d+):eye=',(root/'camera.cpp').read_text())}
    controls={int(f.name.split('-')[0]) for f in (root/'review').glob('[0-9]*-on.webp')}
    seen={i for i,(a,b) in enumerate(cuts) if any(a<=f<=b for f in controls)}
    rough={int(re.fullmatch(r'guide(\d+)\.mp4',r['file'])[1]) for r in read(root/'review/rough.json')['shots']}
    return {'new':sorted(new),'controls':sorted(seen),'missing_both':sorted(new-seen-rough),
        'uncovered_frames':sum(cuts[i][1]+1-cuts[i][0] for i in new-seen-rough)}

def references():
    from quality.guard import library
    assets,receipt=library()
    print('PASS protected object integrity',len(assets),receipt)
    files=read(HERE/'references.json')
    for row in files:
        need(sha(ROOT/row['path'])==row['sha256'],'changed reference '+row['path'])
    result=old_failure()
    need(result['missing_both']==[2,3,6,7,9] and result['uncovered_frames']==396,'negative control changed')
    print('PASS reference integrity',len(files),'files. Historical failure',result)

def replay(cache):
    study=ROOT/'lab/triad'
    cfg,rec,proof=check_source(study)
    for k in ['lens','letters']:need(sha(cache/k)==rec[k],'changed '+k)
    results={}
    with tempfile.TemporaryDirectory() as td:
        for name,sid in cfg['sets'].items():
            wd=cache/str(sid)
            for f in BAKE:need(sha(wd/f)==rec['sets'][name][f],'changed bake '+name)
            row=results[name]={}
            for key,side,t in [('on',0,0),('side',1,0),('side_at_end',1,1)]:
                out=Path(td)/'replay.ppm'
                sp.run([cache/'lens',str(sid),str(cfg['controlWidth']),str(cfg['controlStrata']),
                    out,'0',str(side),str(t)],check=True,cwd=wd,stderr=sp.DEVNULL)
                row[key]=sha(out)
            for label,frame in [('start',0),('half',1),('end',2)]:
                render(cache,cfg,dict(set=name,start=0,stop=1),0,2,frame,out,-1)
                row[label]=sha(out)
            need(row['start']==row['on'] and row['end']==row['side_at_end'],'endpoint drift')
            if name!='rain':need(row['end']==row['side'],'static subject drift')
            else:need(row['end']!=row['side'],'no rain clock response')
            need(all(row[k]==rec['sets'][name][k] for k in ['on','side']),'replay drift '+name)
            need(row['half'] not in (row['on'],row['side']) and row['half']!=row['end'],'camera path '+name)
            print('PASS',name,'replay, midpoint and endpoint',flush=True)
    print(json.dumps(dict(proof=proof,controls=results),indent=2))

if __name__=='__main__':
    references()
    if len(sys.argv)>1:replay(Path(sys.argv[1]).resolve())
