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
            'monitor.json','pair-kit.zip']},'mp4':partial('demo.mp4')}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--no-proxy-server','--disable-dev-shm-usage','--disable-gpu'])
    page=browser.new_page(viewport={'width':390,'height':844},has_touch=True)
    errors=[]
    page.on('pageerror',lambda err:errors.append(str(err)))
    page.goto(url)
    page.wait_for_function('video.readyState>=1 && data && data.length===216',timeout=7000)
    results['mobileWidth']=page.evaluate('document.documentElement.scrollWidth')
    assert results['mobileWidth']==390
    page.locator('#chapters button').nth(1).click()
    page.wait_for_function('now()>=47 && !video.paused',timeout=4000)
    page.locator('#play').click()
    page.screenshot(path='/tmp/hnd3/phone.jpg',full_page=True)
    pos=page.evaluate('now()')
    page.locator('#next').click()
    page.wait_for_function('x=>now()===x+1',arg=pos,timeout=4000)
    page.locator('#back').click()
    page.wait_for_function('x=>now()===x',arg=pos,timeout=4000)
    page.locator('#slow').click()
    assert page.evaluate('video.playbackRate')==.5
    page.locator('#slow').click()
    page.locator('#slow').click()
    page.locator('#slider').focus()
    page.keyboard.press('End')
    page.wait_for_function('now()===215 && video.paused',timeout=4000)
    for i in (2,3,0):
        page.locator('#chapters button').nth(i).click()
        page.wait_for_function('i=>now()>=starts[i] && now()<starts[i]+20 && !video.paused',arg=i,timeout=4000)
    page.set_viewport_size({'width':1160,'height':750})
    page.wait_for_function('now()>40')
    page.screenshot(path='/tmp/hnd3/desktop.jpg')
    page.wait_for_function('video.ended',timeout=14000)
    results['playedToEnd']=page.evaluate('video.currentTime')
    results['steppedFrame']=pos
    results['errors']=errors
    assert not errors and results['playedToEnd']==9
    browser.close()
Path('review/playback.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS time, seek, width, controls, byte checks')
