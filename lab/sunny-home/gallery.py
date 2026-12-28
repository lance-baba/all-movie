"""Re-bake only independent geometry states. Keep selected angles plus raw hashes."""
from pathlib import Path
from PIL import Image
import hashlib,os,subprocess as sp,json
root=Path(__file__).resolve().parent
d=Path(os.environ['D']).resolve()
def sha(p):
 with p.open('rb') as fp:
  return hashlib.file_digest(fp,'sha256').hexdigest()
def capture(folder,shots,extra=False):
 stage=d/folder
 stage.mkdir(exist_ok=True)
 env=os.environ.copy()
 env.pop('EXTRA',None)
 if extra:env['EXTRA']='1'
 def run(*args):sp.run([str(a) for a in args],cwd=stage,env=env,check=True)
 if folder!='3':
  run(d/'lens',3,0,0,'_',0,shots[0][1])
  run('node',root/'../../lib/cinema/bake.mjs')
 data={i:sha(stage/i) for i in ('mesh.bin','volume.bin','volume.cfg')}
 for name,i in shots:
  width=1536 if i==15 else 720 if i in [12,14,16,18] else 1440
  print(folder,name,i,width,flush=True)
  ppm=stage/(name+'.ppm')
  run(d/'lens',3,width,3,ppm,0,i)
  with Image.open(ppm) as book:
   assert book.width==width
   book.save(root/'views'/(name+'.jpg'),quality=94,subsampling=0,optimize=True)
   data[name]=[i,sha(ppm),book.width,book.height]
 return data
if __name__=='__main__':
 paths=sp.check_output([d/'lens','3','0','0','_','0','99'],text=True)
 (root/'review/clearance.txt').write_text(paths)
 collection={'map':capture('roof',[('map',15)]),
             'stacked':capture('more',[('after',14)],True),
             'daily':capture('3',[(name,int(i)) for i,name in [
             (14,'before'),(3,'living'),(8,'bed'),(6,'laundry'),(7,'bath'),(24,'entry'),
             (2,'stove'),(9,'desk'),(22,'cat'),(21,'pass'),(25,'return'),(19,'reverse'),
             (13,'hall'),(12,'wash'),(16,'basin'),(18,'couch'),(26,'table'),(5,'door')]])}
 (root/'review/angles.json').write_text(json.dumps(collection,indent=2))
