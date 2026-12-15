"""Local WebGPU test. Software fallback requested explicitly only in the second browser."""
import sys,os,json,base64,statistics,time,shutil,threading,functools
from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from playwright.sync_api import sync_playwright
here=Path(__file__).resolve().parent
site=Path(sys.argv[1]).resolve()
dest=Path(sys.argv[2]).resolve()
count=int(sys.argv[3]);dest.mkdir(exist_ok=True)
for name in ('flight.wgsl','gpu.js'):shutil.copy(here/name,site/name)
class Quiet(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
    def do_GET(self):
        if self.path=='/bench':
            self.send_response(200);self.send_header('Content-Type','text/html');self.end_headers()
            self.wfile.write(b'<canvas></canvas>');return
        super().do_GET()
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=site)) as srv,sync_playwright() as pw:
    threading.Thread(target=srv.serve_forever,daemon=True).start()
    origin=f'http://127.0.0.1:{srv.server_port}/bench'
    config=dict(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    def launch():
        b=pw.chromium.launch(**config)
        p=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        p.on('console',lambda m:print(m.type,m.text[:360],flush=True) if m.type in ['warning','error'] and 'favicon' not in m.text else None)
        p.goto(origin)
        return b,p
    b,p=launch()
    report={'chromium':b.version,'default':p.evaluate('async()=>!navigator.gpu?"no gpu":(await navigator.gpu.requestAdapter())?"adapter":"no adapter"'),'results':[]}
    b.close()
    if report['default']!='adapter':config['args']+=['--enable-unsafe-webgpu','--use-vulkan=swiftshader','--enable-features=Vulkan','--use-angle=swiftshader','--disable-vulkan-surface']
    report['args']=config['args']
    for name in sys.argv[4:] or ['dunes','alps','reef']:
        b,p=launch()
        print(name,'begin',flush=True)
        row=p.evaluate("""async name=>{window.engine=await(await import('./gpu.js')).openGPU(document.querySelector('canvas'),console.error);window.shot=await engine.load(name);return shot.stats}""",name)
        print(row,flush=True)
        def grab(label):
            (dest/f'{name}-{label}.png').write_bytes(base64.b64decode(p.evaluate('engine.read()')))
        grab(30)
        times=[]
        for i in range(count):
            frame=i if count==60 else (24+i)%60
            dt=p.evaluate('f=>shot.draw(f)',frame)
            if i%5==0:print('frame',frame,dt,flush=True)
            times.append(dt)
            if frame in (24,29,31,35,45,59,0,3,43):grab(frame)
        p.evaluate('shot.draw(30,.55)');grab('shift')
        p.evaluate('shot.draw(30)');grab('repeat')
        row.update(frames=count,mean_ms=round(statistics.mean(times),2),median_ms=statistics.median(times),fps=round(1000/statistics.mean(times),3),times_ms=times,errors=p.evaluate('engine.errors'))
        report['results'].append(row)
        (dest/'measure.json').write_text(json.dumps(report,indent=2)+'\n')
        print(name,row['fps'],flush=True)
        b.close()
