"""Use a byte-verified export of the previous still to isolate the weather change."""
import hashlib,json,os,subprocess as sp,sys,tempfile
from pathlib import Path
from shared import mesh_inputs
out=Path(os.environ['D']).resolve()
old=Path(os.environ['BASE']).resolve()
lib=Path('../../lib/cinema').resolve()
ref=Path('../sunbreak')
def sha(file):
 with file.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def read(p):return json.loads(p.read_text())
def check(p,h):
 if sha(p)!=h:raise RuntimeError('different input '+str(p))
def run():
 sp.run(['python','../../skills/cinematic/gate.py','.','setup'],check=True)
 sp.run(['python',lib/'build.py'],check=True)
 refshot=read(ref/'review/render.json')
 source=refshot['sets']['headland']
 check(ref/'lock.json',source['lock'])
 for f in ('letters','grid.h','dolly.inc','diffuse.inc','tracer.h'):
  check(out/f,refshot['tracer' if f=='tracer.h' else f])
 root=out/'7'
 root.mkdir(exist_ok=True)
 for f in ('direction.bin','volume.bin','volume.cfg'):
  check(old/'7'/f,source[f])
  if not (root/f).exists():(root/f).symlink_to(old/'7'/f)
  check(root/f,source[f])
 if not (old/'7/mesh.bin').exists():check(old/'lens',source['executable'])
 data=mesh_inputs(old)
 # Validate the actual driver, including the triangle order and colours.
 with tempfile.TemporaryDirectory(dir=out) as t:
  fd=os.memfd_create('reexport',flags=0)
  try:
   p=Path(t)/'mesh.bin'
   p.symlink_to('/proc/self/fd/'+str(fd))
   kw={**data,'pass_fds':data.get('pass_fds',())+(fd,)}
   sp.run([out/'lens'],cwd=t,check=True,**kw)
   check(p,source['mesh.bin'])
   check(Path(t)/'volume.cfg',source['volume.cfg'])
  finally:os.close(fd)
 rec={k:source[k] for k in ('volume.bin','mesh.bin','volume.cfg','direction.bin')}
 rec.update(lock=sha(Path('lock.json')),executable=sha(out/'lens'))
 (out/'bake.json').write_text(json.dumps(rec,indent=2)+'\n')
 print('PASS pinned geometry and lighting',flush=True)
 jobs=read(Path('jobs.json'))
 cmd=''.join(' '.join(map(str,v))+' '+k+'.ppm\n' for k,v in jobs.items())
 sp.run([out/'lens','1'],cwd=root,check=True,input=cmd,text=True,**data)
 (out/'jobs.json').write_text(json.dumps(jobs,indent=2)+'\n')
if __name__=='__main__':run()
