"""Mobile layout smoke test, then render a small cross-set contact reel."""
from pack import out
from playwright.sync_api import sync_playwright
from PIL import Image
import base64,io
html=(out/'index.html').read_text()
errors=[]
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True)
 page.context.set_offline(True)
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.on('console',lambda e:errors.append(e.text[:300]) if e.type=='error' else None)
 page.set_content(html)
 page.wait_for_function('!!window.draw')
 page.screenshot(path=str(out/'mobile.jpg'))
 assert page.evaluate('document.body.scrollWidth<=390')
 for key,value in [('view','ledge'),('skip','dark'),('skip','gi'),('scene','bridge'),('view','shadow'),('skip','shadow'),('scene','tunnel'),('view','')]:
  button=page.locator(f'[data-{key}="{value}"]')
  button.tap()
  assert button.get_attribute('aria-pressed')=='true'
 page.tap('#play')
 page.wait_for_function('document.querySelector("input").value > 0.1 && document.querySelector("input").value!=2.64')
 page.tap('#play')
 print('UI smoke',errors,flush=True)
 assert not errors
 page.close()
 p=b.new_page()
 p.context.set_offline(True)
 p.set_content(html.replace('innerWidth<650?768:960','480'))
 p.wait_for_function('!!window.draw')
 frames=[]
 for scene,start in [('garage',1.2),('tunnel',2.2),('bridge',4.)]:
  for i in range(20):
   gl,url=p.evaluate('([s,t])=>[draw(s,t).gl,document.querySelector("canvas").toDataURL()]',[scene,start+i/10])
   assert gl==0
   frame=Image.open(io.BytesIO(base64.b64decode(url.split(',')[1]))).convert('RGB')
   assert frame.size==(480,240)
   frames.append(frame)
  print(scene,len(frames),flush=True)
 frames[0].save(out/'motion.webp',append_images=frames[1:],save_all=True,loop=0,duration=100,quality=82)
 b.close()
