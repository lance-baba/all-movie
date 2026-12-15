"""Local browser smoke check of the static mobile site."""
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from playwright.sync_api import sync_playwright
import json,os,sys
os.chdir(sys.argv[1])
with ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler) as http, sync_playwright() as pw:
    Thread(target=http.serve_forever,daemon=True).start()
    browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    def open_page(name):
        p=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        p.goto('http://127.0.0.1:%d/%s.html'%(http.server_port,name))
        assert p.evaluate('document.documentElement.scrollWidth <= innerWidth')
        return p
    p=open_page('index')
    q=open_page('frames')
    rows={'browser':'Chromium '+browser.version,'viewport':[390,844]}
    q.locator('#go').tap()
    for key,n,w in [('high',108,960),('low',54,640)]:
        if key=='low':p.locator('#low').tap()
        p.wait_for_function('v.readyState>=2 && v.videoWidth==='+str(w))
        p.locator('#go').tap()
        p.wait_for_function('v.ended',timeout=20000)
        row=p.evaluate('''()=>{let q=v.getVideoPlaybackQuality();return [v.duration,v.videoWidth,v.videoHeight,q.totalVideoFrames,q.droppedVideoFrames,v.error]}''')
        assert row[:4]==[4.5,w,w//2,n] and not row[-1],row
        rows[key]=row
    q.wait_for_function('current===107 && !active',timeout=15000)
    rows['canvas_last']=q.evaluate('current')
    p.locator('[data-t="1.5"]').tap()
    p.wait_for_function('!v.paused && v.currentTime>=1.5')
    p.locator('#high').tap()
    p.wait_for_function('v.videoWidth===960 && !v.paused && v.currentTime>=1.5')
    p.locator('#go').tap()
    rows['midcut_switch']=p.evaluate('v.paused && v.currentTime>=1.5 && v.currentTime<4.5')
    assert rows['midcut_switch']
    print(json.dumps(rows,indent=2))
    browser.close()
