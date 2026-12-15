"""Isolated phone-sized checks of the static view, live orbit and cancellation.
RSS adds per-process resident memory and can count shared pages twice."""
from pathlib import Path
import sys,json,functools,threading,psutil
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from playwright.sync_api import sync_playwright
from PIL import Image,ImageStat
from io import BytesIO
site=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
class Quiet(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=site)) as server,sync_playwright() as pw:
    threading.Thread(target=server.serve_forever,daemon=True).start()
    url=f'http://127.0.0.1:{server.server_port}/'
    report={'viewport':[390,844],'errors':[],'manual':{}}
    flags=['--no-sandbox']
    def page():
        b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=flags)
        p=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
        p.on('pageerror',lambda e:report['errors'].append(str(e)))
        p.on('response',lambda r:report['errors'].append(r.url) if r.status>=400 else None)
        p.goto(url)
        p.wait_for_function("!document.querySelector('#device').textContent.includes('检查')")
        assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
        return b,p
    b,p=page()
    report['chromium']=b.version;report['default']=p.locator('#device').inner_text()
    for i,n in enumerate(('alps','dunes','reef')):
        p.locator('#scenes button').nth(i).tap()
        p.wait_for_function('n=>Array.from(document.images).every(a=>a.currentSrc.includes(n)&&a.complete&&a.naturalWidth===540)',arg=n)
        bar=p.locator('#split');r=bar.bounding_box()
        p.touchscreen.tap(r['x']+r['width']*.35,r['y']+r['height']*.55)
        assert abs(float(bar.get_attribute('aria-valuenow'))-35)<2
        for k in (2,0,1):
            p.locator('#modes button').nth(k).tap()
            assert bar.is_visible()==(k==1)
        p.screenshot(path=str(out/(n+'-screen.jpg')),full_page=True)
    assert not p.evaluate("performance.getEntriesByType('resource').some(a=>a.name.endsWith('.dat'))")
    b.close()
    if report['default']=='静帧模式':
        flags+=['--enable-unsafe-webgpu','--use-vulkan=swiftshader','--enable-features=Vulkan','--use-angle=swiftshader','--disable-vulkan-surface']
    for i,n in enumerate(('alps','dunes','reef')):
        b,p=page()
        session=b.new_browser_cdp_session()
        def rss():
            total=0
            for proc in session.send('SystemInfo.getProcessInfo')['processInfo']:
                try:total+=psutil.Process(proc['id']).memory_info().rss
                except psutil.NoSuchProcess:pass
            return round(total/2**20,1)
        p.locator('#scenes button').nth(i).tap()
        baseline=rss()
        p.locator('#try').tap(timeout=6000)
        p.wait_for_selector('#camera:not([hidden])',timeout=45000)
        live=rss()
        def view():
            im=Image.open(BytesIO(p.locator('#monitor').screenshot())).convert('RGB')
            im.save(out/(n+"-diagnostic.jpg"));p.screenshot(path=str(out/(n+"-active.jpg")),full_page=True)
            assert max(ImageStat.Stat(im).stddev)>12
            return im
        first=view();first.save(out/(n+'-live.jpg'),quality=94)
        if i==0:
            p.locator('#move').focus()
            p.keyboard.press('End')
            p.wait_for_function("document.querySelector('#offset').textContent==='75 cm'")
            p.wait_for_function("!!document.querySelector('#monitor').dataset.revision",timeout=40000)
            assert view().tobytes()!=first.tobytes()
            p.locator('#run').tap()
            p.wait_for_function("document.querySelector('#status').textContent.includes('/ 60')")
            p.locator('#run').tap()
            p.wait_for_function("document.querySelector('#status').textContent.includes('停止，未计入')")
        else:
            p.locator('#still').tap()
        assert p.locator('#split').is_visible()
        report['manual'][n]=dict(staticRSSMiB=baseline,liveRSSMiB=live,adapter=p.locator('#device').inner_text())
        print(n,report['manual'][n],flush=True)
        b.close()
    assert not report['errors'],report
    (out/'mobile.json').write_text(json.dumps(report,indent=2,ensure_ascii=False)+'\n')
