"""Monitor the local file's browser media clock through 20 seconds of continuous playback."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import json
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=browser.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 def serve(r):
  f=Path(r.request.url.split('key.test/')[1] or 'index.html')
  if f.name not in ['film.mp4','phone.mp4','cover.jpg','index.html']:return r.abort()
  if 'range' not in r.request.headers:return r.fulfill(path=str(f.resolve()))
  a,b=r.request.headers['range'].split('=')[1].split('-')
  n=f.stat().st_size
  a=int(a);b=int(b) if b else n-1
  r.fulfill(status=206,headers={'Content-Type':'video/mp4','Content-Range':f'bytes {a}-{b}/{n}','Accept-Ranges':'bytes'},body=f.read_bytes()[a:b+1])
 page.route('https://key.test/**',serve)
 page.goto('https://key.test/')
 page.wait_for_function('document.querySelector("video").readyState >= 1')
 page.locator('video').evaluate("v=>v.preload='auto'")
 page.wait_for_function("document.querySelector('video').readyState==4",timeout=20000)
 page.wait_for_timeout(850)
 page.screenshot(path='review/offline.jpg',quality=89)
 page.locator('video').evaluate('''v=>{
   window.ticks=[]; v.muted=true; v.playbackRate=1;
   const stamp=(timestamp,m)=>{
     window.ticks.push([m.mediaTime,Math.round(timestamp),m.presentedFrames]);
     v.requestVideoFrameCallback(stamp)
   };
   v.requestVideoFrameCallback(stamp);
   return v.play();
 }''')
 page.wait_for_function('document.querySelector("video").ended',timeout=35000)
 data=page.locator('video').evaluate('''v=>{
   const q=v.getVideoPlaybackQuality();
   return {local:true, preloaded:true, muted:v.muted, width:v.videoWidth,rate:v.playbackRate, ended:v.currentTime, error:v.error?.message,
   total:q.totalVideoFrames,dropped:q.droppedVideoFrames,callbacks:window.ticks.length,
   first:window.ticks[0],last:window.ticks[window.ticks.length-1]};
 }''')
 assert data['rate']==1 and data['ended']==20 and data['width']==720 and not data.get('error')
 print(data)
 page.locator('video').evaluate('v=>v.currentTime=7.292')
 page.wait_for_function('document.querySelector("video").readyState>=2&&!document.querySelector("video").seeking')
 page.screenshot(path='review/phone-frame.jpg',quality=94)
 page.locator('video').evaluate('v=>{v.src="phone.mp4";v.load()}')
 page.wait_for_function('document.querySelector("video").readyState>=1')
 data['small']=page.locator('video').evaluate('v=>[v.videoWidth,v.videoHeight,v.duration]')
 assert data['small']==[360,640,20]
 Path('review/preloaded.json').write_text(json.dumps(data,indent=2)+'\n')
 browser.close()
