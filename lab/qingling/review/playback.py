"""Local smoke test. Play through each media file at 1x in desktop Chromium."""
from pathlib import Path
from playwright.sync_api import sync_playwright
import hashlib,os,threading,http.server,functools,sys,time,json,re
d=Path(os.environ['D'])
mock='--mock' in sys.argv
path=d/('mock' if mock else 'site')
class Handler(http.server.SimpleHTTPRequestHandler):
 def log_message(self,*args):pass
 def handle(self):
  try:super().handle()
  except (BrokenPipeError,ConnectionResetError):pass
 def send_head(self):
  rng=self.headers.get("Range")
  file=Path(self.translate_path(self.path))
  if rng and file.suffix=='.mp4':
   n=file.stat().st_size
   match=re.fullmatch(r'bytes=([0-9]+)-([0-9]*)',rng)
   first=int(match[1]);last=min(int(match[2] or n-1),n-1)
   self.send_response(206)
   self.send_header('Accept-Ranges','bytes')
   self.send_header('Content-Range',f'bytes {first}-{last}/{n}')
   self.send_header('Content-Length',str(last-first+1))
   self.send_header('Content-Type','video/mp4');self.end_headers()
   f=file.open('rb');f.seek(first);self.count=last-first+1
   return f
  return super().send_head()
 def copyfile(self,f,out):
  if not hasattr(self,'count'):return super().copyfile(f,out)
  left=self.count
  while left>0:
   data=f.read(min(64*1024,left))
   if not data:break
   out.write(data);left-=len(data)
srv=http.server.ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Handler,directory=str(path)))
threading.Thread(target=srv.serve_forever,daemon=True).start()
base=f'http://127.0.0.1:{srv.server_port}/'
report={}
with sync_playwright() as pl:
 b=pl.chromium.launch(headless=True,executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
 report['chromium']=b.version
 errors=[]
 for width in [390,320,1440]:
  page=b.new_page(viewport={'width':width,'height':890},has_touch=True,is_mobile=width<500)
  page.on('pageerror',lambda e:errors.append(str(e)))
  page.on('response',lambda r:errors.append(r.url) if r.status>399 else None)
  page.goto(base)
  page.screenshot(path=str(d/('ui'+str(width)+'.jpg')),quality=90)
  print(width,page.evaluate("document.querySelector('video').canPlayType('video/mp4; codecs=\u0022avc1.64001f\u0022')"),flush=True)
  for key in 'aba':
   page.locator('[data-id='+key+']').tap()
   page.wait_for_function('film.readyState>=1',timeout=8000)
   assert page.url.endswith('#'+key) and page.locator('#direct').get_attribute('href')==key+'.mp4'
   assert page.evaluate('document.documentElement.scrollWidth')==width
   assert page.evaluate('film.paused&&film.currentTime==0')
   assert page.evaluate('film.currentSrc').endswith(key+'.mp4')
   assert page.evaluate('film.poster').endswith(key+'.jpg')
   page.locator('#start').tap()
   page.wait_for_function('film.currentTime>.13&&!film.paused&&film.controls',timeout=8000)
   page.evaluate('film.currentTime=film.duration*.69')
   page.wait_for_function('!film.seeking&&film.currentTime>film.duration*.67',timeout=8000)
  page.goto(base+'?enter#b')
  page.wait_for_function("film.readyState>=1&&film.currentSrc.endsWith('/b.mp4')&&film.paused")
  assert not errors,errors
  report.setdefault('switch_seek_hash_layout_px',[]).append(width)
  print(width,'PASS',flush=True)
  if width==390 and not mock:
   for key,seconds in [('b',18),('a',16)]:
    page.locator('[data-id='+key+']').tap()
    page.wait_for_function('film.readyState>=1')
    assert page.evaluate('film.duration')==seconds
    t=time.monotonic()
    page.locator('#start').tap()
    page.wait_for_function('film.ended',timeout=28000)
    rec=page.evaluate('''()=>{const q=film.getVideoPlaybackQuality();return {width:film.videoWidth,height:film.videoHeight,frames:q.totalVideoFrames,dropped:q.droppedVideoFrames,duration:film.duration,speed:film.playbackRate,muted:film.muted,error:film.error}}''')
    rec['sha256']=hashlib.sha256((path/(key+'.mp4')).read_bytes()).hexdigest()
    rec['elapsed']=round(time.monotonic()-t,3);report[key]=rec
    print(key,rec,flush=True)
    assert not rec['error'] and rec['width']==1280 and rec['speed']==1 and not rec['muted'] and rec['frames']>=seconds*24-1
    page.locator('#start').tap()
    page.wait_for_function('film.currentTime<1&&!film.paused')
  page.close()
 b.close()
srv.shutdown()
assert not errors,errors
if not mock:
 report['scope']='Automated local playback and touch emulation. No physical iPhone or human review.'
 Path('review/playback.json').write_text(json.dumps(report,indent=2)+'\n')
