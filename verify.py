import argparse,io,base64,json
from PIL import Image
import numpy as np
from playwright.sync_api import sync_playwright
from build import build,root,out,digest
parser=argparse.ArgumentParser()
parser.add_argument('--draft',action='store_true')
a=parser.parse_args()
page=build(a.draft)
errors=[]
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
 p=b.new_page(viewport={'width':1100,'height':740})
 p.on('pageerror',lambda e:errors.append(str(e)[:350]))
 p.on('console',lambda e:errors.append(e.text[:450]) if e.type=='error' else None)
 p.context.set_offline(True)
 p.set_content(page.read_text())
 try:
  p.wait_for_function('!!window.cue',timeout=12000)
  def frame(id,t):
   s=p.evaluate('([id,t])=>{cue(id,t);return document.querySelector("canvas").toDataURL()}',[id,t])
   im=Image.open(io.BytesIO(base64.b64decode(s.split(',')[1]))).convert('RGB')
   if np.std(im)<8:raise RuntimeError('Blank image')
   return im
  frames={}
  for name in ['return','watch']:
   for t in [0,3,6]:
    key=f'{name}-{t}.png'
    im=frame(name,t)
    frames[key]=im
    im.save(out/key)
    print(key,'mean',round(np.mean(im),2),flush=True)
  def diff(a,b):return np.abs(np.asarray(a,dtype=float)-np.asarray(b,dtype=float))
  replay=diff(frame('return',3),frames['return-3.png'])
  print('A/B/A pixel MAE',replay.mean(),'max',replay.max(),flush=True)
  if replay.mean()>.05:raise RuntimeError('scene state leaked')
  if not a.draft:
   for key,im in frames.items():
    d=diff(im,Image.open(root/'reference'/key))
    if d.mean()>1.5 or (d>18).mean()>.012:raise RuntimeError('Review changed frame '+key)
  p.click('#play');p.wait_for_function('Number(document.querySelector("input").value)>3.15')
  p.click('#play')
  p.screenshot(path=str(out/'page.jpg'))
 finally:
  print('browser errors',errors,flush=True)
  b.close()
 if errors:raise RuntimeError(errors)
