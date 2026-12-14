"""Compile the exact motion binary, then test only its mesh export."""
from pathlib import Path
import sys,os,subprocess as sp,hashlib,json,tempfile
sys.path.insert(0,str(Path.cwd()))
from shared import prepare,mesh_inputs
d=Path(os.environ['D']).resolve()
prepare(d)
data=mesh_inputs(d)
sp.run(['g++','-Wno-narrowing','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight','main.cpp','-l:libembree4.so.4','-o',d/'motion-test'],check=True)
fd=os.memfd_create('test_export',flags=0)
data['pass_fds']=data.get('pass_fds',())+(fd,)
with tempfile.TemporaryDirectory(dir=d) as tmp:
 p=Path(tmp)/'mesh.bin'
 p.symlink_to('/proc/self/fd/'+str(fd))
 sp.run([d/'motion-test','--geometry'],cwd=tmp,check=True,**data)
 with p.open('rb') as f:h=hashlib.file_digest(f,'sha256').hexdigest()
assert h==json.loads(Path('../sunbreak/review/render.json').read_text())['sets']['headland']['mesh.bin']
print('PASS motion driver opaque export',h)
Path('review/geometry.json').write_text(json.dumps({'lock':hashlib.sha256(Path('lock.json').read_bytes()).hexdigest(),'opaque_export':h,'excluded':['glass','leaves','water'],'film_frames':0},indent=2)+'\n')
