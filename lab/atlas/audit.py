"""Acquire evidence from each shipped document, at its native desktop resolution."""
from shoot import *
from pathlib import Path
import hashlib,json
import numpy as np
def digest(x):return hashlib.sha256(x).hexdigest()
def mae(x,y):return round(float(np.abs(x.astype(float)-y).mean()),6)
def acquire(b,id):
 p=load(b,id)
 folder=out/'proof';folder.mkdir(exist_ok=True)
 runs={};images={}
 def save(key,t=2.64,skip='',view='main',**opt):
  im,stats=shot(p,t,skip,view,**opt)
  assert im.size==(960,480)
  path=folder/f'{id}-{key}.png'
  im.save(path,compress_level=1)
  a=np.asarray(im);images[key]=a
  runs[key]=dict(time=t,skip=skip,view=view,opts=opt,sha256=digest(path.read_bytes()),stats=stats,mean=round(float(a.mean()),4),clip=round(float((a.min(2)>250).mean()),6))
  (out/f'{id}-progress.json').write_text(json.dumps(runs,indent=2))
  print(id,key,runs[key]['mean'],stats.get('probe'),flush=True)
  if key in ['main','close','reverse','aging','gi','air','wet','props']:
   im.save(out/f'{id}-{key}.webp',quality=96,method=4)
 for key,skip,dark in [('off','gi',False),('on','',False),('again','',False),('dark','',True),('darkOff','gi',True)]:
  save('card-'+key,skip=skip,dark=dark,meter=True)
 save('main');save('close',view='close');save('reverse',view='reverse')
 for mode in ['aging','props','gi','air','wet','bevel','contact','particles','dof','detail','shadows','grade','reflection','waterMotion','torch']:
  view='close' if mode in ['aging','bevel'] else 'main'
  if mode=='torch' and id!='works':save(mode,torch=True)
  else:save(mode,skip=mode,view=view)
 save('repeat');save('start',0);save('end',6);save('next',2.72)
 p.close()
 result={'player':digest((out/f'{id}.html').read_bytes()),'browser':b.version,'runs':runs}
 (out/f'{id}.json').write_text(json.dumps(result,indent=2)+'\n')
 print(id,'results',{k:mae(images[k],images[v['view']]) for k,v in runs.items() if k not in ['main','close','reverse'] and not k.startswith('card')},flush=True)
if __name__=='__main__':
 with sync_playwright() as pw:
  b=launch(pw)
  for scene in sys.argv[1:] or profile['rooms']:acquire(b,scene)
  b.close()
