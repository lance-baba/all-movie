"""Optional smoke tests. Run in a directory containing a bundled live.html."""
from playwright.sync_api import sync_playwright
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from pathlib import Path
import os,sys,hashlib,statistics
os.chdir(sys.argv[1])
assert Path('live.html').is_file()
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--use-angle=swiftshader','--enable-unsafe-swiftshader'])
 page=b.new_page(viewport={'width':390,'height':813},has_touch=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 s=ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler)
 Thread(target=s.serve_forever,daemon=True).start()
 url=f'http://127.0.0.1:{s.server_port}/'
 page.goto(url+'live.html')
 def capture():
  page.evaluate('()=>new Promise(done=>requestAnimationFrame(()=>requestAnimationFrame(()=>done(true))))')
  err,w,data=page.evaluate('()=>[engine.gl.getError(),document.documentElement.scrollWidth,engine.gl.canvas.toDataURL()]')
  assert not err and w<=390
  return hashlib.sha256(data.encode()).hexdigest()
 for k in [0,1]:
  page.click(f'[data-s="{k}"]')
  h=capture()
  for selector in ['#fog','#tex','#ahead','[data-v="1"]','#seed']:
   page.click(selector)
   assert capture()!=h,selector
   page.click('#reset')
   assert capture()==h
  page.click('#play')
  page.wait_for_function('Number(document.querySelector("#time").value)>2.2')
  if page.locator('#play').text_content()=='暂停':page.click('#play')
  assert capture()!=h
  page.click('#reset')
  page.locator('#light').evaluate("e=>{e.value=26;e.dispatchEvent(new Event('input'))}")
  assert capture()!=h
 assert page.evaluate('performance.getEntriesByType("resource").length')==0
 page.goto(url+'live.html?test=1')
 for k in [0,1]:
  r=page.evaluate('''id=>{
   let data=new Uint8Array(4),g=engine.gl,run=t=>{let s=performance.now();engine.draw({id,t,width:880});g.readPixels(25,25,1,1,g.RGBA,g.UNSIGNED_BYTE,data);return performance.now()-s}
   run(2);return [2,2.25,2.5,2.75,3,3.25].map(run)
  }''',k)
  print('scene',k,'median ms',statistics.median(r),'all',r,flush=True)
 if Path('study.mp4').exists():
  page.goto(url)
  assert page.evaluate('document.documentElement.scrollWidth')==390
  page.click('.options button:nth-child(4)')
  page.wait_for_function('document.querySelector(".still img").naturalWidth===1600')
  page.evaluate('document.querySelector("video").play()')
  page.wait_for_function('document.querySelector("video").currentTime>.3')
 assert not errors,errors
 b.close()
 s.shutdown()
