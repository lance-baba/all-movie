from playwright.sync_api import sync_playwright
from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
import os,time
root=Path(os.environ['D']).resolve()
report=Path('review/playback.txt').resolve()
os.chdir(root/'site')
class RangeHandler(SimpleHTTPRequestHandler):
 def do_GET(self):
  target=Path(self.translate_path(self.path))
  if target.suffix!='.mp4' or not target.is_file():return super().do_GET()
  size=target.stat().st_size
  r=self.headers.get('Range')
  a,b=(r or 'bytes=0-').removeprefix('bytes=').split('-')
  a,b=int(a),min(int(b) if b else size-1,size-1)
  if a>b:return self.send_error(416)
  self.send_response(206 if r else 200)
  self.send_header('Accept-Ranges','bytes')
  self.send_header('Content-Type','video/mp4')
  self.send_header('Content-Length',str(b-a+1))
  if r:self.send_header('Content-Range',f'bytes {a}-{b}/{size}')
  self.end_headers()
  try:
   with target.open('rb') as f:
    f.seek(a)
    while a<=b:
     data=f.read(min(65536,b-a+1))
     if not data:break
     self.wfile.write(data)
     a+=len(data)
  except (ConnectionResetError,BrokenPipeError):pass
server=ThreadingHTTPServer(('127.0.0.1',0),RangeHandler)
Thread(target=server.serve_forever,daemon=True).start()
summary=['Local HTTP / Chromium / touch / 390 × 813 mobile emulation. No real device or human approval.']
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'))
 page=browser.new_page(viewport={'width':390,'height':813},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.goto(f'http://127.0.0.1:{server.server_port}/')
 def wait(js,t=18000):
  page.wait_for_function('()=>{let v=document.querySelector("video");return '+js+'}',timeout=t)
 wait('v.duration===180&&v.videoWidth===896')
 assert page.evaluate('document.documentElement.scrollWidth')==390
 page.screenshot(path=str(root/'mobile.jpg'),full_page=True)
 page.eval_on_selector('video','v=>v.currentTime=89')
 wait('!v.seeking&&v.currentTime>=89')
 page.locator('button').nth(1).tap()
 wait('v.videoWidth===1280&&v.currentTime>=89&&!v.seeking&&v.paused')
 page.eval_on_selector('video','v=>v.play()')
 wait('v.currentTime>89.3')
 page.locator('button').nth(0).tap()
 wait('v.videoWidth===896&&v.currentTime>=89&&!v.seeking&&!v.paused')
 wait('v.currentTime>=90.5')
 page.eval_on_selector('video','v=>v.pause()')
 summary.append('Narrow layout, seek to 89 s, HD while paused, lite while playing, 90 s boundary passed.')
 page.reload()
 wait('v.duration===180&&v.currentTime===0')
 start=time.monotonic()
 page.eval_on_selector('video','v=>v.play()')
 for i in range(1,7):
  wait('v.ended' if i==6 else f'v.currentTime>={i*30}',50000)
  res=page.eval_on_selector('video','v=>[v.currentTime,v.playbackRate,v.getVideoPlaybackQuality().droppedVideoFrames,v.error,v.muted,v.getVideoPlaybackQuality().totalVideoFrames]')
  assert res[1]==1 and res[3:5]==[None,False],res
  summary.append('1x lite / %.2f s / wall %.2f s / dropped %d of %d cumulative / unmuted'%(res[0],time.monotonic()-start,res[2],res[5]))
  print(summary[-1],flush=True)
 assert res[0]==180 and not errors,errors
 browser.close()
server.shutdown()
report.write_text('\n'.join(summary)+'\n')
