"""Render five physical arrangements. Repeat camera IDs for locked comparisons."""
from pathlib import Path
from PIL import Image
import hashlib,os,subprocess as sp,json
root=Path(__file__).resolve().parent
d=Path(os.environ['D']).resolve()
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
shots={
 0:[('lunch',2),('vertical',4),('overhead',5),('top',9),('low',12),('reverse',7),('wide',11),('edge',10),('orange',13),('sandwich',17),('roll',18),('reach',8)],
 1:[('lawn',0)],
 2:[('rug',0),('space',2)],
 3:[('arrive',0),('packed',2),('bag',6)],
 4:[('closed',2)]}
def capture(take):
 stage=d/('2' if take==0 else 'state'+str(take))
 stage.mkdir(exist_ok=True)
 env=dict(os.environ,TAKE=str(take))
 def run(*args,**kw):sp.run([str(a) for a in args],cwd=stage,env=env,check=True,**kw)
 if take:
  run(d/'lens',2)
  run('node',root/'../../lib/cinema/bake.mjs')
 with (root/'review/clearance.txt').open('a' if take else 'w') as output:
  run(d/'lens',2,0,0,'_',0,99,stdout=output)
 data={i:sha(stage/i) for i in ('mesh.bin','volume.bin','volume.cfg')}
 if not take:
  record=json.loads((root/'review/render.json').read_text())['sets']['picnic']
  assert all(record[k]==v for k,v in data.items())
 for name,i in shots[take]:
  vertical=i in (4,5,6,9,12)
  width=720 if vertical else 1440 if i in (0,11) else 1280
  n=4 if i not in (3,6,10,13,17,18) else 5
  print(take,name,i,width,flush=True)
  ppm=stage/(name+'.ppm')
  run(d/'lens',2,width,n,ppm,0,i)
  with Image.open(ppm) as book:
   assert book.size==(width,1280 if vertical else width//2)
   book.save(root/'views'/(name+'.jpg'),quality=95,subsampling=0,optimize=True)
   data[name]=[i,sha(ppm),book.width,book.height,n]
 return data
if __name__=='__main__':
 collection={str(k):capture(k) for k in shots}
 assert len({rec['mesh.bin'] for rec in collection.values()})==len(collection)
 (root/'review/angles.json').write_text(json.dumps(collection,indent=2)+'\n')
