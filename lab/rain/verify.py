from pack import out
import io,base64,json
from PIL import Image
import numpy as np
from playwright.sync_api import sync_playwright
errors=[]
from contact import check
report={"tire_gap_mm":check()}
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
 p=b.new_page(viewport={'width':1020,'height':810})
 p.on('console',lambda e:errors.append(e.text[:300]) if e.type=='error' else None)
 p.on('pageerror',lambda e:errors.append(str(e)[:300]))
 p.context.set_offline(True)
 p.set_content((out/'index.html').read_text())
 try:
  p.wait_for_function('!!window.draw',timeout=30000)
  p.screenshot(path=str(out/'page.jpg'))
  def shot(scene,t,mode=''):
   metrics,uri=p.evaluate("""args=>{
    const metrics=draw(...args)
    return [metrics,document.querySelector('canvas').toDataURL()]
   }""",[scene,t,mode])
   im=Image.open(io.BytesIO(base64.b64decode(uri.split(',')[1]))).convert('RGB')
   assert abs(metrics['angle']*metrics['radius']-metrics['z'])<1e-6
   assert metrics['speed']>0 and abs(metrics['radius']-.384)<.0002
   im.save(out/f'{scene}-{t}-{mode}.jpg',quality=94)
   return np.asarray(im,dtype=float)
  def difference(a,b):return round(float(abs(a-b).mean()),4)
  for scene in ['tunnel','bridge']:
   frames={}
   for t in [0,1,2,2.64,2.68,3.2,3.25,3.74,4,4.75,5.25,6]:
    x=frames[t]=shot(scene,t)
    assert x.std()>10 and (x>251).mean()<.08 and x.mean()>10
    print(scene,t,round(x.mean(),1),flush=True)
   if scene=='tunnel':back=frames[2.64]
   scores={}
   for mode in ['rain','wet','coat','grade']:
    scores[mode]=[difference(frames[t],shot(scene,t,mode)) for t in [2.64,4.75]]
   report[scene]=dict(ablation_MAE=scores,motion_MAE=difference(frames[2.64],frames[2.68]))
   print(report[scene],flush=True)
   assert all(min(v)>.001 for v in scores.values())
   assert report[scene]['motion_MAE']>1
  report['replay_MAE']=difference(back,shot('tunnel',2.64))
  assert report['replay_MAE']<.05
  p.click('[data-scene="bridge"]');p.click('[data-skip="wet"]')
  p.click('#play');p.wait_for_function('Number(document.querySelector("input").value)>.05 && Number(document.querySelector("input").value)!=2.64')
  p.click('#play')
  assert not errors
  (out/'report.json').write_text(json.dumps(report,indent=2))
 finally:
  print(errors,flush=True)
  b.close()
