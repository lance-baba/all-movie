import sys,json,threading,functools
from pathlib import Path
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from playwright.sync_api import sync_playwright
base=Path(sys.argv[1]).resolve()
class Quiet(SimpleHTTPRequestHandler):
 def log_message(self,*args):pass
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=base/'site')) as server, sync_playwright() as pw:
 threading.Thread(target=server.serve_forever,daemon=True).start()
 browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-background-timer-throttling','--disable-backgrounding-occluded-windows'])
 report={'browser':browser.version,'width':390,'height':844}
 for file in ['index','frames']:
  p=browser.new_page(viewport=dict(width=390,height=844),is_mobile=True,has_touch=True)
  errors=[]
  p.on('pageerror',lambda e:errors.append(str(e)))
  p.goto(f'http://localhost:{server.server_port}/{file}.html')
  p.wait_for_function('media.readyState>=2')
  p.screenshot(path=base/(file+'.jpg'),quality=80)
  p.click('#play')
  p.wait_for_function('media.currentTime>.5')
  if file=='frames':
   p.evaluate('media.currentTime=16.9');p.wait_for_function('media.currentTime>17.34 && last>=207')
   p.evaluate('media.currentTime=24.4')
  p.wait_for_function('media.ended',timeout=45000)
  assert p.inner_text('#play').find('再看一次')>=0
  r=p.evaluate("""()=>({duration:media.duration, width:document.documentElement.scrollWidth,video:media.videoWidth||270,rate:media.playbackRate,dropped:media.getVideoPlaybackQuality?.().droppedVideoFrames,lastFrame:typeof last=='number'?last:null})""")
  print(file,r,errors,flush=True)
  assert not errors and r['width']==390 and abs(r['duration']-27)<.1
  report[file]=r
  p.click('#play');p.wait_for_function('media.currentTime>.4 && media.currentTime<2');p.close()
 browser.close()
 (base/'mobile.json').write_text(json.dumps(report,indent=2)+'\n')
