"""Serve a local sibling of the published WebGPU directory and check random-access state."""
import sys,json,base64,statistics,threading,functools,time
from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from playwright.sync_api import sync_playwright
import numpy as np
from PIL import Image
from io import BytesIO
site=Path(sys.argv[1]).resolve()
dest=Path(sys.argv[2]).resolve();dest.mkdir(exist_ok=True)
class Quiet(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
    def do_GET(self):
        if self.path=='/three/test':
            self.send_response(200);self.send_header('Content-Type','text/html');self.end_headers()
            self.wfile.write(b'<link rel="icon" href="data:,"><canvas></canvas>');return
        super().do_GET()
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=site)) as srv,sync_playwright() as pw:
    threading.Thread(target=srv.serve_forever,daemon=True).start()
    origin=f'http://127.0.0.1:{srv.server_port}/three/test'
    config=dict(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    def launch():
        b=pw.chromium.launch(**config)
        p=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
        p.on('console',lambda m:print(m.type,m.text[:300],flush=True) if m.type in ['warning','error'] else None)
        p.goto(origin)
        return b,p
    b,p=launch()
    report={'chromium':b.version,'default':p.evaluate('async()=>!navigator.gpu?"no gpu":(await navigator.gpu.requestAdapter())?"adapter":"no adapter"'),'results':[]}
    b.close()
    if report['default']!='adapter':config['args']+=['--enable-unsafe-webgpu','--use-vulkan=swiftshader','--enable-features=Vulkan','--use-angle=swiftshader','--disable-vulkan-surface']
    report['args']=config['args']
    for name in sys.argv[3:] or ['alps','dunes','reef']:
        b,p=launch()
        print(name,'begin',flush=True)
        row=p.evaluate("""async name=>{const t=performance.now();window.engine=await(await import('./gpu.js')).openGPU(document.querySelector('canvas'),console.error);window.shot=await engine.load(name);return {...shot.stats,openMs:performance.now()-t}}""",name)
        print(row,flush=True)
        def grab(key):
            raw=base64.b64decode(p.evaluate('engine.read()'))
            im=Image.open(BytesIO(raw)).convert('RGB')
            im.save(dest/f'{name}-{key}.png')
            return np.array(im,dtype='i2')
        ref=grab(30)
        times=[]
        for i in range(24,36):
            dt=p.evaluate('f=>shot.draw(f)',i)
            times.append(dt)
            if i in [24,29,31,35]:grab(i)
        changed={}
        for key,frame,opt in [('end',59,{}),('start',0,{}),('43',43,{}),('3',3,{}),('45',45,{}),('sub',30.5,{}),('orbit',30,dict(yaw=4,shift=.45)),('base',30,dict(neutral=True)),('repeat',30,{})]:
            p.evaluate('([f,o])=>shot.draw(f,o)',[frame,opt])
            other=grab(key)
            changed[key]=round(float(abs(ref-other).mean()),6)
        assert changed['repeat']==0 and all(v>0 for k,v in changed.items() if k!='repeat'),changed
        row.update(frames='24..35',mean_ms=round(statistics.mean(times),2),median_ms=statistics.median(times),fps=round(1000/statistics.mean(times),3),times_ms=times,delta=changed,errors=p.evaluate('engine.errors'))
        report['results'].append(row)
        (dest/'time.json').write_text(json.dumps(report,indent=2)+'\n')
        print(name,row['fps'],changed,flush=True)
        b.close()
