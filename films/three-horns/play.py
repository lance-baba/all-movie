from playwright.sync_api import sync_playwright
from pathlib import Path
import sys,json
root=Path(sys.argv[1]).resolve()
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from functools import partial
from threading import Thread
with ThreadingHTTPServer(("127.0.0.1",0),partial(SimpleHTTPRequestHandler,directory=str(root))) as server, sync_playwright() as engine:
    Thread(target=server.serve_forever,daemon=True).start()
    b=engine.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
    pages=[]
    for w,h in [(390,844),(1280,900)]:
        p=b.new_page(viewport={'width':w,'height':h},is_mobile=w==390,has_touch=w==390)
        p.goto(f'http://127.0.0.1:{server.server_port}/')
        p.wait_for_function('document.querySelector("video").readyState>=1')
        assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
        p.screenshot(path=str(root.parent/f'p{w}.png'))
        p.locator('video').click()
        if p.evaluate('document.querySelector("video").paused'):p.evaluate('document.querySelector("video").play()')
        pages.append(p)
    result=[]
    for p in pages:
        p.wait_for_function('document.querySelector("video").ended',timeout=23000)
        row=p.evaluate('''()=>{let v=document.querySelector('video'),q=v.getVideoPlaybackQuality();
        return [innerWidth,v.duration,v.playbackRate,v.videoWidth,v.videoHeight,q.totalVideoFrames,q.droppedVideoFrames,v.error]}''')
        assert row[1:5]==[15.5,1,1280,640] and row[-1] is None
        result.append(row)
    print(json.dumps(result,indent=2))
    b.close()
    server.shutdown()
