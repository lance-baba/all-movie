"""Local/online mobile layout, zoom, buttons, wraparound, source links, download."""
from pathlib import Path
from playwright.sync_api import sync_playwright
import hashlib,sys,os,json,zipfile
base=sys.argv[1] if len(sys.argv)>1 else "https://studio.test/parking/"
online=len(sys.argv)>1
partial='QUICK' in os.environ
dest=Path(os.environ['D'])
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=browser.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,accept_downloads=True)
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 if not online:
  def serve(r):
   file=Path(r.request.url.split('/parking/')[1] or 'index.html')
   if not (file==Path('index.html') or file.parent==Path('views') and file.suffix=='.jpg'):return r.abort()
   if not file.is_file():return r.abort()
   r.fulfill(path=str(file.resolve()))
  page.route(base+'**',serve)
 page.goto(base,wait_until='domcontentloaded',timeout=55000)
 def ready(sel):
  page.wait_for_function('s=>{let p=document.querySelector(s);return p.complete&&p.naturalWidth>0}',arg=sel,timeout=20000)
 ready('#hatch img')
 device={}
 for w,h in [(320,640),(390,844),(844,390),(1280,880)]:
  page.set_viewport_size({'width':w,'height':h})
  sizes=page.evaluate('[document.documentElement.scrollWidth,innerWidth]')
  print(w,sizes,flush=True)
  assert sizes[0]<=sizes[1]
  device[w]=sizes[0]
  if w==390:page.screenshot(path=str(dest/'phone.png'))
  if w==1280:page.screenshot(path=str(dest/'desktop.png'))
 page.set_viewport_size(dict(width=390,height=844))
 if partial:
  page.locator('#hatch .frame').click()
  ready('#large')
  page.screenshot(path=str(dest/'zoom.png'))
  browser.close()
  raise SystemExit(0)
 for zone in ['hatch','cargo']:
  for button in page.locator('#'+zone+' button').all():
   k=button.get_attribute('data-view')
   button.click()
   ready('#'+zone+' img')
   assert page.locator('#'+zone+' img').get_attribute('src').endswith('/'+k+'.jpg')
   assert page.locator('#'+zone+' button[aria-pressed=true]').count()==1
 page.locator('#hatch .frame').click()
 seen=set()
 for i in range(18):
  ready('#large')
  current=page.locator('#large').get_attribute('src')
  assert page.locator('#original').get_attribute('href').endswith(current)
  assert page.locator('#large').evaluate('e=>e.naturalWidth')>=720
  seen.add(current.rsplit('/',1)[-1])
  page.locator('#next').click()
 assert seen=={f.name for f in Path('views').glob('*.jpg')} and len(seen)==18
 page.locator('#prev').click()
 assert page.locator('#count').inner_text()=='3 / 18'
 page.locator('#close').click()
 page.locator('#portrait figure').first.scroll_into_view_if_needed()
 page.locator('#portrait .frame').first.click()
 ready('#large')
 assert page.locator('#large').get_attribute('src').endswith('vertical.jpg')
 page.keyboard.press('Escape')
 if online:
  with page.expect_download(timeout=60000) as download:
   page.locator('.zip').click()
  assert sha(download.value.path())==sha(Path('parking.zip'))
 assert not errors,errors
 print('PASS 8 switches, all pictures, close, previous, 18 unique originals, mobile layouts, download online')
 report=dict(widths=device,pictures=sorted(seen),url='online' if online else 'local',errors=errors)
 Path('review/'+report['url']+'.json').write_text(json.dumps(report,indent=2))
 browser.close()
