from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from functools import partial
from threading import Thread
from playwright.sync_api import sync_playwright
import sys,time,json
# Honor byte ranges as GitHub Pages does. SimpleHTTPRequestHandler alone
# makes Chromium report an unseekable stream.
class Media(SimpleHTTPRequestHandler):
 def do_GET(self):
  if not self.path.endswith('.mp4') or not self.headers.get("Range"):
   return super().do_GET()
  target=Path(self.translate_path(self.path)).resolve()
  if root.resolve() not in target.parents or not target.is_file():return self.send_error(404)
  size=target.stat().st_size
  left,right=self.headers['Range'].split('=')[1].split('-')
  start=int(left or '0')
  stop=min(int(right)+1,size) if right else size
  if start>=stop:return self.send_error(416)
  self.send_response(206)
  self.send_header("Content-Range",f"bytes {start}-{stop-1}/{size}")
  self.send_header("Accept-Ranges","bytes")
  self.send_header("Content-Type","video/mp4")
  self.send_header("Content-Length",str(stop-start))
  self.end_headers()
  try:
   with target.open("rb") as f:
    f.seek(start)
    self.wfile.write(f.read(stop-start))
  except (ConnectionResetError,BrokenPipeError):pass
root=Path(sys.argv[1])
server=ThreadingHTTPServer(('127.0.0.1',0),partial(Media,directory=str(root)))
Thread(target=server.serve_forever,daemon=True).start()
results=[]
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--autoplay-policy=no-user-gesture-required'])
 for w,h in ((390,844),(1280,800)):
  page=b.new_page(viewport={'width':w,'height':h},has_touch=w==390,is_mobile=w==390)
  page.goto(f'http://127.0.0.1:{server.server_port}/ferry-cold/')
  page.wait_for_function('document.querySelector("video").readyState>=1')
  assert page.evaluate('document.documentElement.scrollWidth==innerWidth')
  page.screenshot(path=f'/tmp/cold-{w}.png',full_page=True)
  for i in [0,1]:
   if i:
    page.locator('.switch button').nth(i).click()
    page.wait_for_function('!pending && !v.seeking && v.currentTime>2.95',timeout=6000)
   page.click('#play')
   start=time.monotonic()
   page.wait_for_function('v.ended',timeout=8000)
   row=page.evaluate('''()=>{let q=v.getVideoPlaybackQuality();return [v.videoWidth,v.videoHeight,v.duration,v.playbackRate,q.totalVideoFrames,q.droppedVideoFrames,v.error]}''')
   print(w,i,row,time.monotonic()-start)
   assert row[:4]==[1600,800,3,1] and not row[-1]
   results.append([w,i,row])
  page.locator('input').evaluate("el=>{el.value=55;el.dispatchEvent(new Event('input'))}")
  for i in [1,0]:
   if i!=1:page.locator('.switch button').nth(i).click()
   page.wait_for_function('!pending && !v.seeking && v.readyState>=2 && Math.floor(v.currentTime*24)===55')
   page.locator('video').screenshot(path=f'/tmp/newmatch-{w}-{i}.png')
  for j in [1,2,3,0]:
   page.locator('.zoom button').nth(j).click()
   assert page.evaluate('Math.round(v.getBoundingClientRect().width/v.parentNode.clientWidth)')==(3 if j else 1)
   assert page.evaluate('Math.floor(v.currentTime*24)===55')
  page.close()
 b.close()
server.shutdown()
(root/'play.json').write_text(json.dumps(results,indent=2)+'\n')
