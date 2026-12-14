"""Test actual matched-weather page, images, and touchscreen controls."""
from playwright.sync_api import sync_playwright
import os,json,threading,http.server,functools
from pathlib import Path
d=Path(os.environ['D'])
server=http.server.ThreadingHTTPServer(("127.0.0.1",0),functools.partial(http.server.SimpleHTTPRequestHandler,directory=str(d/"stills")))
threading.Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as pl:
 b=pl.chromium.launch(headless=True,executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
 for w in [320,390,1440]:
  p=b.new_page(viewport={'width':w,'height':844},has_touch=True,is_mobile=w<500)
  errs=[]
  p.on('pageerror',lambda e:errs.append(str(e)))
  p.goto(f'http://127.0.0.1:{server.server_port}/')
  assert p.evaluate('document.documentElement.scrollWidth')==w
  for i,k in enumerate(['storm','ease','mist','break','hero']):
   p.locator('nav button').nth(i).tap()
   p.wait_for_function("document.getElementById('pic').complete && document.getElementById('pic').naturalWidth>1200")
   for target in ['#full','#open']:assert p.locator(target).get_attribute('href').endswith(k+'.jpg')
   assert p.locator('#pic').get_attribute('src').endswith(k+'.jpg')
   if i==0 and w==390:p.screenshot(path=str(d/'phone.jpg'),quality=91)
  p.evaluate("Array.from(document.images).forEach(x => x.loading = 'eager')")
  p.wait_for_function("Array.from(document.images).every(i=>i.complete&&i.naturalWidth>0)")
  assert not errs
  print(w,'ok',b.version)
  p.close()
 b.close()
server.shutdown();server.server_close()
