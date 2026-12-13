"""Two independent executables, one pair of lighting fields, six shared camera definitions."""
from pathlib import Path
import os,hashlib,json,subprocess as sp,shutil,tempfile
root=Path.cwd()
d=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
wd=d/'5'
wd.mkdir(exist_ok=True)
lib=(root/'../../lib/cinema').resolve()
old=(root/'../basalt').resolve()
def sha(p):
 with open(p,'rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def run(*args,cwd=wd,**kw):
 sp.run(list(map(str,args)),cwd=cwd,check=True,**kw)
run('python',lib/'build.py',cwd=old)
(d/'lens').rename(d/'pinned')
run('python',lib/'build.py',cwd=root)
run('g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I'+str(lib),'-I'+str(root/'../daylight'),root/'baseline.cpp','-l:libembree4.so.4','-o',d/'previous')
files=['mesh.bin','volume.bin','volume.cfg','direction.bin']
pinned=json.loads((old/'review/render.json').read_text())['sets']['nave']
w,s=cfg['controlWidth'],cfg['controlStrata']
rec={}
# A verified cache can replace only the old light bake. No image input.
with tempfile.TemporaryDirectory(dir=d) as archive:
 a=Path(archive)
 if os.getenv('PREVIOUS_DIR'):
  src=Path(os.environ['PREVIOUS_DIR'])
  for key in files:
   assert sha(src/key)==pinned[key], key
   if key!='mesh.bin':shutil.copy(src/key,a/key)
 else:
  run(d/'pinned',5,cwd=a)
  run('node',lib/'bake.mjs',cwd=a)
  run(d/'pinned',5,0,144,0,0,cwd=a)
  for key in files:assert sha(a/key)==pinned[key],key
 # Use the exact original entry point for every pre-existing camera.
 for n in range(3):run(d/'pinned',5,w,s,'before'+str(n)+'.ppm',0,n,cwd=a)
 run(d/'previous',5,w,s,3,4,5,cwd=a)
 for j in range(6):
  k='before'+str(j)
  frame=k+'.ppm'
  rec[k]=sha(a/frame)
  shutil.move(a/frame,wd/frame)
 assert rec['before0']==pinned['on'] and rec['before1']==pinned['side']
 print('PASS reproduced earlier cameras and lighting',flush=True)
run(d/'lens',5)
run('node',lib/'bake.mjs')
run(d/'lens',5,0,cfg['directions'])
rec.update({key:sha(wd/key) for key in files})
shots={}
def add(k,c,f=0,size='control'):
 width=cfg[(size+'Width') if size else 'width']
 n=cfg[(size+'Strata') if size else 'strata']
 shots[k]=[width,n,c,f]
for j in range(6):add(['on','side','view2','view3','view4','view5'][j],j)
for k,f in {**cfg['switches'],**cfg['extra']}.items():add(k,0,f)
for i in range(3,6):
 add('flat'+str(i),i,cfg['overcast'])
 add('plain'+str(i),i,2)
 add('cut'+str(i),i,cfg['aperture'],'macro')
 add('soft'+str(i),i,cfg['aperture']+cfg['overcast'],'macro')
add('hero',0,0,'')
for j in (1,2):add('hd'+str(j),j,0,'alt')
queue=''.join(' '.join(map(str,settings))+' '+key+'.ppm\n' for key,settings in shots.items())
run(d/'lens',5,1,1,text=True,input=queue)
for k in shots:rec[k]=sha(wd/(k+'.ppm'))
audit={'tracer':sha(d/'tracer.h'),'letters':sha(d/'letters'),'sets':{'nave':rec},'queue':shots,
       'previousFields':{k:pinned[k] for k in files}}
Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
