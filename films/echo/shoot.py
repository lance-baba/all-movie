from build import root,out,build
from playwright.sync_api import sync_playwright
from pathlib import Path
import sys,json,base64,io,time
from PIL import Image
shots=json.loads((root/'timeline.json').read_text())
def browser(pw):
 return pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
def page(b):
 p=b.new_page(viewport={'width':1024,'height':640})
 p.set_default_timeout(150000)
 p.route('https://echo.test/**',lambda q:q.fulfill(path=out/(q.request.url.split('/')[-1].split('?')[0] or 'index.html')))
 p.on('pageerror',lambda e:print('ERROR',e,flush=True))
 p.on('console',lambda m:print(m.text[:1800],flush=True) if m.type=='error' else None)
 p.goto('https://echo.test/index.html?capture=1')
 p.wait_for_function('typeof window.start==="function"')
 return p
def snap(p,t):
 a,data=p.evaluate('t=>[film.draw(t),document.querySelector("canvas").toDataURL()]',t)
 assert not a['stats']['gl'],a
 return Image.open(io.BytesIO(base64.b64decode(data.split(',')[1]))).convert('RGB'),a
def run(width,numbers):
 fn=out.parent/('echo-'+str(width));fn.mkdir(exist_ok=True)
 with sync_playwright() as pw:
  b=browser(pw);p=page(b)
  p.evaluate('async w=>window.film=await start(document.querySelector("canvas"),w,w<800)',width)
  for x in numbers:
   i=int(x)-1;c=shots[i]
   t=c['start']+(c['end']-c['start'])*(.63 if x%1==0 else x%1)
   before=time.time()
   im,stats=snap(p,t)
   name=c['id']+('' if int(x)==x else '-'+str(x).split('.')[1])
   im.save(fn/(name+'.webp'),quality=95)
   (fn/(name+'.json')).write_text(json.dumps(dict(at=t,**stats)))
   print(name,round(t,2),round(time.time()-before,2),flush=True)
  b.close()
if __name__=='__main__':
 build()
 run(int(sys.argv[1]),list(map(float,sys.argv[2:])) or list(range(1,len(shots)+1)))
