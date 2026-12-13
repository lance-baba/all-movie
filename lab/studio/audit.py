"""Measure actual player outputs, without injecting any scene or material code."""
from shoot import *
from pathlib import Path
import hashlib
import numpy as np
from build import root
def sha(data):return hashlib.sha256(data).hexdigest()
def mae(a,b):return round(float(abs(a.astype(float)-b).mean()),5)
def run(b,road):
 name='roads' if road else 'rooms'
 page=load(b,road)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)[:120]))
 page.on('console',lambda m:errors.append(m.text[:160]) if m.type=='error' else None)
 base=out/'proof'
 base.mkdir(exist_ok=True)
 rows={}
 scenes=['garage','tunnel','bridge'] if road else ['depot','pump']
 toggles=['paint','glass','environment','wet','shadow','grade','legacy'] if road else ['detail','weathering','air','contact','gi','wet','shadows','grade','torch']
 for scene in scenes:
  row=rows[scene]={'frames':{},'switches':{}}
  def render(label,t=2.64,skip='',view='',**opt):
   im,stats=shot(page,scene,t,skip,view,**opt)
   pixels=np.array(im)
   assert im.size==(960,480) and not errors,(errors,im.size)
   record=dict(t=t,view=view,skip=skip,params=opt,sha256_rgb=sha(im.tobytes()),mean=round(float(pixels.mean()),3),clip=round(float(np.mean(np.min(pixels,axis=2)>250)),5),**stats)
   row['frames'][label]=record
   print(scene,label,record['mean'],record['clip'],flush=True)
   if label in ['main','close','reverse','rear','legacy','detail','air']:
    im.save(out/f'{scene}-{label}.webp',quality=95,method=4)
   if label in ['main','repeat',*toggles]:
    im.save(base/f'{scene}-{label}.png',compress_level=1)
   return pixels
  a=render('main')
  assert a.std()>8 and 10<a.mean()<195
  render('close',view='close')
  if road:render('rear',4.75)
  else:render('reverse',view='reverse')
  for mode in toggles:
   delta=render(mode,skip='' if scene=='depot' and mode=='torch' else mode,torch=scene=='depot' and mode=='torch')
   row['switches'][mode]=mae(a,delta)
  row['repeat']=mae(a,render('repeat'))
  row['movement']=mae(a,render('neighbor',2.72))
  assert row['repeat']<=.06 and row['movement']>.035
  print(scene,row['switches'],flush=True)
  assert min(row['switches'].values())>.0005
  for t in [0,6]:
   render('endpoint'+str(t),t)
  for r in row['frames'].values():
   assert r['clip']<.085 and r['patches']>0
  if road: assert abs(row['frames']['main']['angle']*row['frames']['main']['radius']-row['frames']['main']['z'])<1e-5
  (out/f'{scene}.json').write_text(json.dumps(row,indent=2))
 page.close()
 report=dict(browser=b.version,player=sha((out/f'{name}.html').read_bytes()),profile=sha((root/'profile.json').read_bytes()),scenes=rows)
 (out/f'{name}.json').write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':
 with sync_playwright() as pw:
  b=launch(pw)
  for road in [False,True]:
   run(b,road)
  b.close()
