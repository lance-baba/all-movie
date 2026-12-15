import sys,json,threading,functools
from pathlib import Path
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from playwright.sync_api import sync_playwright
b=Path(sys.argv[1])
class Quiet(SimpleHTTPRequestHandler):
 def log_message(self,*args): pass
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=b/'site')) as server, sync_playwright() as pw:
 threading.Thread(target=server.serve_forever,daemon=True).start()
 browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-background-timer-throttling'])
 p=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
 errors=[];urls=[]
 p.on('pageerror',lambda e:errors.append(str(e)))
 p.on('response',lambda r: urls.append((r.url.split('/')[-1],r.status)))
 p.goto('http://localhost:%d/'%server.server_port)
 p.wait_for_function('v.readyState>=2')
 p.screenshot(path=b/'phone.jpg',quality=80)
 assert p.evaluate('document.documentElement.scrollWidth')==390
 assert len([f for f,_ in urls if f.endswith('.mp4')])==1
 p.click('#play')
 p.wait_for_function('v.currentTime>1.81')
 for j in range(8):
  p.wait_for_function(f'loaded==={j} && !v.paused && v.currentTime>.22',timeout=10000)
  assert abs(p.evaluate('v.duration')-24)<.04
  p.evaluate('v.currentTime=23.28')
 p.wait_for_function('v.ended && !play.hidden')
 p.click('#play')
 p.wait_for_function('loaded===0 && v.currentTime>.24 && !v.paused')
 p.locator('nav button').nth(5).click()
 p.wait_for_function('loaded===5 && v.currentTime>.42 && !v.paused')
 assert not errors
 print(urls)
 (b/'player.json').write_text(json.dumps(dict(browser=browser.version,width=390,segments=8,replay=True,chapter5=True,errors=errors),indent=2)+'\n')
 browser.close()
