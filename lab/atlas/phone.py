"""Mobile WebGL controls in offline Chromium. Real device speed is a separate test."""
from shoot import *
with sync_playwright() as pw:
 b=launch(pw)
 for id in sys.argv[1:] or profile['rooms']:
  page=b.new_page(viewport={'width':375,'height':812},has_touch=True)
  page.context.set_offline(True)
  errors=[]
  page.on('pageerror',lambda e:errors.append(str(e)))
  page.on('console',lambda m:errors.append(m.text[:300]) if m.type=='error' else None)
  page.set_default_timeout(160000)
  page.set_content(build(id))
  page.wait_for_function('!!window.draw')
  assert page.evaluate('document.body.scrollWidth<=375 && document.querySelector("canvas").width===720')
  page.screenshot(path=str(out/f'{id}-mobile.jpg'))
  for nav,val in [('view','close'),('mode','aging')]:
   el=page.locator(f'#{nav} button[value="{val}"]')
   el.tap()
   assert el.get_attribute('aria-pressed')=='true'
  if id=='works':
   page.tap('#play')
   page.wait_for_function('document.querySelector("input").value>0.05 && document.querySelector("input").value!=2.64')
   page.tap('#play')
  assert not errors,errors
  print(id,'mobile OK',flush=True)
  page.close()
 b.close()
