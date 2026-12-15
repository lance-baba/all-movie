from playwright.sync_api import sync_playwright
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from threading import Thread
import json, subprocess as sp,os,sys,hashlib
from pathlib import Path
base=Path(sys.argv[1]).resolve()
os.chdir(base)
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
m=Path('boards.mp4')
meta=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,nb_frames,duration,avg_frame_rate,channels','-of','json',m]))['streams']
v,a=meta
assert (v['codec_name'],v['width'],v['height'],v['avg_frame_rate'],int(v['nb_frames']))==('h264',720,1280,'24/1',696)
assert a['channels']==2 and abs(float(a['duration'])-29)<.002
sp.run(['ffmpeg','-v','error','-xerror','-i',m,'-f','null','-'],check=True)
with ThreadingHTTPServer(('127.0.0.1',0),SimpleHTTPRequestHandler) as server, sync_playwright() as pw:
    Thread(target=server.serve_forever,daemon=True).start()
    b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    p=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
    p.goto('http://127.0.0.1:%s/'%server.server_port)
    p.wait_for_function('v.readyState>=1')
    assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
    p.locator('#go').tap()
    p.wait_for_function('v.ended',timeout=45000)
    quality=p.evaluate('''()=>{let q=v.getVideoPlaybackQuality();return [v.duration,v.videoWidth,v.videoHeight,q.totalVideoFrames,q.droppedVideoFrames,v.error]}''')
    assert quality[0:4]==[29,720,1280,696] and quality[-1]==None,quality
    p.locator('nav button').nth(3).tap()
    p.wait_for_function('!v.paused && v.currentTime>=16 && v.currentTime<18')
    print(json.dumps(dict(viewport=[390,844],chromium=b.version,playback=quality,streams=meta,files={f.name:sha(f) for f in sorted(base.iterdir()) if f.is_file()}),indent=2))
    b.close()
