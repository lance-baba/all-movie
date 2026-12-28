import sys,os
from pathlib import Path
from playwright.sync_api import sync_playwright
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from threading import Thread
import tempfile, zipfile
class Server(SimpleHTTPRequestHandler):
 def log_message(self,*a):pass
result=Path('/workspace/scratch/lived-in')
os.chdir(Path(__file__).resolve().parents[1])
if len(sys.argv)>1:url=sys.argv[1]
else:
 tmp=tempfile.TemporaryDirectory()
 with zipfile.ZipFile('street-details.zip') as z:
  assert all(z.read(f)==Path(f).read_bytes() for f in z.namelist())
  z.extractall(tmp.name)
 os.chdir(tmp.name)
 srv=ThreadingHTTPServer(('127.0.0.1',0),Server)
 Thread(target=srv.serve_forever,daemon=True).start()
 url='http://127.0.0.1:%d/'%srv.server_port
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,reduced_motion='reduce',locale='zh-CN')
 errors=[]
 page.on('pageerror',lambda err:errors.append(str(err)))
 page.on('response',lambda r:errors.append(str(r.status)+' '+r.url) if r.status>=400 else None)
 page.goto(url)
 def verify(where):
  page.wait_for_function("""k=>Array.from(document.images).every(m=>m.complete&&m.src.includes('/'+k+'-')&&m.naturalWidth===(m.id==='detail'?900:1920)&&m.naturalHeight===(m.id==='detail'?1600:960))""",arg=where,timeout=25000)
  assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
  assert page.locator('#tall').get_attribute('href').endswith('/'+where+'-detail.jpg')
  assert page.locator('#menu button[aria-pressed=true]').count()==1
  assert page.evaluate("!/[一-鿿]/.test(document.body.innerText)")
 verify('school')
 page.screenshot(path=result/'mobile.png')
 for k in ['depot','fruit','mall','stop','sea','dunes','snow','school']:
  page.click('#next')
  verify(k)
  page.click('#before')
  assert page.locator('#original').get_attribute('href').endswith('-before.jpg')
  page.click('#split')
  page.locator('#slider').press('ArrowLeft')
  assert page.locator('#compare').evaluate("el=>el.style.getPropertyValue('--cut')")=='49%'
  page.click('#after')
  assert page.locator('#original').get_attribute('href').endswith('-hero.jpg')
 page.set_viewport_size({'width':320,'height':680})
 page.click('#prev');verify('snow')
 page.locator('#menu button').nth(1).click()
 verify('depot')
 page.goto(url+'?set=fruit')
 verify('fruit')
 page.set_viewport_size({'width':1360,'height':960})
 page.click('#split')
 page.screenshot(path=result/'desktop.png',full_page=True)
 page.click('#more')
 verify('mall')
 with page.expect_popup() as opened:
  page.click('#open')
 popup=opened.value
 popup.wait_for_load_state('load')
 assert popup.url.endswith('/mall-detail.jpg')
 assert popup.evaluate('document.images[0].naturalWidth')==900
 popup.close()
 assert not errors,errors
 b.close()
 print('PASS',url,'8 sets, 24 images, split comparison and direct link')
