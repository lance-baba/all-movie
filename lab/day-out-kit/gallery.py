"""Each set of objects gets a separate light bake. Only move the camera within one set."""
from pathlib import Path
from PIL import Image
import hashlib,os,subprocess as sp,json
root=Path(__file__).resolve().parent
d=Path(os.environ['D']).resolve()
def sha(p):
 with p.open('rb') as fp:
  return hashlib.file_digest(fp,'sha256').hexdigest()
def capture(take,shots):
 stage=d/('3' if take==0 else 'state'+str(take))
 stage.mkdir(exist_ok=True)
 env=dict(os.environ,TAKE=str(take))
 def run(*args):sp.run([str(a) for a in args],cwd=stage,env=env,check=True)
 if take:
  run(d/'lens',3)
  run('node',root/'../../lib/cinema/bake.mjs')
 data={i:sha(stage/i) for i in ('mesh.bin','volume.bin','volume.cfg')}
 if not take:
  record=json.loads((root/'review/render.json').read_text())['sets']['outfit']
  assert all(record[k]==v for k,v in data.items())
 for name,i in shots:
  vertical=i in (4,5,6,9,12)
  width=720 if vertical else 1440
  print(take,name,i,width,flush=True)
  ppm=stage/(name+'.ppm')
  run(d/'lens',3,width,4 if i in (3,4,8) else 3,ppm,0,i)
  with Image.open(ppm) as book:
   assert book.size==(width,1280 if vertical else width//2)
   book.save(root/'views'/(name+'.jpg'),quality=94,subsampling=0,optimize=True)
   data[name]=[i,sha(ppm),book.width,book.height]
 return data
if __name__=='__main__':
 collection={'packed':capture(0,[('listen',4),('grass',7),('sealed',10),('bottle',9),('together',3)]),
             'open':capture(1,[('looking',4),('unpacked',10),('watch',3)]),
             'moved':capture(2,[('desk',6),('sofa',8)])}
 assert len({rec['mesh.bin'] for rec in collection.values()})==len(collection)
 (root/'review/angles.json').write_text(json.dumps(collection,indent=2)+'\n')
