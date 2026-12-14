"""Shoot one of the two sun-path studies. Run from the set directory."""
import hashlib,json,os,subprocess as sp,sys,tempfile
from pathlib import Path
cfg=json.loads(Path('profile.json').read_text())
name,idx=next(iter(cfg['sets'].items()))
sea=idx==7
out=Path(os.environ['D']).resolve()
folder=out/str(idx)
parent=Path('../headland' if sea else '../understory')
lib=Path('../../lib/cinema').resolve()
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def compile_scene():
 sp.run(['python','../../skills/cinematic/gate.py','.','setup'],check=True)
 folder.mkdir(parents=True,exist_ok=True)
 sp.run(['python',lib/'build.py'],check=True)
 original=json.loads((parent/'review/render.json').read_text())
 for k in (['grid.h','dolly.inc','diffuse.inc'] if sea else [])+['letters','tracer.h']:
  if sha(out/k)!=original['tracer' if k=='tracer.h' else k]:raise ValueError('build mismatch '+k)
def prepare():
 def run(*args,**kw):sp.run(list(map(str,args)),cwd=folder,check=True,**kw)
 args=[out/'lens'] if sea else [out/'lens',5]
 if os.getenv('PINNED'):
  # Source lighting may be reused only if the new executable exports the
  # identical mesh and all four original input digests still match.
  ref=json.loads((parent/'review/render.json').read_text())['sets'][name]
  for k in ['mesh.bin','volume.bin','direction.bin','volume.cfg']:
   if sha(folder/k)!=ref[k]:raise ValueError(k)
  with tempfile.TemporaryDirectory(dir=out) as t:
   fifo=Path(t)/'mesh.bin'
   os.mkfifo(fifo)
   with sp.Popen(list(map(str,args)),cwd=t) as p:
    assert sha(fifo)==ref['mesh.bin']
   assert p.returncode==0 and sha(Path(t)/'volume.cfg')==ref['volume.cfg']
  digest=ref['mesh.bin']
 else:
  if any((folder/f).is_symlink() for f in ['mesh.bin','volume.cfg','direction.bin','volume.bin']):raise ValueError('use a fresh directory')
  # Optional RAM-backed export. Both processes reopen the same descriptor.
  ram=bool(os.getenv('MESH_RAM'))
  mesh=folder/'mesh.bin'
  if ram:
   fd=os.memfd_create('set',flags=0)
   mesh.symlink_to('/proc/self/fd/'+str(fd))
  try:
   env={'pass_fds':(fd,)} if ram else {}
   run(*args,**env)
   digest=sha(mesh)
   run('node',lib/'bake.mjs',**env)
  finally:
   if ram:mesh.unlink();os.close(fd)
  run(*args,0,cfg['directions'])
 rec={k:sha(folder/k) for k in ('volume.bin','direction.bin','volume.cfg')}
 rec.update({'mesh.bin':digest,'executable':sha(out/'lens'),'lock':sha(Path('lock.json'))})
 (out/'bake.json').write_text(json.dumps(rec,indent=2)+'\n')
def take(jobs):
 args=[out/'lens',1] if sea else [out/'lens',5,1,1]
 text=''.join(' '.join(map(str,fields))+' '+k+'.ppm\n' for k,fields in jobs.items())
 sp.run(list(map(str,args)),input=text,text=True,cwd=folder,check=True)
 (out/'jobs.json').write_text(json.dumps(jobs,indent=2)+'\n')
if __name__=='__main__':
 compile_scene()
 if sys.argv[1] in ('stills','bake'):prepare()
 if sys.argv[1]=='stills':take(json.loads(Path('jobs.json').read_text()))
