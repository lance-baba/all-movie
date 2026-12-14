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
  page.wait_for_function("player.readyState>=1 && player.currentSrc.endsWith('/07.mp4') && player.paused",timeout=10000)
  assert page.evaluate('player.duration')==30 and page.evaluate('player.controls&&player.playsInline')
  assert page.evaluate('document.documentElement.scrollWidth')==width
  assert page.locator('nav a').get_attribute('href')=='07.mp4'
  assert page.locator('#retry').is_hidden()
  page.evaluate("player.play()")
  page.wait_for_function("player.currentTime>.13&&!player.paused",timeout=6000)
  for s in [23.72,4.31,18.5,29.5]:
   page.evaluate('s=>{player.currentTime=s}',s)
   page.wait_for_function('s=>!player.seeking&&Math.abs(s-player.currentTime)<.45',arg=s,timeout=6000)
  assert not errors,errors
  print(width,'PASS',flush=True)
  report.setdefault('seek_layout_px',[]).append(width)
  if width==390:
   page.reload()
   page.wait_for_function("player.readyState>=1")
   t=time.monotonic()
   page.evaluate('player.play()')
   page.wait_for_function("player.ended",timeout=43000)
   rec=page.evaluate('''()=>{const q=player.getVideoPlaybackQuality();return {width:player.videoWidth,height:player.videoHeight,frames:q.totalVideoFrames,dropped:q.droppedVideoFrames,duration:player.duration,speed:player.playbackRate,muted:player.muted,error:player.error}}''')
   rec['sha256']=hashlib.sha256((path/'07.mp4').read_bytes()).hexdigest()
   rec['elapsed']=round(time.monotonic()-t,3)
   report['07']=rec
   print(rec,flush=True)
   assert not rec['error'] and rec['width']==1280 and rec['speed']==1 and not rec['muted'] and rec['frames']>=719
   page.evaluate('player.play()')
   page.wait_for_function('player.currentTime<1&&!player.paused')
  page.close()
 b.close()
srv.shutdown();srv.server_close()
assert not errors,errors
report['scope']='Local Chromium automatic playback and touch emulation. No iPhone or human review.'
if mock:
 report['content']='SMPTE test bars with original sound, for player checks only'
 (d/'mock-results.json').write_text(json.dumps(report,indent=2)+'\n')
else:Path('review/playback.json').write_text(json.dumps(report,indent=2)+'\n')
