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
 page.goto(f'http://127.0.0.1:{server.server_port}/')
 page.screenshot(path=str(d/"mobile.jpg"),full_page=True)
 assert page.evaluate('document.documentElement.scrollWidth')==390
 for toggle in page.locator('input').all():
  toggle.tap()
  assert toggle.evaluate('x=>x.closest("article").querySelector(".image").classList.contains("zoom")')
  toggle.tap()
 for target in page.locator("summary").all():target.tap()
 buttons=page.locator('button')
 n=buttons.count()
 assert n==40
 for btn in buttons.all():
  btn.tap()
  width=btn.evaluate('async b=>{let i=b.closest("article").querySelector("img");await i.decode();return i.naturalWidth}')
  assert width==(1280 if btn.inner_text() in ["本轮","上一轮","运镜截帧","单帧未合成","合成未编码","起幅","落幅"] else 960)
 assert not errors
 b.close()
server.shutdown()
report.write_text(f'Chromium localhost 390x844 simulated touch. Width 390, 3 zoom toggles, {n} views decoded. No iOS hardware test.\n')
