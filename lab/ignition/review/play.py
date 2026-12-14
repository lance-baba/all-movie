"""Run after finish.sh. Local browser test at a phone-sized viewport, not an iPhone."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import json,time
here=Path(__file__).resolve().parent
with sync_playwright() as x:
 b=x.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
 from threading import Thread
 from functools import partial
 # Match the byte range support required for seeking in the deployed player.
 class MediaHandler(SimpleHTTPRequestHandler):
  def do_GET(self):
   from urllib.parse import urlsplit
   import re
   name=urlsplit(self.path).path
   req=re.fullmatch(r'bytes=(\d+)-(\d*)',self.headers.get("Range",""))
   if name not in ("/mobile.mp4","/rain.mp4") or not req:
    return super().do_GET()
   media=here.parent/'delivery'/name[1:]
   size=media.stat().st_size
   start=int(req[1])
   end=min(int(req[2]) if req[2] else size-1,size-1)
   if start>end:return self.send_error(416)
   self.send_response(206)
   self.send_header("Accept-Ranges","bytes")
   self.send_header("Content-Type","video/mp4")
   self.send_header("Content-Length",str(end-start+1))
   self.send_header("Content-Range",f"bytes {start}-{end}/{size}")
   self.end_headers()
   with media.open('rb') as f:
    f.seek(start)
    try:self.wfile.write(f.read(end-start+1))
    except (ConnectionResetError,BrokenPipeError):pass
 server=ThreadingHTTPServer(('127.0.0.1',0),partial(MediaHandler,directory=str(here.parent/'delivery')))
 Thread(target=server.serve_forever,daemon=True).start()
 page.goto('http://127.0.0.1:%d/'%server.server_port)
 page.wait_for_function("document.querySelector('video').readyState>=1")
 assert page.evaluate("document.documentElement.scrollWidth===innerWidth")
 start=time.monotonic()
 page.locator('button').first.click()
 page.wait_for_function("document.querySelector('video').ended",timeout=45000)
 v=page.locator('video')
 report=v.evaluate('''el=>({duration:el.duration,speed:el.playbackRate,width:el.videoWidth,height:el.videoHeight,decoded:el.getVideoPlaybackQuality().totalVideoFrames,dropped:el.getVideoPlaybackQuality().droppedVideoFrames,muted:el.muted,error:el.error})''')
 report['time']=time.monotonic()-start
 assert report['speed']==1 and abs(report['duration']-30)<.05 and not report['error'] and report['decoded']>=719
 report['seeks']=[]
 for target in (7.5,15,24,0):
  page.locator(f'button[data-t="{target}"]').click()
  page.wait_for_function('x=>{const v=document.querySelector("video");return !v.seeking&&v.currentTime>x&&v.currentTime<x+1&&v.readyState>=2}',arg=target,timeout=5000)
  report['seeks'].append(v.evaluate('el=>el.currentTime'))
 v.evaluate("el=>el.pause()")
 page.screenshot(path='/tmp/ignition-mobile.png',full_page=True)
 b.close();server.shutdown()
 print(report)
 (here/'playback.json').write_text(json.dumps(dict(browser='Chromium 390x844 local HTTP',**report),indent=2)+'\n')
