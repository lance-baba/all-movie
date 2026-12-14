"""Test actual matched-weather page, images, and touchscreen controls."""
from playwright.sync_api import sync_playwright
import os,threading,http.server,functools,shutil,tempfile,hashlib
from pathlib import Path
d=Path(os.environ['D'])
tmp=tempfile.TemporaryDirectory()
root=Path(tmp.name)
shutil.copytree(d/'weather',root/'weather')
old=Path(os.environ['FIRST'])
shutil.copytree(old,root/'stills')
for line in Path('../headland/review/first.sha256').read_text().splitlines():
 check,path=line.split()
 assert hashlib.sha256((old/path).read_bytes()).hexdigest()==check
server=http.server.ThreadingHTTPServer(("127.0.0.1",0),functools.partial(http.server.SimpleHTTPRequestHandler,directory=str(root)))
threading.Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as pl:
 b=pl.chromium.launch(headless=True,executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
 for w in [320,390,1440]:
  p=b.new_page(viewport={'width':w,'height':844},has_touch=True,is_mobile=w<500)
  errs=[]
  p.on('pageerror',lambda e:errs.append(str(e)))
  p.goto(f'http://127.0.0.1:{server.server_port}/weather/')
  assert p.evaluate('document.documentElement.scrollWidth')==w
  for i,k in enumerate(['storm','ease','mist','break','hero']):
   p.locator('nav button').nth(i).tap()
   p.wait_for_function("document.getElementById('pic').complete && document.getElementById('pic').naturalWidth>1200")
   for target in ['#full','#open']:assert p.locator(target).get_attribute('href').endswith(k+'.jpg')
   assert p.locator('#pic').get_attribute('src').endswith(k+'.jpg')
   p.wait_for_function("document.getElementById('old').complete && document.getElementById('old').naturalWidth>1200")
   assert p.evaluate("document.getElementById('old').currentSrc").endswith('/stills/'+k+'.jpg')
   assert p.evaluate("document.getElementById('pic').currentSrc").endswith('/weather/'+k+'.jpg')
   assert p.locator('#openOld').get_attribute('href').endswith('/stills/'+k+'.jpg')
   assert p.locator('button[aria-pressed=true]').count()==1
   assert p.evaluate('document.documentElement.scrollWidth')==w
   if i==0 and w==390:p.screenshot(path=str(d/'phone.jpg'),quality=91)
  p.evaluate("Array.from(document.images).forEach(x => x.loading = 'eager')")
  p.wait_for_function("Array.from(document.images).every(i=>i.complete&&i.naturalWidth>0)")
  assert not errs
  print(w,'ok',b.version)
  p.close()
 b.close()
server.shutdown();server.server_close();tmp.cleanup()
