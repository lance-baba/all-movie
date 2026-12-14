"""QA the packed page against its sibling on Pages, in a temporary local server."""
from pathlib import Path
import os,threading,http.server,functools,tempfile,hashlib
from playwright.sync_api import sync_playwright
d=Path(os.environ['D']).resolve()
previous=Path(os.environ['PREVIOUS']).resolve()
sha=next(line.split()[0] for line in Path('../sunbreak/SHA256SUMS').read_text().splitlines() if line.endswith('  light.jpg'))
assert hashlib.sha256((previous/'light.jpg').read_bytes()).hexdigest()==sha
with tempfile.TemporaryDirectory() as tmp:
 root=Path(tmp)
 (root/'sunline').symlink_to(d/'site')
 (root/'rays').symlink_to(previous)
 server=http.server.ThreadingHTTPServer(('127.0.0.1',0),functools.partial(http.server.SimpleHTTPRequestHandler,directory=str(root)))
 threading.Thread(target=server.serve_forever,daemon=True).start()
 with sync_playwright() as pl:
  b=pl.chromium.launch(headless=True,executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
  for w in [320,390,1440]:
   p=b.new_page(viewport={'width':w,'height':844},has_touch=True,is_mobile=w<500)
   errs=[]
   p.on('pageerror',lambda e:errs.append(str(e)))
   p.goto(f'http://127.0.0.1:{server.server_port}/sunline/')
   p.evaluate("Array.from(document.images).forEach(x=>x.loading='eager')")
   p.wait_for_function("Array.from(document.images).every(i=>i.complete&&i.naturalWidth>0)")
   assert p.locator('svg').is_hidden()
   if w==390:p.screenshot(path=str(d/'main.jpg'),quality=92)
   p.locator('#zoom').tap()
   p.locator('#guide').tap()
   assert p.locator('svg').is_visible() and p.locator('circle').count()==12
   for n in [1,2,3,0]:
    p.locator('nav button').nth(n).tap()
    file=['light.jpg','../rays/light.jpg','off.jpg','signal-off.jpg'][n]
    p.wait_for_function("file=>{let img=document.querySelector('#still');return img.getAttribute('src')===file&&img.complete&&img.naturalWidth>=800}",arg=file)
    assert all(p.locator(key).get_attribute('href')==file for key in ['#frame','#full'])
    assert p.locator('nav [aria-pressed=true]').count()==1
    assert p.evaluate('document.documentElement.scrollWidth')==w
    assert p.locator('#plane').bounding_box()['width']>p.locator('#frame').bounding_box()['width']*2
    if w==390 and n<2:p.screenshot(path=str(d/f'guide{n}.jpg'),quality=94)
   p.locator('#guide').tap()
   p.locator('#zoom').tap()
   assert p.locator('svg').is_hidden()
   p.evaluate("[1,3,0,2].forEach(i=>document.querySelectorAll('nav button')[i].click())")
   p.wait_for_function("document.querySelector('#still').src.endsWith('/off.jpg')")
   assert not errs
   print(w,'ok',b.version)
   p.close()
  b.close()
 server.shutdown();server.server_close()
