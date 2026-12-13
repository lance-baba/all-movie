import sys,io,base64,json,time
from build import out,build,profile
from playwright.sync_api import sync_playwright
from PIL import Image
def load(b,road=False,width=None):
 p=b.new_page(viewport={'width':1100,'height':830})
 p.context.set_offline(True)
 def log(m):
  if m.type=='error':print(m.text[:1700],flush=True)
 p.on('console',log)
 p.on('pageerror',lambda e:print(str(e)[:500],flush=True))
 p.set_content(build(road,width))
 p.wait_for_function('!!window.draw',timeout=30000)
 return p
def shot(p,scene,t=2.64,skip='',view='',**kw):
 stats,png=p.evaluate("""args=>[window.draw(...args),document.querySelector('canvas').toDataURL()]""",[scene,t,skip,dict(view=view,**kw)])
 assert not stats['gl'],stats
 im=Image.open(io.BytesIO(base64.b64decode(png.split(',')[1]))).convert('RGB')
 return im,stats
def launch(pw):
 return pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
if __name__=='__main__':
 with sync_playwright() as pw:
  b=launch(pw)
  road='road' in sys.argv
  p=load(b,road,640)
  for s in (['garage','bridge','tunnel'] if road else ['depot','pump']):
   for v in ['','close','rear' if road else 'reverse']:
    im,stats=shot(p,s,4.75 if v=='rear' else 2.64,view=v)
    print(s,v,stats,flush=True)
    im.save(out/f'{s}-{v}.jpg',quality=94)
  b.close()
