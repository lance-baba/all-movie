"""Optional smoke tests. Run in a directory containing a bundled live.html."""
from playwright.sync_api import sync_playwright
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from pathlib import Path
import os,sys,hashlib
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
 page.set_default_timeout(90000)
 if 'gallery' not in sys.argv:
  page.goto(url+'live.html')
  def capture():
   page.evaluate('()=>new Promise(done=>requestAnimationFrame(()=>requestAnimationFrame(()=>done(true))))')
   err,w,data=page.evaluate('()=>[engine.gl.getError(),document.documentElement.scrollWidth,engine.gl.canvas.toDataURL()]')
   assert not err and w<=390,(err,w,errors)
   return hashlib.sha256(data.encode()).hexdigest()
  for k in [2,3,0,1]:
   page.click(f'[data-s="{k}"]')
   h=capture()
   assert page.evaluate("document.querySelector('#meter').textContent.includes('三角形')")
   for selector in (['#bounce','#fog','#tex','#ahead','[data-v="1"]','#seed'] if 'full' in sys.argv else ['#tex','[data-v="1"]']):
    page.click(selector)
    assert capture()!=h,selector
    page.click('#reset')
    assert capture()==h
   if k==1:
    page.click('#rock')
    assert capture()!=h
    page.click('#reset')
    assert capture()==h
   if k!=3:
    page.locator('#light').evaluate("e=>{e.value=26;e.dispatchEvent(new Event('input'))}")
    assert capture()!=h
   else:
    page.locator('#time').evaluate("e=>{e.value=4;e.dispatchEvent(new Event('input'))}")
    assert capture()!=h
   print('WebGL',k,'OK',flush=True)
  assert page.evaluate('performance.getEntriesByType("resource").length')==0
 if 'live' not in sys.argv:
  page.goto(url)
  assert page.evaluate('document.documentElement.scrollWidth')==390
  for pos,i in enumerate([2,3,0,1]):
   page.click('#sites button:nth-child('+str(pos+1)+')')
   for button in ['#angles button:nth-child(1)','#angles button:nth-child(2)','#angles button:nth-child(3)','#tech button:nth-child(2)','#tech button:nth-child(3)','#tech button:nth-child(4)']:
    page.click(button)
    page.wait_for_function("document.querySelector('#loading').textContent===''&&['before','after'].every(i=>document.getElementById(i).naturalWidth===1600)")
    assert page.evaluate("document.querySelector('#after').src.includes('/"+str(i)+"')")
  page.click('#tech button:nth-child(5)')
  page.wait_for_function("document.querySelector('#before').src.includes('coarse-10.webp')")
  page.locator('#slide').evaluate("e=>{e.value=71;e.dispatchEvent(new Event('input'))}")
  assert page.evaluate("document.querySelector('#compare').style.getPropertyValue('--p')==='71%'")
  for v in range(2):
   page.evaluate(f'document.querySelectorAll("video")[{v}].play()')
   page.wait_for_function(f'document.querySelectorAll("video")[{v}].currentTime>.3')
   page.evaluate(f'document.querySelectorAll("video")[{v}].pause()')
  page.click('#loop')
  for t in [12,3,0]:
   page.click('[data-t="'+str(t)+'"]')
   page.wait_for_function("()=>clip.currentSrc.endsWith('clip-"+str(t)+".mp4')&&clip.duration===3&&clip.currentTime>.15&&!clip.paused")
  page.wait_for_function('()=>clip.currentTime>2.6')
  page.wait_for_function('()=>clip.currentTime<1&&!clip.paused')
  assert page.evaluate('document.documentElement.scrollWidth')==390
 assert not errors,errors
 b.close()
 s.shutdown()
