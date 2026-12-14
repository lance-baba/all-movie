"""Compare independent cold builds, archived masters and the end of each short move."""
from bench import scene,sha,Path,json,sets,sys,here,core
import csv, hashlib
import numpy as np
from PIL import Image
boxes={'truck':(300,210,870,754),'quay':(720,235,1410,714),'memorial':(454,149,1368,651)}
def read(p):
    with Image.open(p) as im:
        if im.size!=(1600,800) or im.mode!='RGB':raise ValueError('format')
        return np.asarray(im,dtype=np.float32)
def measure(a,b,box):
    x,y,r,t=box
    diff=a-b
    def score(d):
        return [round(float(10*np.log10(65025/max(1e-10,float((d*d).mean())))),4),round(float(abs(d).mean()),4)]
    return dict(all=score(diff),detail=score(diff[y:t,x:r]))
def ok(m):
    return m['all'][0]>=33 and m['all'][1]<=2 and m['detail'][0]>=27 and m['detail'][1]<=6
def compare(d,name):
    a,b=[d/i/(name+'-2') for i in ('a','b')]
    reference=read(scene/'review'/f'{name}-hero.webp')
    gold=json.loads((scene/'review/render.json').read_text())['sets'][name]
    if hashlib.sha256(b'P6\n1600 800\n255\n'+reference.astype('uint8').tobytes()).hexdigest()!=gold['hero']:
        raise ValueError('archived frame')
    def scores(folder):
        with (folder/'times.csv').open() as f:times=list(csv.DictReader(f))
        if [int(t['frame']) for t in times]!=list(range(24)) or int(times[0]['history'])!=0:raise ValueError('sequence')
        return dict(wall=float((folder/'seconds').read_text()),perFrame=[float(t['total']) for t in times])
    runs=list(map(scores,(a,b)))
    frames=[];steps=[]
    for i in range(24):
        key=f'{i}.ppm'
        h=sha(a/key)
        if sha(b/key)!=h:raise ValueError('build mismatch '+name+key)
        frames.append(h)
        im=read(a/key)
        if i:steps.append(round(float(abs(im-last).mean()),5))
        else:first=measure(reference,im,boxes[name])
        last=im
    ref=d/'a'/(name+'.ppm')
    end=measure(read(ref),last,boxes[name])
    stable=len(set(frames))==24 and min(steps)>0 and max(steps)<3*np.median(steps)
    result=dict(runs=runs,frames=frames,steps=steps,box=boxes[name],first=first,last=end,
                refFirst=gold['hero'],refEnd=sha(ref),endSeconds=float((d/'a'/(name+'.seconds')).read_text()),
                screen=bool(stable and ok(first) and ok(end)))
    q=d/'a'/(name+'-5')
    if (q/'seconds').exists():
        result['qualityProbe']=measure(reference,read(q/'0.ppm'),boxes[name])
        result['qualityWall']=float((q/'seconds').read_text())
    return result
if __name__=='__main__':
    d=Path(sys.argv[1])
    if sha(d/'a/test')!=sha(d/'b/test'):raise ValueError('binary drift')
    result={name:compare(d,name) for name in sets}
    print(json.dumps(dict(binary=sha(d/'a/test'),adapter=sha(here/'bench.py'),kernel=sha(core/'review/sprint.json'),scenes=result),indent=2))
