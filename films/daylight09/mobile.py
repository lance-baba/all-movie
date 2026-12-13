"""Chromium mobile viewport via localhost, normal-speed playback, loops, slider."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import os
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
root=Path(os.getenv('D','/tmp/d9')).resolve()
report=Path('review/playback.txt').resolve()
os.chdir(root/'site')
server=ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler)
Thread(target=server.serve_forever,daemon=True).start()
summary=['Local HTTP / Chromium / touch / 390 × 813 / mobile emulation. No real device or human signoff.']
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'))
 page=browser.new_page(viewport={'width':390,'height':813},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.goto(f'http://127.0.0.1:{server.server_port}/')
 page.wait_for_function("document.querySelector('video').duration===15")
 assert page.evaluate('document.documentElement.scrollWidth')==390
 page.screenshot(path=str(root/'mobile.jpg'),full_page=True)
 play=page.locator('#play button')
 play.nth(0).tap()
 page.wait_for_function("document.querySelector('video').ended",timeout=45000)
 res=page.eval_on_selector('video','v=>[v.currentTime,v.playbackRate,v.getVideoPlaybackQuality().droppedVideoFrames,v.error]')
 assert res[0:2]==[15,1] and res[3]==None,res
 summary.append('Full playback at 1× reached 15 s, dropped frames '+str(res[2]))
 for i in range(3):
  play.nth(i+1).tap()
  page.wait_for_function("i=>{let v=document.querySelector('video');return v.duration===5&&v.loop&&!v.paused&&v.currentTime>=.1&&v.currentTime<2&&v.src.endsWith(i+'.mp4')}",arg=i)
  for id in ('#still','#frame'):
   size=page.locator(id).evaluate("async img=>{await img.decode();return img.naturalWidth}")
   assert size==1280,size
  page.eval_on_selector('video','(v,t)=>{v.currentTime=t}',4.72)
  page.wait_for_function("i=>{let v=document.querySelector('video');return !v.seeking&&!v.paused&&v.currentTime<1}",arg=i)
  summary.append(f'Seek and loop {i*5}–{i*5+5} passed')
 page.eval_on_selector('video','v=>v.pause()')
 page.locator('#tabs button').nth(1).tap()
 page.locator('input').evaluate('e=>{e.value=21;e.dispatchEvent(new Event("input"))}')
 assert page.eval_on_selector('.image',"el=>el.style.getPropertyValue('--pos')")=='21%'
 assert not errors,errors
 summary.append('All six images decoded. Wipe and narrow layout passed.')
 browser.close()
server.shutdown()
report.write_text('\n'.join(summary)+'\n')
print(*summary,sep='\n')
