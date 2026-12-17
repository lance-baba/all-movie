"""Read-only V10 Tianque handoff. Never grants approval."""
import hashlib,json,sys,os,subprocess as sp,tempfile,shutil
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[2]
base=root/'lab/heaven'
kit=base/'crown'
sys.path.insert(0,str(kit))
from capture import signature,compile_at,check
from inspect_pass import digest,sky_screen,trajectory
def data(n):return json.loads((kit/(n+'.json')).read_text())
def sha(b):return hashlib.sha256(b).hexdigest()
for group,items in json.loads(Path(__file__).with_name('lock.json').read_text()).items():
    for key,value in items.items(): check(sha((base/key).read_bytes())==value,'drift '+key)
    print(group,len(items))
for tool in ('g++','ffmpeg','ffprobe','curl'):check(shutil.which(tool),'missing '+tool)
import scipy
ev=data('evidence');tr=data('trial');sound=data('sound-review')
check(signature()==ev['source'] and digest(ev)==tr['screen'],'source')
sky_screen.decision(data('internal'),ev)
check(len(set(tr['rgb'].values()))==720 and sound['source']==tr['video']==data('metrics')['video'],'media link')
check((kit/'route.cpp.in').read_bytes()==(base/'flight/route.cpp.in').read_bytes(),'dragon')
for p in (kit/'stills').glob('*.png'):
    check(sha(Image.open(p).tobytes())==ev['rgb'][p.stem]==tr['rgb'][str(int(p.stem[:3]))],'image '+p.name)
check(len(list((kit/'stills').glob('*.png')))==12,'stills')
if sys.argv[1:]==['--render']:
    with tempfile.TemporaryDirectory() as d:
        d=Path(d);compile_at(d)
        with (d/'track').open('wb') as log:
            buf=sp.check_output([d/'heaven','1600','9','88','214','521'],stderr=log,
               env=dict(PATH=os.environ['PATH'],OMP_NUM_THREADS='4'))
        check(trajectory((d/'track').read_text())==ev['path'],'camera')
        for i,f in enumerate([88,214,521]):
            check(sha(buf[i*4320000:(i+1)*4320000])==tr['rgb'][str(f)],'replay '+str(f))
    print('3 full-size frames reproduced')
elif sys.argv[1:]:raise ValueError('use --render')
print('V10 Tianque 1.0 reference verified. No new shot approval.')
