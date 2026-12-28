from pathlib import Path
from playwright.sync_api import sync_playwright
import json
with sync_playwright() as p:
 b=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 page=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 def serve(r):
  file=Path(r.request.url.split('key.test/')[1] or 'index.html')
  if file.name not in ['cover.jpg','index.html','film.mp4']:return r.abort()
  if file.name=='film.mp4' and not Path('review/decode.json').exists():return r.abort()
  return r.fulfill(path=str(file.resolve()))
 page.route('https://key.test/**',serve)
 page.add_init_script('Object.defineProperty(navigator, "clipboard", {value: {writeText: async str => {window.copied=str}}});')
 page.goto('https://key.test/')
 page.locator('summary').click()
 page.locator('#copy').click()
 page.wait_for_function('window.copied != null')
 assert page.evaluate('window.copied')==Path('post.txt').read_text().strip()
 assert page.locator('#copy').inner_text()=='已复制'
 page.evaluate("() => {navigator.clipboard.writeText = async str => {throw Error('disabled')}}")
 page.locator('#copy').click()
 page.wait_for_function('document.getSelection().toString().length>0')
 assert page.evaluate("document.getSelection().toString()")==Path('post.txt').read_text().strip()
 assert page.locator('a[download]').get_attribute('href')=='film.mp4'
 info={'copy_payload':True,'selection_on_denial':True}
 for w,h in [(320,640),(390,844),(844,390)]:
  page.set_viewport_size(dict(width=w,height=h))
  widths=page.evaluate('[document.body.scrollWidth, innerWidth]')
  assert widths[0]<=w
  info[w]=widths
  if w==390:
   page.locator('summary').click()
   page.evaluate('scrollTo(0,0)')
   page.screenshot(path='review/phone.png')
 Path('review/controls.json').write_text(json.dumps(info,indent=2))
 print(info)
 b.close()
