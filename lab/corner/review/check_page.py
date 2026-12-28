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
 for lang in ['zh-CN','en']:
  assert page.locator('html').get_attribute('lang')==lang
  for w,h in [(320,640),(390,844),(844,390),(1248,864)]:
   page.set_viewport_size(dict(width=w,height=h))
   assert page.evaluate('document.body.scrollWidth<=innerWidth'),w
   waitload('#photo')
   if w==390:
    waitload('#pair img')
    page.screenshot(path='/workspace/scratch/corner/page'+lang+'.png')
  page.locator('#lang').click()
 page.set_viewport_size({'width':390,'height':844})
 for place in ['parcel','fruit']:
  page.locator('#'+place).click()
  for btn,state in [('clean','empty'),('en','en'),('cn','hero')]:
   page.locator('#'+btn).click()
   waitload('#photo')
   assert page.locator('#photo').get_attribute('src')=='views/'+place+'-'+state+'.jpg'
  page.locator('#wide').click()
  for f in ['hero','en','empty','v2','en2','before','v3','v4','v5','v7','v6']:
   waitload('#full')
   assert page.locator('#full').get_attribute('src')=='views/'+place+'-'+f+'.jpg'
   assert page.locator('#source').get_attribute('href').endswith('views/'+place+'-'+f+'.jpg')
   wh=page.locator('#full').evaluate('t=>[t.naturalWidth,t.naturalHeight]')
   assert wh==([2560,1280] if f in ['hero','en','empty'] else [1080,1920])
   page.locator('#next').click()
  page.locator('#quit').click()
  page.locator('#pair button').first.click()
  waitload('#full')
  assert 'v3.jpg' in page.locator('#full').get_attribute('src')
  page.keyboard.press('ArrowRight')
  waitload('#full')
  assert 'v4.jpg' in page.locator('#full').get_attribute('src')
  page.keyboard.press('Escape')
  page.locator('#tiles button').last.click()
  waitload('#full')
  page.locator('#quit').click()
  print(place,flush=True)
 page.locator('#swap').click()
 assert page.locator('#photo').get_attribute('src')=='views/parcel-hero.jpg'
 assert not errors,errors
 b.close();print('PASS 22')
