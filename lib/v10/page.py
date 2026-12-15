"""Phone-first screening. The two files use separate decoding paths."""
import base64,tempfile
from shoot import *
def encode_file(f):return base64.b64encode(f.read_bytes()).decode()
def frame(frame):return 'data:image/jpeg;base64,'+encode_file(frame)
def page(player,controls,js,alt,label):
    return '''<!doctype html><html lang="zh-CN"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>三处光线 · All Movie</title>
<style>
:root{color-scheme:dark;--gold:#f0c28c;--muted:#b3bbbd}*{box-sizing:border-box}
body{margin:0;background:#101719;color:#f3eee4;font:16px/1.65 system-ui,sans-serif}
main{max-width:990px;margin:auto;padding:0 18px 32px}header,nav,section,footer{display:flex;align-items:center;justify-content:space-between;gap:8px}
header,footer{padding:20px 0;letter-spacing:2px;font:12px monospace;color:var(--gold);border-bottom:1px solid #344145}
header b{color:#dde5e5}h1{margin:24px 0 0;font-size:clamp(27px,4vw,40px);letter-spacing:.08em}
p{margin:5px 0 18px;color:var(--muted);font-size:14px}video,canvas{display:block;width:100%;aspect-ratio:2/1;background:#060809}
figure{margin:0}button,a{cursor:pointer;color:var(--gold);font:inherit}
button{border:1px solid #445253;border-radius:6px;padding:9px 12px;background:#182326}
button[aria-pressed=true],#go{background:var(--gold);color:#171f21;border-color:var(--gold)}
nav{margin:16px 0;font-size:15px}section button{font-size:14px;flex:1;text-align:left;padding:10px;color:#edeedc}
small{display:block;color:var(--gold);font:12px/2 monospace}footer{letter-spacing:0;font:14px system-ui;border-top:1px solid #344145;border-bottom:0;flex-wrap:wrap}
#status{padding-top:12px;color:var(--muted);font-size:14px}a{text-underline-offset:.28em}
@media(max-width:600px){figure{margin:0 -18px}}@media(max-width:370px){button,section button{padding:8px 6px}nav{font-size:13px}}
</style><main><header><b>ALL MOVIE</b> V10 &nbsp; / &nbsp; RC1</header>
<h1>三处光线</h1><p>纯代码三维试拍　·　4.5 秒　·　无声</p>
<figure>'''+player+'''</figure>
<nav>'''+controls+'''</nav>
<section><button data-t="0"><small>00.0 s</small>雨夜车库</button><button data-t="1.5"><small>01.5 s</small>日光庭院</button><button data-t="3"><small>03.0 s</small>青岭站</button></section>
<div id="status" role="status"></div>
<p>'''+label+'''</p>
<footer>'''+alt+'''<a href="production.mp4">直接播放 MP4</a><a href="https://github.com/lance-baba/all-movie/tree/cinematic-v10-rc1/lib/v10">制作记录 ↗</a></footer>
</main><script>const buttons=document.querySelectorAll('[data-t]'),msg=document.querySelector('#status');
'''+js+'''</script></html>
'''
def build(pre,pro,d):
    for shot,track in [(pre,'preview'),(pro,'production')]:
        e=audit(HERE/'trial.json',track,None,shot)
        need(e==read(HERE/'review'/(track+'-receipt.json')),'screening copy changed')
    d.mkdir()
    movie=pro/'trial.mp4'
    shutil.copyfile(movie,d/'production.mp4')
    with tempfile.TemporaryDirectory() as name:
        run(['ffmpeg','-v','error','-i',movie,'-vf','scale=640:320','-q:v','4',name+'/%03d.jpg'])
        frames=list(map(frame,sorted(Path(name).glob('*.jpg'))))
    need(len(frames)==108,'frame count')
    (d/'index.html').write_text(page(
        '<video id="film" controls playsinline muted preload="auto" poster="'+frames[0]+'"></video>',
        '<button id="go">播放</button><button id="high">24 帧 · 精拍</button><button id="low">12 帧 · 试剪</button>',
        'const files=['+','.join('"'+encode_file(x/'trial.mp4')+'"' for x in [pro,pre])+'''].map(s=>URL.createObjectURL(new Blob([Uint8Array.from(atob(s),c=>c.charCodeAt(0))],{type:'video/mp4'})));
const v=document.querySelector('#film'),go=document.querySelector('#go'),opts=[document.querySelector('#high'),document.querySelector('#low')];
function play(){v.play().catch(()=>{msg.textContent="请点视频播放键，或打开逐帧版。"})}
function toggle(i){
 const t=v.ended?0:v.currentTime,run=!v.paused;
 opts.forEach((b,k)=>b.setAttribute('aria-pressed',i===k));
 v.src=files[i]; v.currentTime=t;
 msg.textContent=i?'640 × 320　每像素 1 次主采样':'960 × 480　每像素 4 次主采样';
 if(run)play()
}
go.onclick=()=>v.paused?play():v.pause();
v.onplay=()=>go.textContent='暂停';v.onpause=()=>go.textContent='播放';v.onended=()=>go.textContent='重播';
v.onerror=()=>msg.textContent='此浏览器无法解码，请打开下方逐帧版。';
opts.forEach((b,i)=>b.onclick=()=>toggle(i));buttons.forEach(b=>b.onclick=()=>{v.currentTime=+b.dataset.t;play()});toggle(0);
''','<a href="frames.html">逐帧备用版</a>',
        '可在同一时间切换两档。留意车灯边缘、树影与站牌小字。两档的分辨率、帧率和采样都不同。'))
    (d/'frames.html').write_text(page(
        '<canvas width="640" height="320"></canvas>',
        '<button id="go" disabled>载入中</button><span id="count"></span>',
        'const frames='+json.dumps(frames)+'''.map(s=>{const img=new Image();img.src=s;return img});
const ctx=document.querySelector('canvas').getContext('2d'),go=document.querySelector('#go'),count=document.querySelector('#count');
let current=0,start,active=false,req;
function show(i){ctx.drawImage(frames[current=i],0,0);count.textContent=(i+1)+' / 108'}
function stop(){active=false;cancelAnimationFrame(req);go.textContent=current===107?'重播':'播放'}
function tick(){const n=Math.floor((performance.now()-start)*.024);show(Math.min(107,n));if(n>=108)stop();else req=requestAnimationFrame(tick)}
function play(i){stop();start=performance.now()-i*1000/24;active=true;go.textContent='暂停';tick()}
buttons.forEach(b=>b.disabled=true);
Promise.all(frames.map(v=>v.decode())).then(()=>{show(0);stop();go.disabled=false;
go.onclick=()=>active?stop():play(current===107?0:current);
buttons.forEach(b=>{b.disabled=false;b.onclick=()=>play(24*+b.dataset.t)})}).catch(()=>msg.textContent='请返回视频版');
''','<a href="./">返回视频版</a>','逐帧备用版使用 24 帧版缩图，画质请以视频版为准。'))
if __name__=='__main__':build(*(Path(p).resolve() for p in sys.argv[1:]))
