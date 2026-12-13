"""Exercise the offline standalone file and HTTP film at a phone viewport."""
import os,sys,json
from pathlib import Path
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from threading import Thread
from playwright.sync_api import sync_playwright
os.chdir(Path(sys.argv[1]))
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--use-angle=swiftshader','--enable-unsafe-swiftshader'])
 page=browser.new_page(viewport={'width':390,'height':813},has_touch=True)
 page.set_default_timeout(60000)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.on('console',lambda x:print(x.text[:300],flush=True) if x.type=='error' else None)
 server=ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler)
 Thread(target=server.serve_forever,daemon=True).start()
 if 'live' in sys.argv:
  page.goto('http://127.0.0.1:%d/live.html'%server.server_port)
  page.context.set_offline(True)
  page.wait_for_function('!document.querySelector("#play").disabled')
  assert not errors,errors
  assert page.evaluate("document.querySelector('#message').textContent.includes('拖动')")
  assert page.evaluate('performance.getEntriesByType("resource").filter(e=>e.name.startsWith("http")).length')==0
  print('Procedural scene and sound ready',flush=True)
  for t in [1.18,4.23,13.15,19.8,23.25,28.87]:
   page.eval_on_selector('#pos','(e,t)=>{e.value=t;e.oninput()}',t)
   assert page.evaluate("document.querySelector('canvas').getContext('webgl2').getError()")==0
   assert page.evaluate('document.documentElement.scrollWidth')==390
   page.screenshot(path=f'../web{int(t)}.jpg')
  page.click('#size')
  assert page.evaluate("document.querySelector('canvas').width===1152")
  page.click('#size')
  page.locator('#effects input').first.click()
  page.locator('#effects input').first.click()
  assert page.evaluate("document.querySelector('canvas').getContext('webgl2').getError()")==0
  page.click('#play')
  page.wait_for_function('document.querySelector("#play").textContent==="重播"')
  print('Live timeline OK',flush=True)
 else:
  page.goto('http://127.0.0.1:%d/'%server.server_port)
  page.wait_for_function('document.querySelector("video").duration===30')
  page.locator("#tabs button").last.click()
  page.wait_for_function("document.querySelector('#after').naturalWidth===960")
  page.eval_on_selector("#wipe","e=>{e.value=25;e.oninput({target:e})}")
  assert page.eval_on_selector("#split","e=>e.style.getPropertyValue('--x')")== "25%"
  page.locator("#tabs button").nth(2).click()
  page.wait_for_function("document.querySelector('#before').naturalWidth===960")
  page.screenshot(path='../mobile.jpg')
  assert page.evaluate('document.documentElement.scrollWidth')==390
  page.locator('video').click()
  page.wait_for_function('document.querySelector("video").currentTime>0.36')
  assert page.evaluate('!document.querySelector("video").muted')
  page.wait_for_function('document.querySelector("video").ended')
  assert page.evaluate('document.querySelector("video").playbackRate')==1
  print('Full playback',page.evaluate('document.querySelector("video").getVideoPlaybackQuality().droppedVideoFrames'))
 server.shutdown()
 assert not errors,errors
 browser.close()
