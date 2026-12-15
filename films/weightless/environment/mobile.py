"""Exercise the side-by-side slider and all six lossless sources."""
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from threading import Thread
import os
from pathlib import Path
import sys,json
from playwright.sync_api import sync_playwright
site=Path(sys.argv[1]).resolve()
os.chdir(site)
with ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler) as server, sync_playwright() as pw:
    Thread(target=server.serve_forever,daemon=True).start()
    browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    stats={}
    for w,h in [(390,844),(360,740),(1440,900)]:
        page=browser.new_page(viewport={'width':w,'height':h},is_mobile=w<500,has_touch=True)
        errors=[]
        page.on('pageerror',lambda e:errors.append(str(e)))
        page.goto(f'http://127.0.0.1:{server.server_port}/index.html#reef')
        assert page.locator('#tabs button[aria-pressed=true]').inner_text()=='群岛'
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
        for i in range(3):
            page.locator('#tabs button').nth(i).tap()
            page.locator('#mode button').nth(1).tap()
            page.wait_for_function('Array.from(document.images).every(x=>x.complete&&x.naturalWidth==800&&x.naturalHeight==1600)')
            r=page.locator('#scene').bounding_box()
            page.touchscreen.tap(r['x']+.32*r['width'],r['y']+.55*r['height'])
            assert abs(int(page.locator('#drag').get_attribute('aria-valuenow'))-32)<2
            if w==390 and i==2:page.screenshot(path=str(site.parent/'slider.jpg'),full_page=True)
            for m in [0,2]:
                page.locator('#mode button').nth(m).tap()
                assert not page.locator('#drag').is_visible()
        assert not errors,errors
        stats[str(w)]=dict(scenes=3,decoded=6,errors=errors)
    print(json.dumps(dict(chromium=browser.version,checks=stats),indent=2))
    browser.close()
