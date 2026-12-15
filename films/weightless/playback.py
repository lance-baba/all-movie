"""Smoke-test the embedded, direct and canvas cuts with a touch viewport."""
import os,sys,json
from pathlib import Path
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from threading import Thread
from playwright.sync_api import sync_playwright
site=Path(sys.argv[1]).resolve()
os.chdir(site)
with ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler) as server, sync_playwright() as pw:
    Thread(target=server.serve_forever,daemon=True).start()
    b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-background-timer-throttling','--disable-renderer-backgrounding'])
    report=dict(viewport=[390,844],version=b.version)
    tabs=[]
    for name in ['index.html','frames.html']:
        p=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        tabs.append(p)
        p.goto(f'http://127.0.0.1:{server.server_port}/'+name)
        p.wait_for_function('player.readyState>=1')
        assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
        if name=='frames.html':
            p.wait_for_function('sheets.every(im=>im.naturalWidth===1080)')
        p.screenshot(path=str(site.parent/('touch-'+name+'.jpg')))
    for p in reversed(tabs):
        p.bring_to_front()
        p.locator('#play').tap()
        p.wait_for_function('!player.paused && player.currentTime>0')
    main,backup=tabs
    main.wait_for_function('player.ended',timeout=45000)
    quality=main.evaluate('''()=>{let q=player.getVideoPlaybackQuality();return {duration:player.duration,rate:player.playbackRate,total:q.totalVideoFrames,dropped:q.droppedVideoFrames,width:player.videoWidth,height:player.videoHeight,error:player.error}}''')
    assert not quality['error'] and quality['total']==348 and quality['duration']==29,quality
    report['primary']=quality
    backup.bring_to_front()
    backup.wait_for_function('player.ended && last===347',timeout=12000)
    backup.locator('#play').tap()
    backup.wait_for_function('last>0 && last<60')
    backup.evaluate("player.currentTime=16")
    backup.wait_for_function("last>=192 && last<211")
    report['fallback']=backup.evaluate("({duration:player.duration,atlases:sheets.length,seek:last,error:player.error})")
    print(json.dumps(report,indent=2))
    b.close()
