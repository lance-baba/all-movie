from playwright.sync_api import sync_playwright
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
import sys
class Quieter(SimpleHTTPRequestHandler):
 def send_head(self):
  path=self.translate_path(self.path)
  if not path.endswith(('.m4a','.mp4')):return super().send_head()
  from os.path import getsize
  n=getsize(path)
  r=self.headers.get('Range')
  i=int(r.split('=')[1].split('-')[0])if r else 0
  self.send_response(206 if r else 200)
  self.send_header('Accept-Ranges','bytes')
  self.send_header('Content-Type',self.guess_type(path))
  self.send_header('Content-Length',str(n-i))
  if r:self.send_header('Content-Range',f'bytes {i}-{n-1}/{n}')
  self.end_headers()
  f=open(path,'rb')
  f.seek(i)
  return f
 def log_message(self,*a):pass
import os,json,time
from pathlib import Path
root=Path.cwd()
D=Path(os.environ['D'])
os.chdir(D/'site')
class LocalServer(ThreadingHTTPServer):
 def handle_error(self,*args):
  if sys.exc_info()[0] not in (ConnectionResetError,BrokenPipeError):super().handle_error(*args)
s=LocalServer(('127.0.0.1',0),Quieter)
Thread(target=s.serve_forever,daemon=True).start()
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':800})
 errors=[]
 page.on('pageerror',lambda err:errors.append(str(err)))
 page.goto(f'http://127.0.0.1:{s.server_port}/')
 page.wait_for_function('v.readyState>0')
 info="""()=>({seconds:v.currentTime,width:v.videoWidth,duration:v.duration,rate:v.playbackRate,ended:v.ended,quality:v.getVideoPlaybackQuality().totalVideoFrames,dropped:v.getVideoPlaybackQuality().droppedVideoFrames,cues:v.textTracks[0].cues?.length,direct:link.href===v.currentSrc,overflow:document.documentElement.scrollWidth>innerWidth})"""
 report=dict(client='Chromium '+b.version,device='390x800 CSS pixels, local HTTP 206 simulation, no phone hardware',errors=errors)
 page.screenshot(path=str(D/'mobile.jpg'))
 t=time.monotonic()
 page.evaluate('v.play()')
 page.wait_for_function('v.ended',timeout=57000)
 report['elapsed']=time.monotonic()-t
 report['hd']=page.evaluate(info)
 print(report,flush=True)
 page.evaluate('v.currentTime=27.4;v.play()')
 page.wait_for_function('v.currentTime>27.55&&v.currentTime<29')
 page.click('button:nth-child(2)')
 page.wait_for_function('v.videoWidth===960&&!v.seeking&&v.currentTime>28')
 report['lite']=page.evaluate(info)
 page.evaluate('v.currentTime=37')
 page.wait_for_function('v.currentTime>37.2&&!v.seeking')
 page.click('button:nth-child(1)')
 page.wait_for_function('v.videoWidth===1600&&!v.seeking&&v.currentTime>37.4')
 report['back']=page.evaluate(info)
 print(report)
 assert not errors and report['hd']['cues']==20 and report['hd']['duration']==45
 for k in ['hd','lite','back']:assert report[k]['direct'] and not report[k]['overflow']
 (root/'review/playback.json').write_text(json.dumps(report,indent=2)+'\n')
 b.close()
