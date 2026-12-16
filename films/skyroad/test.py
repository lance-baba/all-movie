import os,threading,functools,json
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from pathlib import Path
from playwright.sync_api import sync_playwright
d=Path(os.environ['D'])
class Quiet(SimpleHTTPRequestHandler):
    def do_GET(self):
        if self.path!='/skyroad.mp4':
            return super().do_GET()
        size=(d/'site/skyroad.mp4').stat().st_size
        span=self.headers.get('Range')
        start,end=0,size-1
        if span:
            a,b=span.split('=')[1].split('-')
            start=int(a or 0)
            end=min(int(b or end),end)
        self.send_response(206 if span else 200)
        self.send_header('Content-Type','video/mp4')
        self.send_header('Accept-Ranges','bytes')
        if span:self.send_header('Content-Range',f'bytes {start}-{end}/{size}')
        self.send_header('Content-Length',str(end-start+1))
        self.end_headers()
        with open(d/'site/skyroad.mp4','rb') as f:
            f.seek(start)
            try:
                while f.tell()<=end:
                    self.wfile.write(f.read(min(end-f.tell()+1,65536)))
            except (ConnectionResetError,BrokenPipeError):
                pass
    def log_message(self,*args): pass
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=d/'site')) as server, sync_playwright() as pw:
    threading.Thread(target=server.serve_forever,daemon=True).start()
    browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    tab=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
    errors=[]
    tab.on('pageerror',lambda e:errors.append(str(e)))
    tab.goto('http://localhost:%d/'%server.server_port)
    tab.wait_for_function('v.readyState>=1')
    assert tab.evaluate('document.documentElement.scrollWidth')==390
    tab.screenshot(path=d/'phone.jpg',quality=85)
    tab.evaluate("location.hash='t=16'")
    tab.wait_for_function('!v.seeking && Math.abs(v.currentTime-16)<.08')
    for point in [0,16,24,40,64,74]:
        tab.click('[data-at="%s"]'%point)
        tab.wait_for_function('!v.paused && !v.seeking && v.currentTime>'+str(point+.32))
        assert tab.evaluate('v.currentTime')<point+3
    tab.evaluate('v.currentTime=101.4')
    tab.wait_for_function('v.ended')
    tab.click('[data-at="0"]')
    tab.wait_for_function('!v.paused && v.currentTime<2')
    assert not errors,errors
    print(json.dumps(dict(browser=browser.version,width=390,chapters=6,hash_seek=True,replay=True,errors=errors),indent=2))
    browser.close()
