"""Inspect consecutive native-gate frames against independent full-grid renders."""
from probe import *
from meter import evaluate
import time
def audit(exe,source,takes,out):
    task=json.loads((source/'probes.json').read_text())
    check(task['binding']==ready(exe),'unverified render')
    out.mkdir()
    result=dict(proof=sha(source/'probes.json'),width=1088,sets={})
    for i in [3,2,4]:
        name=list(regions)[i-2]
        frames=task['sets'][name]['frames']
        target=takes/f'trial{i}'
        for _ in range(1200):
            last=target/f'{frames[-1]}.ppm'
            if last.exists() and last.stat().st_size>=1088*544*3:break
            time.sleep(1)
        check(last.exists(),'missing picture')
        d=out/name
        shoot(exe,i,1088,49,frames[0],3,d)
        reads=[(rgb(target/f'{k}.ppm'),rgb(d/f'{k}.ppm')) for k in frames]
        stats=evaluate(name,reads)
        check(all((a.shape==b.shape==(1088,544,3)) for a,b in reads),'wrong dimensions')
        result['sets'][name]=dict(frames=frames,measurements=stats,
          compared=[sha(target/f'{k}.ppm') for k in frames],reference=[sha(d/f'{k}.ppm') for k in frames],
          within_budget=all(x<=1.55 and y<=11 and z<=2 for x,y,z in stats.values()))
        print(name,stats,flush=True)
        (out/'spot.json').write_text(json.dumps(result,indent=2)+'\n')
if __name__=='__main__':
    audit(*[Path(x).resolve() for x in sys.argv[1:]])
