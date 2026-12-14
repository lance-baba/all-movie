"""Replay the misplaced-fastener bug outside the locked source. No images exported."""
import json,sys,subprocess as sp,shutil,hashlib,tempfile
from pathlib import Path
root=Path(__file__).resolve().parents[2]
study=root/'lab/ferry'
d=Path(sys.argv[1]).resolve()
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def observe(lens,sid):
    test=sp.run([str(lens),str(sid),'probe'],capture_output=True,text=True)
    if test.returncode==0:
        return dict(exit=0,**json.loads(test.stdout))
    return dict(exit=test.returncode)
def run():
    checks={}
    source=study/'vessel.h'
    key='y<.517f?.008f:y<1.36f?-.006f:-1.5075f'
    negative=source.read_text()
    assert negative.count(key)==1
    with tempfile.TemporaryDirectory() as tmp:
        out=Path(tmp)
        for p in [*study.glob('*.h'),study/'main.cpp']:
            shutil.copy(p,out/p.name)
        (out/'vessel.h').write_text(negative.replace(key,'.034f'))
        sp.run(['g++','-w','-O1','-std=c++17','-fopenmp','-ffast-math','-I'+str(d),'-I'+str(study),'-I'+str(root/'lib/cinema'),'-I'+str(root/'lab/daylight'),str(out/'main.cpp'),'-l:libembree4.so.4','-o',str(out/'negative')],check=True)
        for sid in (5,6):
            ok=observe(d/'lens',sid)
            fail=observe(out/'negative',sid)
            assert ok['exit']==0 and ok['checked_rivets']==168 and ok['maximum_seat_error_mm']<=1
            assert fail['exit'] in (20,21)
            checks[str(sid)]=dict(fixed=ok,regression=fail)
        return dict(vessel=sha(source), reverted=sha(out/'vessel.h'),lens=sha(d/'lens'),checks=checks)
if __name__=='__main__':
    print(json.dumps(run(),indent=2))
