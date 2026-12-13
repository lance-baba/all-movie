from playwright.sync_api import sync_playwright
import os
from pathlib import Path
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from threading import Thread
d=Path(os.environ['D']).resolve()
report=Path('review/mobile.txt').resolve()
os.chdir(d/'site')
server=ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler)
Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'))
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.on('response',lambda r:errors.append(r.url) if r.status>=400 else None)
 page.goto(f'http://127.0.0.1:{server.server_port}/')
 page.screenshot(path=str(d/"mobile.jpg"),full_page=True)
 assert page.evaluate('document.documentElement.scrollWidth')==390
 assert page.locator('article').count()==3
 n=0
 for box in page.locator('article').all():
  def check(btn):
   btn.tap()
   widths=box.evaluate('async b=>Promise.all([...b.querySelectorAll("img")].map(async i=>{await i.decode();return i.naturalWidth}))')
   assert widths in [[1280,1280],[960,960]],widths
   assert btn.get_attribute('aria-pressed')=='true'
  toggle=box.locator('[type=checkbox]')
  toggle.tap()
  assert box.locator('.view.zoom').count()==1
  toggle.tap()
  slider=box.locator('.range')
  slider.tap(position={'x':62,'y':87})
  assert float(slider.input_value())<40
  slider.tap(position={'x':310,'y':87})
  assert float(slider.input_value())>60
  for tab in box.locator('.tabs button').all():
   check(tab);n+=1
   for frame in box.locator('.frames button:visible').all():
    check(frame);n+=1
  box.locator('summary').tap()
  for aux in box.locator('.aux button').all():
   check(aux);n+=1
  box.locator('summary').tap()
  box.locator('.tabs button').first.tap()
 assert n==55,n
 assert not errors,errors
 for width in (360,430,1280):
  page.set_viewport_size({'width':width,'height':812})
  assert page.evaluate('document.documentElement.scrollWidth')==width
 b.close()
server.shutdown()
report.write_text(f'Chromium, local HTTP. Simulated 390x844 touch. {n} paired views, three sliders and three zoom toggles. Also checked page width at 360, 430 and 1280. No physical iPhone test.\n')
