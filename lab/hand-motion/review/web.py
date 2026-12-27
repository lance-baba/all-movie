"""Non-visual Chromium integration checks on the private preview service."""
import sys, json, hashlib, urllib.request
from pathlib import Path
from playwright.sync_api import sync_playwright
url=sys.argv[1].rstrip('/')+'/'
opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
def check(name):
    with opener.open(url+name,timeout=15) as r:
        data=r.read()
        assert r.status==200 and data==Path(name or 'index.html').read_bytes()
        return hashlib.sha256(data).hexdigest()
def partial(name):
    req=urllib.request.Request(url+name,headers={'Range':'bytes=128-139'})
    with opener.open(req,timeout=15) as r:
        assert r.status==206 and r.read()==Path(name).read_bytes()[128:140]
        return r.headers['Content-Range']
results={'environment':'headless Chromium / Linux, simulated phone size, no physical iOS review',
         'assets':{name:check(name) for name in ['', 'demo.mp4','poster.jpg','viewer.js','style.css',
            'motions.bin','catalog.json','hand-motion-kit.zip']},'mp4':partial('demo.mp4')}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--no-proxy-server','--disable-dev-shm-usage','--disable-gpu'])
    page=browser.new_page(viewport={'width':390,'height':844},has_touch=True)
    errors=[]
    page.on('pageerror',lambda err:errors.append(str(err)))
    page.goto(url)
    page.wait_for_selector('#actions button',timeout=6000)
    page.wait_for_function('movie.readyState>=1')
    page.screenshot(path='/tmp/hnd/phone.jpg',full_page=True)
    results['mobileWidth']=page.evaluate('document.documentElement.scrollWidth')
    assert results['mobileWidth']==390
    page.locator('#chapters button').nth(1).click()
    page.wait_for_function('movie.currentTime>4.2 && !movie.paused')
    page.locator('#chapters button').nth(2).click()
    page.wait_for_function('movie.currentTime>8.2 && !movie.paused')
    page.locator('#chapters button').first.click()
    page.wait_for_function('movie.currentTime<1.3 && !movie.paused')
    assert page.locator('#actions button').count()==8
    for button in page.locator('#actions button').all():
        button.click()
        page.locator('#version').select_option('p3')
        assert page.locator('#name').inner_text()==button.inner_text()
    page.locator('#flip').click()
    assert '左手' in page.locator('#flip').inner_text()
    page.locator('#speed').click()
    page.locator('#play').click()
    page.wait_for_function('u>.48')
    page.set_viewport_size({'width':1160,'height':750})
    page.screenshot(path='/tmp/hnd/desktop.jpg')
    page.wait_for_function('movie.ended',timeout=20000)
    results['playedToEnd']=page.evaluate('movie.currentTime')
    results['seek']=[4,8,0]
    results['actions']=8
    results['errors']=errors
    assert not errors and results['playedToEnd']==12
    browser.close()
Path('review/playback.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS time, seek, width, controls, byte checks')
