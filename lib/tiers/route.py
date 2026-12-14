"""Plan every shot and dispatch supported technical drafts. Never relabel a draft as a master."""
from pathlib import Path
import argparse,json,subprocess as sp,sys
from bench import core,scene,here,sha,sets,shoot
from check import ok,measure,read
master='master'
def pin():
    manifest=json.loads((here/'kernel.json').read_text())
    for p,h in manifest.items():
        if sha(core/p)!=h:raise ValueError('kernel drift '+p)

def choose(role,hazards,proof):
    if role not in ('ordinary','key','reference') or not isinstance(hazards,list):
        raise ValueError('role or hazards')
    if role=='reference' or not proof or 'identity' in hazards or 'contact' in hazards:
        return master
    if not proof.get('qualityOK'):return master
    if role=='key' or hazards or not proof.get('sprintOK'):return 'quality'
    return 'sprint'

def plan(data,annotations,proofs):
    rows=data['shots']
    if not rows or len(rows)!=len(data['cuts']) or data['fps']!=24:raise ValueError('coverage')
    if set(annotations)!={str(i) for i in range(len(rows))}:raise ValueError('annotations')
    result=[];start=0
    for i,(row,(a,b)) in enumerate(zip(rows,data['cuts'])):
        if row['id']!=i or a!=start or b<a or not a<=row['peak']<=b:raise ValueError('cut')
        start=b+1
        meta=annotations[str(i)]
        tier=choose(meta['role'],meta['hazards'],proofs.get(i))
        result.append(dict(id=i,set=row['set'],frames=b-a+1,pilot=min(b-a+1,72),
                           draft=tier,release=master,risk=row['risk']))
    if start!=data['frames']:raise ValueError('length')
    return result

def estimate(cuts):
    n=0;pilot=0
    for a,b in cuts:
        if a!=n or b<a:raise ValueError('timeline')
        n=b+1;pilot+=min(b-a+1,72)
    return dict(frames=n,pilotWindowFrames=pilot,withoutReuse=n+pilot,
                withFullReuse=n,savedPercent=round(100*pilot/(n+pilot),2))

def probes(path,folder):
    """Untrusted probes can only change draft advice, never grant release."""
    doc=json.loads((folder/'probes.json').read_text())
    if doc['profile']!=sha(path) or doc['kernel']!=sha(here/'kernel.json'):
        raise ValueError('stale probes')
    data=json.loads(path.read_text())
    result={}
    for i,row in enumerate(data['shots']):
        entry=doc['shots'].get(str(i))
        if not entry:continue
        a,b=data['cuts'][i]
        rect=entry['box']
        x,y,r,t=rect
        if not (0<=x<r<=1600 and 0<=y<t<=800):raise ValueError('box')
        checks={'quality':[], 'sprint':[]}
        for f in sorted({a,(a+b)//2,b,row['peak']}):
            def image(tier):
                name=f'{i}/{tier}/{f}.ppm'
                p=folder/name
                if p.is_symlink() or sha(p)!=entry['files'][name]:raise ValueError('probe drift')
                return read(p)
            ref=image('master')
            for tier in checks:
                checks[tier].append(measure(ref,image(tier),rect))
        result[i]={k+'OK':all(map(ok,v)) for k,v in checks.items()}
        result[i]['measurements']=checks
    return result

def proofs(path):
    # Only matching fixture timelines inherit measurements. New shots need their own probe.
    if sha(path)==sha(here/'study.json'):
        report=json.loads((here/'review/cross.json').read_text())
        if report['adapter']!=sha(here/'bench.py') or report['kernel']!=sha(core/'review/sprint.json'):
            raise ValueError('stale study')
        return {i:dict(sprintOK=row['screen'],qualityOK=ok(row['qualityProbe']))
                for i,name in enumerate(sets) for row in [report['scenes'][name]]}
    return {}

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('profile',type=Path)
    ap.add_argument('--roles',type=Path)
    ap.add_argument('--probes',type=Path)
    ap.add_argument('--dispatch',type=int)
    ap.add_argument('--build',type=Path)
    args=ap.parse_args()
    pin()
    data=json.loads(args.profile.read_text())
    output=estimate(data['cuts'])
    if args.roles:
        roles=json.loads(args.roles.read_text())
        if roles['profile']!=sha(args.profile):raise ValueError('wrong timeline')
        evidence=probes(args.profile,args.probes) if args.probes else proofs(args.profile)
        output['shots']=plan(data,roles['shots'],evidence)
        output['checks']=evidence
    if args.dispatch is not None:
        if args.probes or not args.build or args.dispatch<0 or not args.roles:raise ValueError('build and roles required')
        row=output['shots'][args.dispatch]
        if sha(args.profile)!=sha(here/'study.json'):raise ValueError('use studio for new masters')
        d=args.build.resolve()
        report=json.loads((here/'review/cross.json').read_text())
        name=row['set'];sid=str(sets[name])
        gold=json.loads((scene/'review/render.json').read_text())
        for file,h in [(d/'test',report['binary']),(d/'lens',gold['lens']),(d/'letters',gold['letters']),
                       (d/sid/'volume.bin',gold['sets'][name]['volume.bin'])]:
            if sha(file)!=h:raise ValueError('changed build '+str(file))
        mode={'quality':5,'sprint':2}.get(row['draft'])
        if mode:shoot(d,name,row['frames'],mode)
        else:
            dest=d/(name+'-master')
            dest.mkdir()
            for f in range(row['frames']):
                sp.run([d/'lens',sid,'1600','7',dest/f'{f}.ppm','0','0',str(.15*f/23)],cwd=d/sid,check=True)
    print(json.dumps(output,ensure_ascii=False,indent=2))
if __name__=='__main__':main()
