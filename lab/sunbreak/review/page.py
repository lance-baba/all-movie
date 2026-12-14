"""Local mobile and desktop tests for the two independent shot toggles."""
import os,threading,http.server,functools,shutil,tempfile,hashlib
from pathlib import Path
from playwright.sync_api import sync_playwright
d=Path(os.environ['B'])
with tempfile.TemporaryDirectory() as tmp:
 root=Path(tmp)
 (root/'rays').symlink_to(d/'site')
 (root/'weather').symlink_to(Path(os.environ['PREVIOUS']).resolve())
 for l in Path('review/previous.sha256').read_text().splitlines():
  sha,f=l.split()
  assert hashlib.sha256((root/'weather'/f).read_bytes()).hexdigest()==sha
 server=http.server.ThreadingHTTPServer(('127.0.0.1',0),functools.partial(http.server.SimpleHTTPRequestHandler,directory=str(root)))
 threading.Thread(target=server.serve_forever,daemon=True).start()
 with sync_playwright() as pl:
  b=pl.chromium.launch(headless=True,executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
  for w in [320,390,1440]:
   p=b.new_page(viewport={'width':w,'height':844},has_touch=True,is_mobile=w<500)
   errs=[]
   p.on('pageerror',lambda e:errs.append(str(e)))
   p.goto(f'http://127.0.0.1:{server.server_port}/rays/')
   p.evaluate("Array.from(document.images).forEach(x=>x.loading='eager')")
   p.wait_for_function("Array.from(document.images).every(i=>i.complete&&i.naturalWidth>0)")
   if w==390:p.screenshot(path=str(d/'mobile.jpg'),quality=92)
   for key,names in [('sea',['light','../weather/firstlight','light-off','full']),('stone',['cloister','prior','cloister-off','atrium'])]:
    art=p.locator('#'+key+' article')
    for n in [1,2,3,0]:
     art.locator('button').nth(n).tap()
     file=names[n]+'.jpg'
     p.wait_for_function("""([id,f])=>{let el=document.querySelector('#'+id+' .stage img');return el.getAttribute('src')===f&&el.complete&&el.naturalWidth>=800}""",arg=[key,file])
     assert all(art.locator('a').nth(j).get_attribute('href')==file for j in [0,1])
     assert art.locator('button[aria-pressed=true]').count()==1
     assert p.evaluate('document.documentElement.scrollWidth')==w
    art.evaluate("a=>[1,3,0,2].forEach(i=>a.querySelectorAll('button')[i].click())")
    p.wait_for_function("id=>document.querySelector('#'+id+' .stage img').src.endsWith('-off.jpg')",arg=key)
   assert not errs
   print(w,'ok',b.version)
   p.close()
  b.close()
 server.shutdown();server.server_close()
