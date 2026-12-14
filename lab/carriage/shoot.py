"""Run from lab/carriage. Use a fresh local scratch folder D."""
from pathlib import Path
import sys,subprocess as sp,hashlib,json,os
here=Path.cwd()
lib=(here/'../../lib/cinema').resolve()
def sha(p):
    with open(p,'rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def save(p,v):
    Path(p).write_text(json.dumps(v,indent=2)+'\n')
if len(sys.argv)<2 or sys.argv[1] not in ("lock","test","capture"):sys.exit("HOLD static study only")
if sys.argv[1]=="lock":
    files=[p for p in Path('.').iterdir() if p.suffix in ['.h','.py','.cpp','.inc'] or p.name in ('profile.json','WORKSHEET.md')]
    files+=list(sorted(Path('../../lib/v10rc').glob('*.h')))
    files+=list(sorted(Path('../../lib/v10rc/coach').glob('*.h')))
    files.extend(map(Path,['../understory/field.h','../understory/light.h','../../lib/v95/release.json']))
    save('lock.json',dict(engine='cinema-08-09',core=sha(lib/'core.json'),files={str(p):sha(p) for p in sorted(files)}))
def gate(stage):
    sp.run([sys.executable,here/'../../skills/cinematic/gate.py',here,stage],check=True)
gate('setup')
if sys.argv[1]=="lock":sys.exit()
if sys.argv[1]=="capture":
    cfg=json.loads(Path("profile.json").read_text())
    if cfg["width"]<1600 or cfg["strata"]<7:sys.exit("HOLD capture quality below study minimum")
d=Path(os.environ['D']).resolve()
d.mkdir(parents=True,exist_ok=False)
cfg=json.loads(Path('profile.json').read_text())
light=Path('../understory/light.h').read_text()
(d/'diffuse.inc').write_text(light[light.index('float lum('):light.index('void expose(')])
sp.run([sys.executable,lib/'build.py'],check=True,env=dict(os.environ,D=str(d)))
audit={'tracer':sha(d/'tracer.h'),'letters':sha(d/'letters'),'lens':sha(d/'lens'),'sets':{}}
test=sys.argv[1]=='test'
out=d if test else Path('review')
out.mkdir(exist_ok=test)
for name,i in cfg['sets'].items():
    if test and name not in sys.argv[2:]:continue
    wd=d/str(i)
    wd.mkdir()
    def run(*args):sp.run(list(map(str,args)),cwd=wd,check=True)
    run(d/'lens',i)
    run('node',lib/'bake.mjs')
    rec=audit['sets'][name]={k:sha(wd/k) for k in ['mesh.bin','volume.cfg','volume.bin']}
    print(name,rec,flush=True)
    if not test:
        rec['diagnostic']=json.loads(sp.check_output([d/'lens',str(i),'probe'],cwd=wd))
    extra={'air':16,'lamps':32,**({'rain':128} if i==2 else {})}
    for key,mask in {'hero':0,'side':0,'on':0,**cfg['switches'],**extra}.items():
        w,n=(cfg['width'],cfg['strata']) if key=='hero' else (cfg['controlWidth'],cfg['controlStrata'])
        image=wd/(key+'.ppm')
        if test:w,n=int(os.getenv('W',720)),int(os.getenv('S',3))
        run(d/'lens',i,w,n,image,mask,int(key=='side'))
        rec[key]=sha(image)
        if test:
            sp.run(['ffmpeg','-loglevel','error','-y','-i',image,out/(name+'.png')],check=True)
            break
    if not test:save('review/render.json',audit)
if not test:
    sp.run([sys.executable,'pack.py'],check=True)
    gate('stills')
