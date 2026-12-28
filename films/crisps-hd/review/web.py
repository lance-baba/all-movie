"""Mobile viewport playback checks on the signed-in environment's existing review server."""
from pathlib import Path
import sys,os,json,hashlib,urllib.request
from playwright.sync_api import sync_playwright
root=sys.argv[1].rstrip('/')+'/'
opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
def hashbytes(data):return hashlib.sha256(data).hexdigest()
results=dict(assets={},environment='Headless Chromium on Linux, 390x844 viewport, not iOS hardware')
for f in ('','cover.jpg','CREDITS.md','zh.srt','film.mp4','shots.jpg','lines.txt','motion.mp4'):
    with opener.open(root+f,timeout=45) as r:
        h=hashbytes(r.read())
        assert r.status==200 and h==hashbytes(Path({'shots.jpg':'review/cuts.jpg','lines.txt':'review/lines.txt'}.get(f,f or 'index.html')).read_bytes())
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
    assert page.evaluate('video.duration')==300
    page.screenshot(path=str(Path(os.getenv('B','/tmp/c5hd'))/'phone.png'))
    results['starts']=[]
    for i,t in [(0, 0), (1, 18), (2, 63), (3, 93), (4, 136), (5, 157), (6, 223), (7, 258)]:
        page.locator('button').nth(i).tap()
        page.wait_for_function('t=>video.currentTime>t+.25 && video.currentTime<t+3 && !video.paused && !video.seeking',arg=t,timeout=12000)
        results['starts'].append(page.evaluate('video.currentTime'))
        assert page.locator('[aria-current]').get_attribute('data-start')==str(t)
    results['moves']=[]
    for j,t in enumerate([92.6,103.1,116,124,171,291.4]):
        page.locator('.jumps a').nth(j).tap()
        page.wait_for_function('t=>video.currentTime>=t && video.currentTime<t+3 && !video.paused && !video.seeking',arg=t,timeout=12000)
        results['moves'].append(page.evaluate('video.currentTime'))
        page.wait_for_timeout(550)
    assert page.evaluate('video.videoWidth===1280 && video.videoHeight===720')
    page.set_viewport_size({'width':1080,'height':800})
    page.evaluate("location.hash='195'")
    page.wait_for_function('video.currentTime>=195 && video.currentTime<198 && !video.seeking',timeout=6000)
    results['directSeek']=page.evaluate('video.currentTime')
    page.evaluate('video.currentTime=297.75')
    page.wait_for_function('video.ended',timeout=13000)
    results['playedToEnd']=page.evaluate('video.currentTime')
    results['errors']=errors
    assert not errors and results['playedToEnd']==300 and page.locator('#notice').is_hidden()
    page.goto(root+'#116',wait_until='domcontentloaded')
    page.wait_for_function('video.readyState >= 1 && Math.abs(video.currentTime-116)<.12 && !video.seeking')
    results['sofaEntry']=page.evaluate('video.currentTime')
    page.goto(root+'motion.mp4',wait_until='domcontentloaded')
    page.wait_for_function("document.querySelector('video').readyState>=1")
    clip=page.locator('video')
    assert clip.evaluate('v=>v.videoWidth===960 && v.videoHeight===1192')
    results['comparisonDuration']=clip.evaluate('v=>v.duration')
    clip.evaluate('v=>{v.muted=true;v.currentTime=49.1;v.play()}')
    page.wait_for_function("document.querySelector('video').ended",timeout=12000)
    assert not errors
    browser.close()
Path('review/playback.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS chapter playback, download hashes, byte ranges and end')
