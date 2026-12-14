"""Build two self-contained players and an independent 24 fps test."""
import json,sys,base64,subprocess as sp,shutil,tempfile
from pathlib import Path
def data(p):return base64.b64encode(p.read_bytes()).decode()
d=Path(sys.argv[1])
out=d/'site'
out.mkdir()
template="""<!doctype html>
<html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>六岁 · 青岭站 | ALL MOVIE</title>
<style>
*{box-sizing:border-box}body{margin:0;color:#f3e9d6;background:radial-gradient(ellipse at 80% 0,#233734,transparent 70%),#0a1414;font:16px/1.65 system-ui,sans-serif;min-height:100vh}
main{width:min(94%,1024px);margin:auto;padding:26px 0}header,nav,footer,section{display:flex;justify-content:space-between;gap:12px;align-items:center;flex-wrap:wrap}
header,footer{font:12px monospace;color:#b0c9bf;letter-spacing:.1em;border-bottom:1px solid #576864;padding-bottom:16px}header b{letter-spacing:.25em;color:#e3c483}
h1{font:500 clamp(44px,7vw,70px)/1.15 serif;margin:24px 0 8px}small{font:12px monospace;letter-spacing:.25em;color:#ccb584}p{margin:0;color:#c7d2c9}
video,canvas{width:100%;display:block;aspect-ratio:2;background:black;margin:22px 0 14px}
a{color:#e3c483;text-underline-offset:5px}nav{margin:18px 0 28px;font-size:14px}
button{background:#efce90;color:#111f1d;padding:8px 30px;border-radius:6px;border:none;font-size:16px}
footer{border-block:1px solid #576864;padding:16px 0}footer a{letter-spacing:0}
@media(max-width:650px){main{width:90%}video,canvas{width:100vw;margin-left:-5vw}nav{font-size:13px}header{font-size:11px}p{font-size:14px}}
</style><main>
<header><b>ALL MOVIE</b><span>青岭站　／　QINGLING</span></header>
<h1>六 岁 <small> AGE SIX</small></h1>
<p>我儿子失踪了二十年。今天，车站广播叫我去接他。</p>
PLAYER
<nav><a href="index.html">内嵌播放</a><a href="frames.html">逐帧备用版</a><a href="six.mp4">MP4</a><a href="clock.html">站钟 24 帧试拍</a></nav>
<footer><span>原创虚构 · 纯代码三维 · 合成配音</span><a href="https://github.com/lance-baba/all-movie/tree/main/films/six">拍摄记录 ↗</a></footer></main>
SCRIPT</html>"""
shutil.copyfile(d/'six.mp4',out/'six.mp4')
for name,source,caption in [('index',d/'six.mp4','剧情预览  ·  20 秒  ·  12 fps  ·  请打开声音'),('clock',d/'test24/0/4.mp4','开场试拍  ·  2 秒循环  ·  24 fps  ·  4 次采样  ·  无声')]:
    content='<video controls playsinline preload="auto" '+('loop muted' if name=='clock' else '')+'></video><p>'+caption+'</p>'
    script='''<script>
const v=document.querySelector('video');
v.onerror=()=>v.insertAdjacentHTML('afterend','<a href="frames.html">点击改用逐帧播放</a>');
v.src=URL.createObjectURL(new Blob([Uint8Array.from(atob("'''+data(source)+'''"),x=>x.charCodeAt(0))],{type:'video/mp4'}));
</script>'''
    (out/f'{name}.html').write_text(template.replace('PLAYER',content).replace('SCRIPT',script))
with tempfile.TemporaryDirectory() as tmp:
    folder=Path(tmp)
    sp.run(['ffmpeg','-v','error','-i',d/'six.mp4','-vf','scale=640:320','-q:v','5',folder/'%03d.jpg','-vn','-b:a','128k',folder/'track.mp3'],check=True)
    frames=[data(p) for p in sorted(folder.glob('*.jpg'))]
    if len(frames)!=240:raise ValueError('12 fps preview only')
    script="""<script>
const audio=new Audio('data:audio/mpeg;base64,AUDIO'),ctx=document.querySelector('canvas').getContext('2d'),btn=document.querySelector('button'),label=document.querySelector('#time');
const frames=FRAMES.map(data=>{let im=new Image();im.src='data:image/jpeg;base64,'+data;return im});
let raf,prev=-1;
function draw(){let i=Math.min(239,Math.floor(audio.currentTime*12));if(i!==prev){ctx.drawImage(frames[i],0,0);prev=i;label.textContent=audio.currentTime.toFixed(1)+' / 20 秒'}if(!audio.paused)raf=requestAnimationFrame(draw)}
audio.onplaying=()=>{btn.textContent='暂停';cancelAnimationFrame(raf);draw()};
audio.onpause=()=>{btn.textContent='继续';cancelAnimationFrame(raf)};
audio.onended=()=>{btn.textContent='重播';label.textContent='20 / 20 秒'};
btn.onclick=()=>{if(audio.paused)audio.play().catch(()=>label.textContent='请切换内嵌版');else audio.pause()};
Promise.all(frames.map(f=>f.decode())).then(()=>{draw();btn.textContent='播放';btn.disabled=false}).catch(()=>label.textContent='请切换内嵌版');
</script>""".replace('AUDIO',data(folder/'track.mp3')).replace('FRAMES',json.dumps(frames))
    content='<canvas width="640" height="320"></canvas><section><button disabled>载入中</button><span id="time"></span></section>'
    (out/'frames.html').write_text(template.replace('PLAYER',content).replace('SCRIPT',script))
