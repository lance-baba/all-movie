"""Smoke checks in a touch-enabled Chromium viewport, not physical devices."""
from shoot import *
from build import root
with sync_playwright() as pw:
 b=launch(pw)
 page=b.new_page(viewport={'width':375,'height':812},has_touch=True)
 page.context.set_offline(True)
 errors=[]
 page.on('pageerror',lambda e: errors.append(str(e)))
 for road in [False,True]:
  page.set_content(build(road))
  page.wait_for_function('!!window.draw',timeout=60000)
  page.screenshot(path=str(out/('mobile-road.jpg' if road else 'mobile-room.jpg')))
  assert page.evaluate('document.body.scrollWidth<=375 && document.querySelector("canvas").width===768')
  for nav,val in [('scene','tunnel' if road else 'pump'),('view','close'),('mode','glass' if road else 'torch')]:
   el=page.locator(f'#{nav} button[value="{val}"]')
   el.tap(timeout=60000)
   assert el.get_attribute('aria-pressed')=='true'
  page.tap('#play')
  page.wait_for_function('document.querySelector("input").value > 0.1 && document.querySelector("input").value!=2.64',timeout=60000)
  page.tap('#play')
  print('mobile controls',road,errors,flush=True)
  assert not errors
  page.goto('about:blank')
 b.close()
