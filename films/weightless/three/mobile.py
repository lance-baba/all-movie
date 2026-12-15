"""Check the actual site using a narrow viewport, the video fallback and software WebGPU."""
from playwright.sync_api import sync_playwright
from pathlib import Path
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
import sys,json,threading,functools
site,out=map(lambda x:Path(x).resolve(),sys.argv[1:3])
class Quiet(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
def capture(label):p.screenshot(path=out/(label+'.jpg'),quality=90,full_page=True)
def slider(name,val):
    p.locator('#'+name).evaluate("(el,v)=>{el.value=v;el.dispatchEvent(new Event('input'))}",val)
def tab(t):p.click('[data-mode="'+t+'"]')
def scene(i):p.click('[data-scene="'+str(i)+'"]')
def ready(name):
    p.wait_for_function("""n=>!monitor.hidden && wait.hidden && JSON.parse(monitor.dataset.state)[0]===n""",arg=name,timeout=65000)
def digest():
    return p.evaluate("""async()=>{const a=monitor.getContext('2d').getImageData(0,0,540,960).data;
    if(!a.some((v,i)=>i%4!==3&&v!==0))throw Error('blank');
    return Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',a))).map(v=>v.toString(16).padStart(2,'0')).join('')}""")
report={};errors=[]
with ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Quiet,directory=site)) as srv,sync_playwright() as pw:
    threading.Thread(target=srv.serve_forever,daemon=True).start()
    origin=f'http://127.0.0.1:{srv.server_port}/three/'
    for live in (False,True):
        flags=['--no-sandbox']
        if live:flags+=['--enable-unsafe-webgpu','--use-vulkan=swiftshader','--enable-features=Vulkan','--use-angle=swiftshader','--disable-vulkan-surface']
        b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=flags)
        p=b.new_page(viewport=dict(width=390,height=844),has_touch=True,is_mobile=True)
        if not live:p.add_init_script("Object.defineProperty(navigator,'gpu',{value:undefined})")
        p.on('pageerror',lambda e:errors.append(str(e)))
        p.on('console',lambda m:print(m.type,m.text[:160],flush=True) if m.type in ['error','warning'] else None)
        loads=[]
        p.on('request',lambda r:loads.append(r.url.split('/')[-1]))
        p.goto(origin+('?mode=still&scene=reef' if live else ''))
        if not live:
            p.wait_for_function("film.readyState>=2 && !play.disabled")
            report['chromium']=b.version
            report['video']=p.evaluate("[film.videoWidth,film.videoHeight,film.duration]")
            assert report['video']==[360,640,15]
            assert p.evaluate("document.documentElement.scrollWidth===390")
            capture('phone');p.click('#play')
            p.wait_for_function('film.currentTime>.45');p.click('#play');assert p.evaluate('film.paused')
            for sec in [14.9,1.23,5,10,0]:
                slider('clock',sec)
                p.wait_for_function("t=>!film.seeking && Math.abs(film.currentTime-t)<.005",arg=sec)
            report['seeks']=[14.9,1.23,5,10,0]
            scene(2);p.click('#next');p.click('#prev')
            p.wait_for_function('!film.seeking && Math.abs(film.currentTime-10.04167)<.005')
            p.click('[data-speed="-1"]');p.click('#play')
            p.wait_for_function('film.currentTime<9.75');p.click('#play')
            p.click('[data-speed="0.5"]');p.click('#play')
            p.wait_for_function('film.currentTime>9.9 && film.playbackRate===.5');p.click('#play')
            report['rates']=['reverse','half','forward']
            tab('live');p.wait_for_function("!error.hidden && !still.hidden")
            report['noGPU']=p.inner_text('#error')
            for k in [1,0,2]:
                scene(k)
                for style in ['base','orbit','30']:
                    p.click('[data-view="'+style+'"]')
                    p.wait_for_function("still.complete && still.naturalWidth===540")
            assert not any(f.endswith('.dat') and f!='track.dat' for f in loads)
            capture('fallback');print(report,flush=True)
        else:
            p.wait_for_function("!still.hidden && still.complete && still.naturalWidth===540")
            assert 'track.dat' not in loads
            capture('flat');tab('live');ready('reef');capture('live')
            ref=digest();print('reef',ref,flush=True)
            # Uncompressed WebGPU reference, 540 x 960 RGBA, Chromium 156 SwiftShader.
            if b.version=='156.0.8078.79':assert ref=='71b7754cb7215d79fd239b83ab9c4b7efe8928f7182945cda01289c46d085ba5',ref
            for k,n in [(0,'alps'),(1,'dunes'),(2,'reef')]:
                scene(k);ready(n)
                assert (ref==digest())==(n=='reef')
                print(n,'ok',flush=True)
            report['revisitFrame30']=ref
            slider('yaw',4);p.wait_for_function('JSON.parse(monitor.dataset.state)[2].yaw===4')
            assert digest()!=ref
            p.click('#actor');p.wait_for_function('JSON.parse(monitor.dataset.state)[2].hideActor')
            capture('hide');assert digest()!=ref
            p.click('#mat');p.wait_for_function('JSON.parse(monitor.dataset.state)[2].neutral')
            capture('material');assert digest()!=ref
            p.click('#reset');p.wait_for_function('!JSON.parse(monitor.dataset.state)[2].neutral')
            assert digest()==ref
            for t in [12.9,11.45,13.75,12.33]:slider('clock',t)
            p.wait_for_function('Math.abs(JSON.parse(monitor.dataset.state)[1]-27.46)<.001')
            p.click('#play');p.wait_for_function('JSON.parse(monitor.dataset.state)[1]>=28');p.click('#play')
            p.click('[data-speed="-1"]');p.click('#play')
            p.wait_for_function('JSON.parse(monitor.dataset.state)[1]<=27');p.click('#play')
            tab('film');p.wait_for_function('film.readyState>=2 && !film.seeking && film.currentTime>12')
            report['live']=['scene jumps','yaw','hide actor','neutral','restore','rapid scrub','play/pause','reverse','video']
            report['dat']=[f for f in loads if f.endswith('.dat')]
        b.close()
report['errors']=errors
assert not errors,errors
(out/'mobile.json').write_text(json.dumps(report,indent=2,ensure_ascii=False)+'\n')
print(report)
