"""Verify measurements from a source checkout without the original large PPMs."""
import csv, json
from audit import base, lab, reasons, check, stats, seconds, sha, control
from compare import regions
review=base/'review'
def read(f):
    return json.loads(f.read_text())
key=read(lab/'haiyan-speed/review/integration.json')['binding']
check(sha(lab/'haiyan-motion/lock.json')==key['lock'],'motion lock')
check(sha(lab/'haiyan-motion/review/audit.json')==key['audit'],'reference')
gold=control['rawFrameHashes']
def verify(take,mode,hold):
    data=read(review/(take+'.json'))
    with (review/(take+'.csv')).open() as f:times=list(csv.DictReader(f))
    run,rows=data['run'],data['frames']
    check(run['mode']==mode and run['threads']==4,'run')
    for name,expected in run['inputs'].items():check(key['inputs'][name]==expected,'setup '+name)
    for name,expected in run['source'].items():check(sha(base/name)==expected,name)
    check(len(rows)==len(times)==72 and len({r['sha'] for r in rows})==72,'count')
    check(all(i==r['frame']==int(times[i]['frame']) for i,r in enumerate(rows)),'order')
    check(all((int(t['history'])==0)==(i==0) for i,t in enumerate(times)),'cold start')
    check([t['sha']==gold[i] for i,t in enumerate(rows)].count(True)==data['originalMatches']==0,'matches')
    check(data['originalSecondsEstimate']==seconds and abs(seconds/run['total']-data['ratio'])<1e-8,'ratio')
    check(abs(run['setup']+run['render']-run['total'])<.0001 and run['setup']>0,'time')
    for phase,total in data['phaseTotals'].items():
        check(round(sum(float(t[phase]) for t in times),5)==total,phase)
    check(0<=run['render']-data['phaseTotals']['total']<3,'process time')
    check(data['warnings']==reasons(rows) and bool(data['warnings'])==hold,'status')
    for metric,summary in data['summary'].items():
        if metric.startswith('roi'):
            for name,rect in regions.items():
                if name!='all':
                    check(list(rect)==data['boxes'][name],name)
                    check(stats([r[metric][name] for r in rows])==summary[name],metric)
        else:
            check(stats([r[metric] for r in rows if metric in r])==summary,metric)
    print(take,'HOLD' if hold else 'experimental',round(data['ratio'],2),'x')
    return run['programSha']
check(verify('quality',5,False)==verify('sprint',2,True),'different executables')
video=read(review/'video.json')
check(video['reportSha']==sha(review/'quality.json'),'movie binding')
check(len(video['green'])==72 and min(map(min,video['green'][60:]))>max(map(max,video['green'][:60])),'signal')
check(video['encodeDB'][0]>32 and video['step'][0]>.25,'movie')
print('PASS records only. No visual approval.')
