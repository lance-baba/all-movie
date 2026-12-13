from build import build,out,profile
from playwright.sync_api import sync_playwright
import base64,io,sys
from PIL import Image
def launch(pw):
 return pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
def load(b,id,width=None):
 p=b.new_page(viewport={'width':1080,'height':860})
 p.context.set_offline(True)
 p.errors=[]
 def fail(e):
  p.errors.append(str(e)[:1200]);print(str(e)[:1200],flush=True)
 p.on('pageerror',fail);p.on('console',lambda m: fail(m.text) if m.type=='error' else print(m.text[:170],flush=True) if m.type=='warning' else None)
 p.add_init_script("window.captureOnly=true");p.evaluate("window.captureOnly=true")
 p.set_content(build(id,width))
 p.wait_for_function('!!window.draw',timeout=90000)
 return p
def shot(page,t=2.64,skip='',view='main',**opt):
 stats,png=page.evaluate('a=>[draw(...a),document.querySelector("canvas").toDataURL()]',[t,skip,dict(view=view,**opt)])
 assert not page.errors and stats['gl']==0,stats
 return Image.open(io.BytesIO(base64.b64decode(png.split(',')[1]))).convert('RGB'),stats
if __name__=='__main__':
 with sync_playwright() as pw:
  b=launch(pw)
  for name in sys.argv[1:] or profile['rooms']:
   p=load(b,name,640)
   for tag in ['main','close','reverse']:
    im,stats=shot(p,view=tag)
    print(name,tag,stats,flush=True)
    im.save(out/f'{name}-{tag}.jpg',quality=94)
   p.close()
  b.close()
