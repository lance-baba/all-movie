"""Optional offline mobile viewport verification of all three gallery links."""
from pathlib import Path
from playwright.sync_api import sync_playwright
import os
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
root=Path(os.getenv('D','/tmp/lc9')).resolve()
os.chdir(root/"site")
server=ThreadingHTTPServer(("127.0.0.1",0),SimpleHTTPRequestHandler)
Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'))
 page=browser.new_page(viewport={'width':390,'height':813},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 for i in range(3):
  page.goto(f"http://127.0.0.1:{server.server_port}/")
  element=page.locator('figure img').nth(i)
  element.scroll_into_view_if_needed()
  element.evaluate('img=>img.decode()')
  assert element.evaluate('img=>img.naturalWidth')==1200
  assert page.evaluate('document.documentElement.scrollWidth')==390
  if i==2: page.screenshot(path=str(root/'phone.jpg'),full_page=True)
  element.tap()
  page.wait_for_url('**/*.jpg')
  img=page.locator('img')
  img.evaluate('img=>img.decode()')
  assert img.evaluate('img=>img.naturalWidth')==2400
  print('PASS 390 -> 2400',Path(page.url).name)
 assert not errors,errors
 browser.close()
server.shutdown()
