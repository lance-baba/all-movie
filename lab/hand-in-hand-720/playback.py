from playwright.sync_api import sync_playwright
from pathlib import Path
import json,sys
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 def serve(r):
  f=Path(r.request.url.split('key.test/')[1] or 'index.html')
  if f.name not in ['film.mp4','phone.mp4','cover.jpg','index.html']:return r.abort()
  if 'range' not in r.request.headers:return r.fulfill(path=str(f.resolve()))
  a,b=r.request.headers['range'].split('=')[1].split('-')
  n=f.stat().st_size
  a=int(a);b=int(b) if b else n-1
  r.fulfill(status=206,headers={'Content-Type':'video/mp4','Content-Range':f'bytes {a}-{b}/{n}','Accept-Ranges':'bytes'},body=f.read_bytes()[a:b+1])
 if len(sys.argv)==1:page.route('https://key.test/**',serve)
 page.goto(sys.argv[1] if len(sys.argv)>1 else 'https://key.test/')
 v=page.locator('video')
 def ready():page.wait_for_function('document.querySelector("video").readyState>=1',timeout=40000)
 def state():return v.evaluate('v=>[v.currentTime,v.duration,v.videoWidth,v.videoHeight,v.error?.message,document.body.scrollWidth,innerWidth]')
 ready()
 data={'start':state()}
 assert state()[2]==720
 page.get_by_text('从头播放').click()
 page.wait_for_function('document.querySelector("video").ended',timeout=60000)
 data['end']=state()
 assert state()[0]==22 and state()[4] is None
 v.evaluate('v=>v.currentTime=4.5')
 page.wait_for_function('!document.querySelector("video").seeking')
 print('seek',state(),flush=True)
 for w,h in [(320,640),(390,844),(844,390)]:
  page.set_viewport_size(dict(width=w,height=h))
  data[str(w)]=state()
  assert state()[5]<=w
 for name,t in [('看挂袋动作',5.4),('看结尾',12.2),('从头播放',0)]:
  page.get_by_text(name).click()
  page.wait_for_function('!document.querySelector("video").seeking')
  data[name]=state()
  assert abs(state()[0]-t)<.65
 page.set_viewport_size(dict(width=390,height=844))
 assert page.locator('#post').text_content().strip()==Path('post.txt').read_text().strip()
 page.context.grant_permissions(['clipboard-write','clipboard-read'])
 page.get_by_text('复制文案').click()
 page.wait_for_function("document.querySelector('#copy').textContent=='已复制'")
 assert page.evaluate("navigator.clipboard.readText()")==Path('post.txt').read_text().strip()
 data['caption_copy']=True
 page.locator('summary').click()
 assert page.locator('details').get_attribute('open') is not None
 page.evaluate("window.scrollTo(0,0)")
 page.screenshot(path="review/phone.png",full_page=True)
 assert not errors,errors
 print(data)
 Path('review/playback.json').write_text(json.dumps(data,indent=2))
 b.close()
