"""Mobile playback, fallback, comparison endpoints and motion checks. No network."""
import os,sys,json
from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from playwright.sync_api import sync_playwright
site=Path(sys.argv[1]).resolve()
os.chdir(site)
with ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler) as server,sync_playwright() as pw:
    Thread(target=server.serve_forever,daemon=True).start()
    b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-background-timer-throttling','--disable-renderer-backgrounding','--disable-backgrounding-occluded-windows'])
    stats=dict(chromium=b.version,viewport=[390,844],errors=[])
    def openPage(name):
        page=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        page.on('pageerror',lambda e:stats['errors'].append(str(e)))
        page.goto(f'http://127.0.0.1:{server.server_port}/'+name+'.html')
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
        return page
    def snap(page,name):
        page.screenshot(path=str(site.parent/(name+'.jpg')),full_page=True)
    main=openPage('index')
    main.wait_for_function('player.readyState>=1')
    snap(main,'home')
    main.locator('#play').tap()
    main.wait_for_function('!player.paused && player.currentTime>0')
    silent=openPage('index')
    silent.wait_for_function('player.readyState>=1')
    silent.evaluate('player.muted=true')
    silent.locator('#play').tap()
    backup=openPage('frames')
    backup.wait_for_function('getSheet(0).naturalWidth===810 && sheets.length===29 && last===0')
    backup.locator('#play').tap()
    both=openPage('compare')
    both.wait_for_function('last===0 && audio.readyState>=1')
    both.locator('#play').tap()
    both.wait_for_function('last>=7')
    slider=both.locator('#slider')
    r=slider.bounding_box()
    both.touchscreen.tap(r['x']+.33*r['width'],r['y']+r['height']*.62)
    assert abs(int(slider.get_attribute('aria-valuenow'))-33)<=1
    both.wait_for_function('last>=61')
    snap(both,'split-dunes')
    both.wait_for_function('last>=127')
    snap(both,'split-reef')
    both.wait_for_function('!playing&&last===179')
    for i in [0,1,2]:
        both.locator('#chapters button').nth(i).tap()
        both.wait_for_function('last==='+str(i*60))
        for mode in [0,2,1]:
            both.locator('#modes button').nth(mode).tap()
            both.wait_for_function('last>=0')
            assert slider.is_visible()==(mode==1)
    stats['compare']=both.evaluate('({seconds:audio.duration,textures:data.length,muted,position:last,frameWidth:stage.width})')
    both.locator('#play').tap()
    both.wait_for_function('last>121')
    both.locator('#play').tap()
    backup.bring_to_front()
    backup.wait_for_function('player.ended && last===347',timeout=29000)
    backup.locator('#jump button').nth(3).tap()
    backup.wait_for_function('last>=192 && last<=210')
    stats['backup']=backup.evaluate('({seconds:player.duration,count:sheets.length,loaded:cache.size,seek:last})')
    silent.bring_to_front()
    silent.wait_for_function('player.ended && player.muted',timeout=32000)
    stats['silent']=silent.evaluate('({seconds:player.duration,rate:player.playbackRate,muted:player.muted,ended:player.ended})')
    main.bring_to_front()
    main.wait_for_function('player.ended',timeout=32000)
    quality=main.evaluate('''()=>{let q=player.getVideoPlaybackQuality();return {duration:player.duration,rate:player.playbackRate,total:q.totalVideoFrames,dropped:q.droppedVideoFrames,width:player.videoWidth,height:player.videoHeight,error:player.error}}''')
    assert quality['duration']==29 and quality['rate']==1 and not quality['error'],quality
    stats['primary']=quality
    main.locator('#jump button').nth(1).tap()
    main.wait_for_function('!player.paused && player.currentTime>6 && player.currentTime<8')
    snap(main,'restart')
    assert not stats['errors'],stats
    print(json.dumps(stats,indent=2))
    b.close()
