"""Extract 3D buffers from the bound V10 shot. No frames or photos are used as input."""
from pathlib import Path
import os,sys,json,subprocess as sp,time,gzip,shutil
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'environment'))
from motion_build import build,patch,validate,cache,repo,study,film,sha,check
base=here.parent/'environment'
def main(work,site):
    work.mkdir(exist_ok=True)
    site.mkdir(exist_ok=True)
    report=json.loads((base/'motion-report.json').read_text())
    hold=report['study'].copy()
    hold.pop('renderer')
    check(validate()==hold,'original study')
    tmp=work/'motion'
    if not tmp.exists():build(tmp)
    # assert embeds the absolute shoot.cpp path. Rebuild with the original
    # __FILE__ prefix and require the exact archived binary fingerprint.
    flags=['-std=c++17','-O3','-ffast-math','-fopenmp','-march=native','-w',*['-I'+str(p) for p in [tmp,cache,study,film,base,repo/'lib/cinema',repo/'lab/daylight',repo/'lib/v10/vendor']]]
    sp.run(['g++',*flags,'-fmacro-prefix-map='+str(tmp)+'=/tmp/wild-move/bin4',tmp/'shoot.cpp','-l:libembree4.so.4','-o',work/'matched'],check=True)
    check(sha(work/'matched')==report['study']['renderer'],'original compiler / motion')
    src=(tmp/'shoot.cpp').read_text()
    src=patch(src,'int main(', '#include "pack.h"\nint main(')
    src=patch(src,'  if(getenv("BRACKET")){','  exportFrame(i,q,argv[6]);continue;\n  if(getenv("BRACKET")){')
    (tmp/'send.cpp').write_text(src)
    sp.run(['g++','-std=c++17','-O3','-ffast-math','-fopenmp','-march=native','-w',*['-I'+str(p) for p in [tmp,cache,study,film,base,here,repo/'lib/cinema',repo/'lab/daylight',repo/'lib/v10/vendor']],tmp/'send.cpp','-l:libembree4.so.4','-o',site.parent/'export'],check=True)
    summary={}
    for i in (3,2,4):
        name=['alps','dunes','reef'][i-2]
        out=work/(name+'.raw')
        env=dict(os.environ,C17_FPS='12',C17_SPP='4',CROWNS=str(cache/'4/mesh.bin'),V10_START='0',V10_SPAN='1',V10_CLOCK='0',C17_CHECK=',')
        t=time.monotonic()
        sp.run([site.parent/'export',str(i),'1088','0','60','0',out],check=True,cwd=cache/str(i),env=env)
        baked=time.monotonic()
        dst=site/(name+'.dat')
        with out.open('rb') as inp,dst.open('wb') as f,gzip.GzipFile(filename='',fileobj=f,mode='wb',mtime=0,compresslevel=5) as zipout:
            shutil.copyfileobj(inp,zipout)
        summary[name]=dict(bake_s=round(baked-t,3),compress_s=round(time.monotonic()-baked,3),bytes=dst.stat().st_size,unpacked=out.stat().st_size,sha256=sha(dst))
        print(name,summary[name],flush=True)
        (site/'assets.json').write_text(json.dumps(summary,indent=2)+'\n')
if __name__=='__main__':main(*[Path(p).resolve() for p in sys.argv[1:]])
