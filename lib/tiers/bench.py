"""Closed renderer study, not a release or approval entry point."""
import hashlib,json,os,sys,time,subprocess as sp
from pathlib import Path
here=Path(__file__).resolve().parent
root=here.parents[1]
scene=root/'lab/ferry'
core=root/'lab/haiyan-cold'
sets={'truck':3,'quay':4,'memorial':6}
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def replace(s,x,y):
    if s.count(x)!=1:raise ValueError(x)
    return s.replace(x,y)
def run(cmd,wd,**opts):
    sp.run(cmd,cwd=wd,check=True,**opts)
def build(d):
    d.mkdir()
    gold=json.loads((scene/'review/render.json').read_text())
    light=(root/'lab/understory/light.h').read_text()
    (d/'diffuse.inc').write_text(light[light.index('float lum('):light.index('void expose(')])
    run([sys.executable,root/'lib/cinema/build.py'],scene,env=dict(os.environ,D=str(d)))
    for name in ['letters','lens']:
        if sha(d/name)!=gold[name]:raise ValueError(name)
    for name,h in json.loads((core/'review/sprint.json').read_text())['run']['source'].items():
        if sha(core/name)!=h:raise ValueError(name)
    main=(scene/'main.cpp').read_text().split('#include "camera.h"')[0]
    main+='#include "weather.h"\nFrame shipPose;float theta;V pivot;V unship(V a){return a;}\n'
    main+='size_t endHull=0,rampStart=0,rampEnd=0;\n'
    main+='void geometry(int f){shutterTime=.15f*f/23;camera(0);}\n'
    sh=(scene/'maritime.h').read_text()
    sh=replace(sh,' t=h.t;',' if(depth==0)recordHit(h); t=h.t;')
    sh=replace(sh,'  t=199;','  if(depth==0)primary.group=Sky; t=199;')
    (d/'shader.inc').write_text(replace(sh,'!h.find(o,d,170)','!intersect(h,o,d)'))
    take=(core/'take.inc').read_text()
    take=replace(take,'argc!=5','argc!=6')
    take=replace(take,'setID=5;','setID=atoi(argv[5]);')
    take=replace(take,'stepSize=.63;','layout();')
    take=replace(take,'updateWorld(frame==start);','if(frame==start)commit();')
    take=replace(take,'rtcReleaseDevice(device);','')
    (d/'test.cpp').write_text(main+take)
    run(['g++','-std=c++17','-w','-O3','-ffast-math','-march=native','-fopenmp','-I.',
         '-I'+str(d),'-I'+str(core),'-I../../lib/cinema','-I../daylight',d/'test.cpp','-l:libembree4.so.4','-o',d/'test'],scene)
    for name,i in sets.items():
        wd=d/str(i)
        wd.mkdir()
        run([d/'lens',str(i)],wd)
        run(['node',root/'lib/cinema/bake.mjs'],wd)
        for key in ('mesh.bin','volume.bin','volume.cfg'):
            if sha(wd/key)!=gold['sets'][name][key]:raise ValueError(name+key)
        (wd/'mesh.bin').unlink()
def shoot(d,name,count,mode=2):
    i=str(sets[name])
    out=d/(name+'-'+str(mode))
    out.mkdir()
    with (out/'times.csv').open('w') as log:
        start=time.monotonic()
        run([d/'test',str(mode),'0',str(count-1),out,i],d/i,stdout=log)
        wall=time.monotonic()-start
    print(name,wall,flush=True)
    (out/'seconds').write_text(str(wall))
if __name__=='__main__':
    d=Path(sys.argv[1]).resolve()
    build(d)
    for name in sets:shoot(d,name,int(sys.argv[2]))
