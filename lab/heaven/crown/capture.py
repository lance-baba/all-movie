"""Separate staging for the flight study. Verify the original renderer before placement."""
import sys,shutil,os,subprocess,tempfile,hashlib,json
from pathlib import Path
from PIL import Image
HERE=Path(__file__).resolve().parent
LAB=HERE.parent
ROOT=LAB.parents[1]
sys.path.insert(0,str(LAB))
import pathcheck as review,lighting
from review import check
FRAMES=(24,88,132,214,235,320,429,459,521,590,649,719)
LABELS=('hero','clay','clay-left','clay-right','clear','air','side','mobile')
def signature():
    lighting.verify()
    files=[HERE/'capture.py',HERE/'pathcheck.py',*sorted(HERE.glob('*.in')),LAB/'review.py',LAB/'screen.py',LAB/'lighting.py']
    return hashlib.sha256(''.join(hashlib.sha256(p.read_bytes()).hexdigest() for p in files).encode()).hexdigest()
def compile_at(out):
    with tempfile.TemporaryDirectory() as tmp:
        top=Path(tmp)
        lab=top/'lab/heaven'
        lab.mkdir(parents=True)
        for name in ['lab/sky-gate','lab/daylight','films','lib']:
            (top/name).symlink_to(ROOT/name)
        for src in [LAB/'build',*LAB.glob('*.h')]:
            shutil.copy(src,lab/src.name)
        main=(LAB/'main.cpp').read_text()
        code=(LAB/'creatures.h').read_text()
        main=main.replace('int main(', (HERE/'world.in').read_text()+'\nint main(').replace(' realm();commit();',' realm();summitWard();commit();')
        main=main[:main.index(' camera(cam,cam+gaze')]+(HERE/'camera.in').read_text()+main[main.index(' return {p,d,bank};'):]
        main=main.replace('576','720')
        code=code.replace('void beasts(float t){','void beasts(float t){\n'+(HERE/'life.in').read_text())
        check(code.count(' riverDragon(t);')==1,'unexpected instance count')
        code=code.replace('void beasts(float t){',(HERE/'route.cpp.in').read_text()+'\nvoid beasts(float t){')
        code=code.replace(' riverDragon(t);',' Frame old=F;F=passage(t);riverDragon(t);F=old;')
        (lab/'creatures.h').write_text(code)
        anchor='   V head=m.p+Y*1.48;'
        check(main.count(anchor)==1,'unexpected path probe')
        (lab/'main.cpp').write_text(main.replace(anchor,anchor+'probePass(f,T);'))
        subprocess.run(['bash',lab/'build',out],check=True,cwd=top)
def capture(folder,reference):
    stamp=signature()
    folder.mkdir(parents=True,exist_ok=False)
    compile_at(folder)
    env={k:v for k,v in os.environ.items() if k not in ('SHAPES','HEAVEN_REFERENCE')}
    if reference:env['HEAVEN_REFERENCE']='1'
    env.update(PROOF='1',OMP_NUM_THREADS='4')
    rgb={}
    with (folder/'track.csv').open('wb') as log,subprocess.Popen(
        [folder/'heaven','1600','9',*map(str,FRAMES)],env=env,stderr=log,stdout=subprocess.PIPE) as p:
        for f in FRAMES:
            for label,w in zip(LABELS,[1600]+[512]*6+[384]):
                size=(w,w*9//16)
                raw=p.stdout.read(w*size[1]*3)
                check(len(raw)==w*size[1]*3,'incomplete frame')
                key=f'{f:03}-{label}'
                rgb[key]=hashlib.sha256(raw).hexdigest()
                Image.frombytes('RGB',size,raw).save(folder/(key+'.png'),compress_level=1)
            print('captured',f,flush=True)
        check(not p.stdout.read() and p.wait()==0,'unexpected renderer exit')
    log=(folder/'track.csv').read_text()
    info=dict(source=stamp,camera=review.check_path_lock(log),path=review.measure(log),rgb=rgb,
              status='STILLS_ONLY',reference=reference)
    (folder/'report.json').write_text(json.dumps(info,indent=2))
if __name__=='__main__':
    check(sys.argv[2] in ('reference','replay'),'mode')
    capture(Path(sys.argv[1]).resolve(),sys.argv[2]=='reference')
