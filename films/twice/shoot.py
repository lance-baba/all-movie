"""From films/twice. One executable exports its geometry, renders controls and makes the shots."""
from pathlib import Path
import subprocess as sp,os,sys,hashlib,json,time
here=Path.cwd()
lib=here.parents[1]/'lib'
study=here.parents[1]/'lab/twice'
D=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
def sha(p):
 with open(p,'rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def save(p,obj):Path(p).write_text(json.dumps(obj,ensure_ascii=False,indent=2)+'\n')
def run(*cmd,**kw):sp.run(list(map(str,cmd)),check=True,**kw)
def movie(*args):run(sys.executable,lib/'v95/movie.py',*args)
def prepare():
 D.mkdir(exist_ok=True)
 text=(study/'../understory/light.h').read_text()
 (D/'diffuse.inc').write_text(text[text.index('float lum('):text.index('void expose(')])
 base=D/'base';base.mkdir(exist_ok=True)
 (base/'diffuse.inc').write_bytes((D/'diffuse.inc').read_bytes())
 run(sys.executable,lib/'cinema/build.py',cwd=study,env=dict(os.environ,D=str(base)))
 for name in ['street','gap']:
  folder=base/name;folder.mkdir(exist_ok=True)
  run(base/'lens',cfg['sets'][name],cwd=folder)
  assert sha(folder/'mesh.bin')==json.loads((study/'review/render.json').read_text())['sets'][name]['mesh.bin']
 run(sys.executable,lib/'cinema/build.py')
 with open(D/'beats','w') as f:run('node','beats.mjs',stdout=f)
 for name,i in cfg['sets'].items():
  folder=D/name;folder.mkdir(exist_ok=True)
  run(D/'lens',i,cwd=folder)
  run('node',lib/'cinema/bake.mjs',cwd=folder)
  ref=json.loads((study/'review/render.json').read_text())['sets'][name]
  for k in ['mesh.bin','volume.bin','volume.cfg']:
   print(name,k,sha(folder/k),ref[k]==sha(folder/k),flush=True)
 movie('match',here,D)
def cut(i,w,s,tag,lo=None,hi=None):
 start,end=cfg['cuts'][i]
 if lo!=None:start=lo
 if hi!=None:end=hi
 name=['cup','street','street','gap','gap','gap','gap','cup','gap','cup','cup','gap'][i]
 t=time.time()
 path=D/f'{tag}{i}.mp4'
 cmd=[D/'lens',str(cfg['sets'][name]),str(i),str(w),str(s),str(start),str(end),str(0)]
 with sp.Popen(cmd,cwd=D/name,stdout=sp.PIPE) as proc:
  run('ffmpeg','-nostdin','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}','-r',24,'-i','-','-vf','scale=out_color_matrix=bt709:flags=full_chroma_int+accurate_rnd,format=yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-c:v','libx264','-crf',15,'-threads',2,'-preset','veryfast','-movflags','+faststart',path,stdin=proc.stdout)
  assert proc.wait()==0
 print(tag,i,end-start+1,round(time.time()-t,1),flush=True)
if __name__=='__main__':
 mode=sys.argv[1]
 if mode=='lock':
  files=[p for p in Path('.').iterdir() if p.suffix in ('.cpp','.h','.py','.mjs','.inc') or p.name in ('profile.json','WORKSHEET.md')]
  files+=list(map(Path,['../understory/field.h','../understory/light.h','../../lab/fogbell/geometry.h','../../lib/actions/motion.mjs','../../lab/twice/main.cpp','../../lab/twice/lock.json','../../lab/twice/review/approval.json']))
  save('lock.json',dict(engine=cfg['engine'],workflow=cfg['workflow'],release=sha(lib/'v95/release.json'),core=sha(lib/'cinema/core.json'),proof=sha(study/'review/proof.json'),files={str(p):sha(p) for p in sorted(files)}))
 movie('check',here,'plan')
 if mode=='build':prepare()
 if mode in ('test','rough','final','frame'):
  assert Path('review/geometry.json').is_file()
  for index in sys.argv[2:]:
   i=int(index)
   if mode=='test':cut(i,720,3,'test')
   if mode=='rough':cut(i,640,3,'rough')
   if mode=='frame':cut(i,608,2,'frame',hi=cfg['cuts'][i][0])
   if mode=='final':cut(i,cfg['width'],7 if i in (0,1,5,10,11) else 5,'take')
