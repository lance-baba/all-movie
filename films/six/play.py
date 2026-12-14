from playwright.sync_api import sync_playwright
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from threading import Thread
import os,sys,json
os.chdir(sys.argv[1])
with ThreadingHTTPServer(("127.0.0.1",0),SimpleHTTPRequestHandler) as server, sync_playwright() as engine:
    Thread(target=server.serve_forever,daemon=True).start()
    b=engine.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    pages=[]
    for name in ['frames','index','clock']:
        p=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        p.goto(f'http://127.0.0.1:{server.server_port}/{name}.html')
        assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
        if name=='frames':p.locator('button').tap()
        else:
            p.wait_for_function('v.readyState>=2')
            p.evaluate('v.loop=false')
            p.evaluate('v.play()')
        pages.append(p)
    rows={}
    for i,p in enumerate(pages):
        if not i:
            p.wait_for_function('audio.ended && prev===239',timeout=26000)
            rows['frames']=[p.evaluate('prev+1'),p.evaluate('audio.ended')]
        else:
            p.wait_for_function('v.ended',timeout=26000)
            row=p.evaluate('''()=>{let q=v.getVideoPlaybackQuality();return [v.duration,v.videoWidth,v.videoHeight,q.totalVideoFrames,q.droppedVideoFrames,v.error]}''')
            assert abs(row[0]-(20 if i==1 else 2))<.03 and row[1:4]==[960,480,240 if i==1 else 48] and not row[-1]
            rows['index' if i==1 else 'clock']=row
    print(json.dumps(rows,indent=2))
    b.close()
