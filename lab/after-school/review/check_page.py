import sys
from pathlib import Path
from playwright.sync_api import sync_playwright
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,reduced_motion='reduce')
 errors=[]
 page.on('pageerror',lambda err:errors.append(str(err)))
 page.on('response',lambda r:errors.append(str(r.status)+' '+r.url) if r.status>=400 else None)
 if len(sys.argv)==1:
  def serve(route):
   f=Path(route.request.url.partition("gallery.test/")[2] or "index.html")
   if f==Path("index.html") or f in Path("views").glob("*.jpg"):route.fulfill(path=str(f.resolve()))
   else:route.abort()
  page.route("https://gallery.test/**",serve)
 page.goto(sys.argv[1] if len(sys.argv)>1 else "https://gallery.test/")
 def waitload(item):
  page.wait_for_function('(item)=>{let img=document.querySelector(item);return img.complete && img.naturalWidth>0}',arg=item,timeout=15000)
 for w,h in [(320,640),(390,844),(844,390),(1248,864)]:
  page.set_viewport_size(dict(width=w,height=h))
  assert page.evaluate('document.body.scrollWidth<=innerWidth'),w
  waitload('#photo')
  if w==390:page.screenshot(path='/workspace/scratch/school/page.png')
 page.set_viewport_size({'width':390,'height':844})
 for i,t in enumerate(['school','stop','mall','sea','dunes','snow']):
  page.locator('#place button').nth(i).click()
  for id in ('clean','actors'):
   page.locator('#'+id).click()
   waitload('#photo')
   assert t+'-' in page.locator('#photo').get_attribute('src')
  page.locator('#wide').click()
  for slug in ['hero','empty','v2','v3','v4','v5']:
   waitload('#full')
   assert t+'-'+slug in page.locator('#full').get_attribute('src')
   page.locator('#next').click()
  page.locator('#close').click()
  print(t,flush=True)
 for i in range(4):
  page.locator('#people button').nth(i).click()
  waitload('#full');page.locator('#next').click(); waitload('#full');page.locator('#close').click()
 assert not errors,errors
 b.close();print('PASS 36 + 8')
