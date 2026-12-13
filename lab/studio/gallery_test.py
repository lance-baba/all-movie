import sys
from pathlib import Path
from shoot import launch,sync_playwright,out
with sync_playwright() as pw:
 b=launch(pw)
 p=b.new_page(viewport={'width':375,'height':812},has_touch=True)
 errors=[]
 site=out/'site'
 p.on('pageerror',lambda e:errors.append(str(e)))
 p.route('https://local.invalid/*',lambda r:r.fulfill(path=site/r.request.url.split('/')[-1]))
 p.set_content('<base href="https://local.invalid/">'+(site/'index.html').read_text())
 p.screenshot(path=str(out/'phone-gallery.jpg'))
 for width in [375,1100]:
  p.set_viewport_size({'width':width,'height':821})
  for x in p.locator('#places button').all():
   x.tap()
   for k in ['toggle','reset','close','reverse','motion','reset']:
    p.tap('#'+k)
    p.wait_for_function('Array.from(document.images).every(im=>im.complete&&im.naturalWidth>0)')
    assert p.evaluate('document.body.scrollWidth<=innerWidth')
    assert (site/p.locator('#enter').get_attribute('href').split('?')[0]).exists()
  print(width,'gallery OK')
 assert not errors,errors
 b.close()
