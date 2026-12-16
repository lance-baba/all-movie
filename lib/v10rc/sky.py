"""Isolated still-only adapter. No route to pilot, batch or release."""
import hashlib,json,os,subprocess as sp,sys,tempfile
from pathlib import Path
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
LAB=ROOT/'lab/sky-gate'
def need(ok,msg):
    if not ok:raise ValueError('HOLD sky: '+msg)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def digest(d):return hashlib.sha256(json.dumps(d,sort_keys=True).encode()).hexdigest()
def read(p):return json.loads(p.read_text())
def plan():
    rows=read(LAB/'plan.json')['scenes']
    need([r[0] for r in rows]==[1,2,3,4],'incomplete plan')
    return rows
def fingerprint():
    files=[LAB/'build',LAB/'plan.json',LAB/'main.cpp',Path(__file__),ROOT/'lib/v10/lock.json']
    for directory in [LAB,ROOT/'films/skyroad',ROOT/'lab/daylight',ROOT/'lib/v10/vendor']:
        files.extend(directory.rglob('*.h'))
    return digest({str(p.relative_to(ROOT)):sha(p) for p in files})
def calibrate(base):
    sp.run([sys.executable,'lib/v10/movie.py','check','lib/v10/trial.json','preview','--out',base],cwd=ROOT,check=True)
    return sha(base/'receipt.json')
def views(i,t):
    for name,w,s,side,mode in [('clay',512,4,0,'SKY_CLAY'),('left',512,4,-1,'SKY_CLAY'),
        ('right',512,4,1,'SKY_CLAY'),('side',640,4,1,''),('clear',640,4,0,'SKY_CLEAR'),
        ('on',640,4,0,''),('hero',1600,9,0,'')]:
        yield f'{i}-{name}.png',(i,w,s,t,side),mode
def render_set(exe,i,t):
    env={k:v for k,v in os.environ.items() if not k.startswith('SKY_')}
    env['OMP_NUM_THREADS']='4'

    raw=sp.check_output([exe,str(i),'640','4',str(t),'0','--set'],env=env)
    for name,args,mode in views(i,t):
        w=args[1]
        size=w*w*9//16*3
        need(len(raw)>=size,'truncated '+name)
        yield name,args,mode,Image.frombytes('RGB',(w,w*9//16),raw[:size])
        raw=raw[size:]
    need(not raw,'trailing bytes')
def capture(folder,base,replay=False):
    source=fingerprint()
    records={'source':source,'calibration':calibrate(base),'images':{}}
    if not replay:folder.mkdir(parents=True)
    else:check(folder)
    with tempfile.TemporaryDirectory() as tmp:
        sp.run(['bash',LAB/'build',tmp],check=True)
        for i,t,*_ in plan():
            for name,args,mode,im in render_set(Path(tmp)/'still',i,t):
                for key,pic in [(name,im)]+([(f'{i}-phone.png',im.resize((400,225),Image.Resampling.LANCZOS))] if 'hero' in name else []):
                    h=hashlib.sha256(pic.tobytes()).hexdigest()
                    records['images'][key]=[list(args),mode,h]
                    if not replay:pic.save(folder/key,compress_level=2)
                    print('replay' if replay else 'capture',key,h[:12],flush=True)
    need(fingerprint()==source,'sources changed during capture')
    if replay:
        expected=read(folder/'proof.json')
        for name,data in records['images'].items():
            need(expected['images'][name]==data,'replay mismatch '+name)
        need(records==expected,'calibration or source drift')
        (folder/'replay.json').write_text(json.dumps({'key':digest(records)}))
    else:(folder/'proof.json').write_text(json.dumps(records))
def check(folder):
    doc=read(folder/'proof.json')
    need(doc['source']==fingerprint(),'source drift')
    seen=set()
    for i,t,*_ in plan():
        for key,args,mode in [*views(i,t),(f'{i}-phone.png',(i,1600,9,t,0),'')]:
            w=400 if 'phone' in key else args[1]
            with Image.open(folder/key) as im:
                need(im.mode=='RGB' and im.size==(w,w*9//16),'resolution '+key)
                h=hashlib.sha256(im.tobytes()).hexdigest()
                need(doc['images'][key]==[list(args),mode,h] and h not in seen,'wrong or duplicated '+key)
                seen.add(h)
    need(len(seen)==len(doc['images']),'unexpected views')
    return digest(doc)
if __name__=='__main__':
    op,folder,base=sys.argv[1:]
    need(op in ('capture','replay'),'unknown operation')
    capture(Path(folder),Path(base).resolve(),op=='replay')
