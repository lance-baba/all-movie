"""Mobile viewport playback checks on the signed-in environment's existing review server."""
from pathlib import Path
import sys,os,json,hashlib,urllib.request
from playwright.sync_api import sync_playwright
root=sys.argv[1].rstrip('/')+'/'
opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
def hashbytes(data):return hashlib.sha256(data).hexdigest()
results=dict(assets={},environment='Headless Chromium on Linux, 390x844 viewport, not iOS hardware')
for f in ('','cover.jpg','CREDITS.md','zh.srt','film.mp4'):
    with opener.open(root+f,timeout=45) as r:
        h=hashbytes(r.read())
        assert r.status==200 and h==hashbytes(Path(f or 'index.html').read_bytes())
        results['assets'][f]=h
for f in ('download.mp4','film.mp4'):
    with opener.open(urllib.request.Request(root+f,headers={'Range':'bytes=99-499'})) as r:
        assert r.status==206 and r.read()==Path('film.mp4').read_bytes()[99:500]
        results[f]=r.headers['Content-Range']
        if f.startswith('download'):assert 'attachment' in r.headers['Content-Disposition']
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu','--no-proxy-server'])
    page=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
    errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
    page.goto(root,wait_until='domcontentloaded')
    page.wait_for_function('video.readyState>=1',timeout=15000)
    assert page.evaluate('document.body.scrollWidth <= 390')
    assert page.evaluate('video.duration')==540
    page.screenshot(path='/tmp/e2/phone.png')
    results['starts']=[]
    for i,t in [(0,0),(1,79),(2,166),(3,259),(4,346),(5,405),(6,459)]:
        page.locator('button').nth(i).tap()
        page.wait_for_function('t=>video.currentTime>t+.25 && video.currentTime<t+3 && !video.paused && !video.seeking',arg=t,timeout=12000)
        results['starts'].append(page.evaluate('video.currentTime'))
        assert page.locator('[aria-current]').get_attribute('data-start')==str(t)
    page.set_viewport_size({'width':1080,'height':800})
    page.evaluate('video.currentTime=537.75')
    page.wait_for_function('video.ended',timeout=13000)
    results['playedToEnd']=page.evaluate('video.currentTime')
    results['errors']=errors
    assert not errors and results['playedToEnd']==540 and page.locator('#notice').is_hidden()
    browser.close()
Path('review/playback.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS chapter playback, download hashes, byte ranges and end')
