import sys,os
from pathlib import Path
from playwright.sync_api import sync_playwright
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from threading import Thread
import contextlib
class Server(SimpleHTTPRequestHandler):
 def log_message(self,*a):pass
result=Path('/workspace/scratch/two-oranges')
os.chdir(Path(__file__).resolve().parents[1])
if len(sys.argv)>1:url=sys.argv[1]
else:
 srv=ThreadingHTTPServer(('127.0.0.1',0),Server)
 Thread(target=srv.serve_forever,daemon=True).start()
 url='http://127.0.0.1:%d/'%srv.server_port
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,reduced_motion='reduce',locale='zh-CN')
 errors=[]
 page.on('pageerror',lambda err:errors.append(str(err)))
 page.on('response',lambda r:errors.append(str(r.status)+' '+r.url) if r.status>=400 else None)
 page.goto(url)
 def image(sel,w=1080,h=1920):
  page.wait_for_function('([s,w,h])=>{const im=document.querySelector(s);return im.complete&&im.naturalWidth===w&&im.naturalHeight===h}',arg=[sel,w,h],timeout=18000)
 def click(sel):page.locator('#'+sel).click()
 for lang in ['zh','en','clean']:
  click(lang)
  for w,h in [(320,640),(390,844),(844,390),(1280,900),(390,844)]:
   page.set_viewport_size(dict(width=w,height=h))
   image('#photo')
   assert page.evaluate('document.body.scrollWidth<=innerWidth'),w
   if w in [390,1280]:page.screenshot(path=str(result/f'page-{lang}-{w}.png'))
   print(lang,w,round(page.locator('#next').evaluate('x=>x.getBoundingClientRect().bottom')),flush=True)
  for n in range(1,10):
   image('#photo')
   assert page.locator('#photo').get_attribute('src')==f'views/{lang}{n}.jpg'
   assert page.locator('#zoom').get_attribute('href').endswith(f'views/{lang}{n}.jpg')
   assert page.locator('#hear').is_visible()==(lang!='clean' and n<9)
   if lang=='en' and n<9:
    click('hear')
    page.wait_for_function('!say.paused&&say.currentTime>0&&say.readyState>=2',timeout=12000)
    assert page.evaluate('say.src').endswith(f'audio/{n}.mp3')
   if n==9:page.screenshot(path=str(result/f'page-{lang}-9.png'))
   if n==2:page.keyboard.press('ArrowRight')
   else:click('next' if n%2 else 'turn')
   assert page.evaluate('say.paused')
  assert page.locator('#count').text_content()=='01 / 09'
 for k in range(1,9):
  sel=f'figure:nth-child({k}) '
  card=page.locator(sel+'img')
  card.scroll_into_view_if_needed()
  image(sel+'img',1920,960)
  ctrl=page.locator(sel+'button')
  if k==6:assert ctrl.is_disabled();continue
  prev=card.get_attribute('src')
  ctrl.click()
  image(sel+'img',1920,960)
  assert card.get_attribute('src')!=prev
 page.goto(url+'?lang=en&p=6');image('#photo')
 assert page.locator('html').get_attribute('lang')=='en'
 assert page.locator('#photo').get_attribute('src')=='views/en6.jpg'
 cdp=page.context.new_cdp_session(page)
 for kind,points in [("touchStart",[dict(x=275,y=300)]),("touchMove",[dict(x=90,y=310)]),("touchEnd",[])]:cdp.send("Input.dispatchTouchEvent",dict(type=kind,touchPoints=points))
 page.wait_for_function("i===6",timeout=3000)
 assert page.locator('#photo').get_attribute('src')=='views/en7.jpg'
 click('clean');image('#photo')
 assert page.locator('#photo').get_attribute('src')=='views/clean7.jpg'
 assert not errors,errors
 print('PASS 27 frames, 8 voices, 8 places, language links and swipe',flush=True)
 b.close()
