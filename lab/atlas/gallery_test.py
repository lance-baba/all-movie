from shoot import *
with sync_playwright() as pw:
 b=launch(pw)
 site=out/'site'
 p=b.new_page(viewport={'width':375,'height':812},has_touch=True)
 errors=[]
 p.on('pageerror',lambda e:errors.append(str(e)))
 p.route('https://local.invalid/*',lambda req:req.fulfill(path=site/req.request.url.split('/')[-1]))
 p.set_content('<base href="https://local.invalid/">'+(site/'index.html').read_text())
 p.wait_for_function('Array.from(document.images).every(a=>a.complete&&a.naturalWidth>0)')
 p.screenshot(path=str(out/'mobile-gallery.jpg'))
 for tag in profile['rooms']:
  assert p.locator(f'footer a[href="{tag}-1920.png"]').count()==1 and (site/f'{tag}-1920.png').is_file()
 for width in (375,1100):
  p.set_viewport_size({'width':width,'height':812})
  for name in profile['rooms']:
   p.tap(f'#scenes [value="{name}"]')
   for tag in ['main','close','reverse']:
    p.tap(f'#views [value="{tag}"]')
    p.wait_for_function('Array.from(document.images).every(a=>a.complete&&a.naturalWidth>0)')
    assert p.locator('#screen').get_attribute('src').endswith(f'{name}-{tag}.webp')
    assert p.locator('#open').get_attribute('href')==name+'.html'
    assert p.evaluate('document.body.scrollWidth<=innerWidth')
    for i in range(p.locator('#variants button').count()):
     p.locator('#variants button').nth(i).tap()
     p.wait_for_function('document.images[0].complete&&document.images[0].naturalWidth>0')
     assert p.locator('#variants button').nth(i).get_attribute('aria-pressed')=='true'
     p.locator('#variants button').nth(i).tap()
   p.tap('#play')
   p.wait_for_function('document.images[0].naturalWidth===432')
   p.tap('#play')
  print('gallery OK',width,flush=True)
 for width in (375,1100):
  v=b.new_page(viewport={'width':width,'height':812},has_touch=True)
  v.on('pageerror',lambda e:errors.append(str(e)))
  v.route('https://local.invalid/*',lambda req:req.fulfill(path=site/req.request.url.split('/')[-1]))
  v.goto('https://local.invalid/compare.html')
  seen=set()
  for j in range(12):
   v.wait_for_function('document.getElementById("marker").textContent==="A"')
   assert v.locator('.vote button').first.is_disabled() and v.evaluate('document.body.scrollWidth<=innerWidth')
   pair=[v.locator(tag).get_attribute('src').split('.')[0] for tag in ('#a','#b')]
   (scene,x),(alt,y)=[name.split('-') for name in pair]
   assert scene==alt
   view,mode=(x,y) if x in ['main','close'] else (y,x)
   assert view==('close' if mode=='aging' else 'main')
   seen.add((scene,mode))
   if width==375 and not j:v.screenshot(path=str(out/'mobile-compare.jpg'))
   v.tap('#frame')
   assert v.locator('#marker').inner_text()=='B'
   v.tap('#showA')
   v.locator('#note').fill('test-'+str(j))
   v.locator('.vote button').nth(j%3).tap()
  assert seen=={(id,k) for id in profile['rooms'] for k in ['gi','wet','air','aging']}
  assert v.locator('#done').is_visible() and len(v.locator('#record').input_value().splitlines())==14
  assert '看不出 4 次' in v.locator('#summary').inner_text()
  v.tap('#reset')
  v.wait_for_function('document.getElementById("marker").textContent==="A"')
  assert v.locator('#status').inner_text()=='1 / 12'
  v.close()
  print('paired comparison controls OK',width,flush=True)
 assert not errors,errors
 b.close()
