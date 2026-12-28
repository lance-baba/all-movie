"""File-only local playback smoke test. No sites or network access."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import json
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-background-networking'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 # Supply the three review files from memory. No HTTP server is opened.
 def serve(route):
  key=route.request.url.partition('https://longtake.test/')[2] or 'index.html'
  if key not in ('index.html','film.mp4','cover.jpg'):return route.abort()
  file=Path(key)
  if key!='film.mp4' or not route.request.headers.get('range'):
   return route.fulfill(path=str(file.resolve()))
  left,right=route.request.headers['range'].partition('=')[2].split('-')
  size=file.stat().st_size
  a=int(left);z=(int(right) if right else size-1)
  with file.open('rb') as stream:
   stream.seek(a);data=stream.read(z-a+1)
  route.fulfill(status=206,body=data,headers={'Content-Range':f'bytes {a}-{z}/{size}','Accept-Ranges':'bytes','Content-Type':'video/mp4'})
 page.route('**/*',serve)
 page.goto("https://longtake.test/")
 v=page.locator('video')
 page.wait_for_function('document.querySelector("video").readyState>=1',timeout=20000)
 def state():
  return v.evaluate('''v=>({time:v.currentTime,duration:v.duration,width:v.videoWidth,height:v.videoHeight,
   error:v.error?.message||null,overflow:document.body.scrollWidth-innerWidth,cssWidth:v.offsetWidth,
   played:[...Array(v.played.length)].map((_,i)=>[v.played.start(i),v.played.end(i)]),
   frames:v.getVideoPlaybackQuality().totalVideoFrames,drops:v.getVideoPlaybackQuality().droppedVideoFrames})''')
 data={'start':state()}
 assert state()['width']==960 and state()['height']==540
 v.evaluate('v=>{v.muted=true;v.playbackRate=1;return v.play()}')
 page.wait_for_function('document.querySelector("video").ended',timeout=70000)
 data['end']=state()
 assert state()['time']==45 and state()['error'] is None and len(state()['played'])==1
 for t in (19.5,29.5,41.1):
  v.evaluate('''(v,t)=>{v.currentTime=t}''',t)
  page.wait_for_function('!document.querySelector("video").seeking')
  data['seek '+str(t)]=state()
  assert abs(state()['time']-t)<.06
 for w,h in [(320,640),(390,844),(844,390),(1280,720)]:
  page.set_viewport_size(dict(width=w,height=h))
  data[str(w)]=state()
  assert state()['overflow']<=0 and state()['cssWidth']>=290
 assert not errors,errors
 print(data['end'])
 Path('review/playback.json').write_text(json.dumps(data,indent=2)+'\n')
 b.close()
