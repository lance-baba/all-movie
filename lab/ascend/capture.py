"""Only new study sources are compiled into a temporary copy of the locked core."""
import hashlib,sys,subprocess as sp,tempfile,os,json,shutil
from pathlib import Path
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1];LAB=ROOT/'lab/heaven'
sys.path.insert(0,str(LAB))
import lighting
from review import check
FRAMES=(1,2,3,4)
OBJECTS=[(s,) for s in ['cottage','bamboo','jade','crane','hall']]
LABELS=('hero','clay','clay-left','clay-right','clear','air','side','mobile')
def signature():
 lighting.verify()
 return hashlib.sha256(b''.join((HERE/f).read_bytes() for f in ['main.in','sets.in','haze.in','capture.py'])).hexdigest()
def build(folder):
 folder.mkdir(parents=True,exist_ok=False)
 with tempfile.TemporaryDirectory() as tmp:
    top=Path(tmp)
    lab=top/'lab/heaven'
    lab.mkdir(parents=True)
    for name in ['lab/sky-gate','lab/daylight','films','lib']:(top/name).symlink_to(ROOT/name)
    for src in [LAB/'build',*LAB.glob('*.h')]:shutil.copy(src,lab/src.name)
    air=lab/'air.h'
    air.write_text(air.read_text().replace('    if(b>.001){',(HERE/'haze.in').read_text()+'\n    if(b>.001 && water>0){'))
    main=(LAB/'main.cpp').read_text().split('int main(')[0]
    (lab/'main.cpp').write_text(main+(HERE/'sets.in').read_text()+(HERE/'main.in').read_text())
    sp.run(['bash',lab/'build',folder],check=True,cwd=top)
 (folder/'stamp').write_text(signature())
def run(mode,folder):
 folder=folder.resolve()
 if mode in ('forms','replay'):build(folder)
 check((folder/'stamp').read_text()==signature(),'stale binary')
 env=dict(PATH=os.environ['PATH'],OMP_NUM_THREADS='4')
 if mode=='ref':env['HEAVEN_REFERENCE']='1'
 if mode=='forms':
    forms=folder.parent/'forms';forms.mkdir()
    for i,(name,) in enumerate(OBJECTS,1):
        buf=sp.check_output([folder/'heaven',str(i),'512','0'],env=env)
        Image.frombytes('RGB',(512,864),buf).save(forms/(name+'.png'))
    return
 rgb={}
 for f in FRAMES:
    w=640 if mode=='test' else 1600
    buf=sp.check_output([folder/'heaven',str(f),str(w),'1' if mode=='test' else '2'],env=env)
    if mode=='test':
        Image.frombytes('RGB',(w,360),buf).save(folder/f'{f}.jpg',quality=95);continue
    for label,width in zip(LABELS,[w]+[512]*6+[384]):
        size=(width,width*9//16)
        n=size[0]*size[1]*3;raw,buf=buf[:n],buf[n:]
        key=f'{f:03}-{label}'
        rgb[key]=hashlib.sha256(raw).hexdigest()
        Image.frombytes('RGB',size,raw).save(folder/(key+'.png'),compress_level=1)
    check(not buf,'extra bytes')
 if mode!='test':(folder/'report.json').write_text(json.dumps(dict(source=signature(),reference=mode=='ref',status='STILLS_ONLY',rgb=rgb)))
if __name__=='__main__':run(sys.argv[1],Path(sys.argv[2]))
