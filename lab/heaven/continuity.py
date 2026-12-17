"""Lock the approved shot, not the old shading. No image/audio export or sign-off."""
from pathlib import Path
import re,sys,json,subprocess as sp
import numpy as np
from review import here,root,check,check_path_lock
from chart import telemetry

BASE='8685860a9006ff0e2d08ab9d7c197618df52a83c'
def prior(name):
    return sp.check_output(['git','show',BASE+':'+name],cwd=root)
def between(code,a,b):
    section=code[code.index(a):code.index(b,code.index(a))]
    return re.sub(rb'\s+',b'',re.sub(rb'//[^\n]*',b'',section))
def lock():
    import lighting
    lighting.verify()
    for name in ['lab/sky-gate/core.h','lab/heaven/sunrise.h','lab/heaven/air.h','lab/heaven/score/tianque.py','lab/heaven/score/air.py','lab/heaven/score/stage.py','lab/heaven/score/bank.json']:
        check((root/name).read_bytes()==prior(name),'protected source changed: '+name)
    for name,beg,end in [
         ('main.cpp',b'V journey(float t){',b'int main('),
         ('main.cpp',b'void draw(',b'#include <string>'),
         ('creatures.h',b'V spineAt(',b'void riverDragon('),
         ('creatures.h',b'V craneAt(',b'void beasts('),
         ('city.h',b'void realm(){',b'for(int i=0;i<72')]:
        before=prior('lab/heaven/'+name)
        after=(here/name).read_bytes()
        check(between(before,beg,end)==between(after,beg,end),'protected function changed: '+str(beg))
    check(b'chase(' not in (here/'main.cpp').read_bytes(),'third-person call restored')
def summary(folder):
    log=(Path(folder)/'track.csv').read_text()
    signature=check_path_lock(log)
    angles=np.asarray(telemetry(log))
    path=np.array([[float(x) for x in r.split(',')[2:5]] for r in log.splitlines() if r.startswith('path,')])
    check(len(path)==577,'sample count')
    length=np.linalg.norm(np.diff(path,axis=0),axis=1)
    return dict(revision=BASE,signature=signature,positions=len(path),
        distance_m=round(float(length.sum()),3),rise_m=round(float(path[-1,1]-path[0,1]),3),
        speed_kmh=[round(float(f(length)*24*3.6),2) for f in (np.min,np.max)],
        pitch_degrees=[float(f(angles[:,4])) for f in (np.min,np.max)])
if __name__=='__main__':
    lock()
    a,b=map(summary,sys.argv[1:])
    check(a==b,'camera mismatch')
    print(json.dumps(a,indent=2))
