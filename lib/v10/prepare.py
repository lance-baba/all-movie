"""Cold builds from a tracked source tree. No home-directory or previous render input."""
from pathlib import Path
import ctypes, hashlib, json, os, shutil, subprocess as sp, sys, time
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
LAB=ROOT/'lab'
LIB=ROOT/'lib/cinema'
def need(ok,msg):
    if not ok:raise ValueError(msg)
def read(path):return json.loads(path.read_text())
def write(path,data):
    path.write_text(json.dumps(data,ensure_ascii=False,indent=2,allow_nan=False)+'\n')
def sha(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def run(args,cwd=ROOT,**kw):
    sp.run(args,cwd=cwd,check=True,**kw)
def env():
    e=dict(os.environ,OMP_NUM_THREADS='4',OPENBLAS_NUM_THREADS='1',PYTHONDONTWRITEBYTECODE='1',
           CPLUS_INCLUDE_PATH=str(HERE/'vendor'))
    for key in ('CPATH','C_INCLUDE_PATH','D','G','DIRECT','METER','HYBRID','GRID49','C17_FPS','C17_SPP','C17_CHECK','C17_METERS'):
        e.pop(key,None)
    return e
def python(script,*args,wd=ROOT,**extra):
    run([sys.executable,script,*args],wd,env=dict(env(),**extra))
def doctor():
    need(sys.version_info>=(3,11) and not sys.flags.optimize,'Use Python >=3.11 without -O')
    for app in ('g++','node','patch','ffmpeg','ffprobe'):
        need(shutil.which(app),'missing '+app)
    import numpy,PIL
    ctypes.CDLL('libembree4.so.4')
    for name in ['Sans','Serif']:
        need(Path('/usr/share/fonts/opentype/noto/Noto'+name+'CJK-Bold.ttc').is_file(),'install fonts-noto-cjk')
    need('libx264' in sp.check_output(['ffmpeg','-v','error','-encoders'],text=True),'libx264')
    need(all((ROOT/f).is_file() for f in ['lab/summit/main.cpp','lab/ignition/main.cpp','lib/c17/dual.py']),'need complete repository')
    run(['g++','-std=c++17','-fsyntax-only','-x','c++','-'],input=b'#include <embree4/rtcore.h>\n',env=env())
    python('lib/v95/movie.py','verify')
    python('lib/v10rc/regression.py')
    for scene,stage in [('summit','art'),('qingling','plan'),('carriage','art'),('ignition','plan')]:
        python('skills/cinematic/gate.py','lab/'+scene,stage)
    print('PASS V10 preflight',sys.version.split()[0],PIL.__version__,numpy.__version__,flush=True)

def station(root):
    static=root/'summit'
    q=root/'motion'
    python(LIB/'build.py',wd=LAB/'summit',D=str(static))
    mesh=static/'6'
    mesh.mkdir()
    run([static/'lens','6'],mesh,env=env())
    run(['node',LIB/'bake.mjs'],mesh,env=env())
    run([static/'lens','6','0','144'],mesh,env=env())
    for command in ['shoot.py','enamel.py']:
        python(command,'build',wd=LAB/'qingling',G=str(static),D=str(q))
    python(ROOT/'lib/c17/station/build.py',q,root/'station')
    need(sha(root/'station/binding.json')==sha(ROOT/'lib/c17/station/binding.json'),'station fingerprint mismatch, do not change the reference')
def vehicles(root):
    d=root/'carriage'
    d.mkdir()
    s=(LAB/'understory/light.h').read_text()
    (d/'diffuse.inc').write_text(s[s.index('float lum('):s.index('void expose(')])
    python(LIB/'build.py',wd=LAB/'carriage',D=str(d))
    gold=read(LAB/'carriage/review/render.json')
    for k in ['letters','lens']:
        need(sha(d/k)==gold[k],'static '+k)
    m=root/'drive'
    m.mkdir()
    for f in ('letters','diffuse.inc','tracer.h'):shutil.copyfile(d/f,m/f)
    python('build.py',m,wd=LAB/'ignition')
    lock=read(ROOT/'films/three-horns/review/build.json')
    for scene,i,cam in [('harbor',2,0),('court',3,4)]:
        still=d/str(i)
        still.mkdir()
        run([d/'lens',str(i)],still,env=env())
        run(['node',LIB/'bake.mjs'],still,env=env())
        for name in ['mesh.bin','volume.cfg','volume.bin']:
            need(sha(still/name)==gold['sets'][scene][name],scene+' '+name)
        motion=m/str(i)
        motion.mkdir()
        run([m/'run',str(cam),'baseline'],motion,env=env())
        for f in ('mesh.bin','volume.cfg'):need(sha(still/f)==sha(motion/f),'moving geometry drift')
        run([m/'run',str(cam),'empty'],motion,env=env())
        run(['node',LIB/'bake.mjs'],motion,env=env())
        need(sha(motion/'volume.bin')==lock[str(i)+'/volume.bin'],'moving volume drift')
def cold(root):
    need(not root.exists(),'use a new output folder')
    root.mkdir(parents=True)
    need(shutil.disk_usage(root).free>900*1024**2,'need 900 MiB free for a cold build')
    times={}
    for step in (doctor,station,vehicles):
        start=time.monotonic()
        step() if step==doctor else step(root)
        times[step.__name__]=round(time.monotonic()-start,3)
        print('PASS',step.__name__,times[step.__name__],flush=True)
    write(root/'times.json',times)
if __name__=='__main__':cold(Path(sys.argv[1]).resolve())
