const $=id=>document.getElementById(id)
const poster=$('poster'),bar=$('bar'),box=$('box'),stage=$('stage'),caption=$('caption'),still=$('still')
const canvas=document.querySelector('canvas'),D=192
let audio,buf,gain,source,home=0,base=0,raf=0,playing=false,muted=false,sub=true,mode='',last=-1,token=0,warm=null,stream=null,loading=false,hide=0
const table=await fetch('timeline.json').then(r=>r.json())
const lines=table.flatMap(c=>c.lines)
const photos=new Map()
const snapshots=table.map(c=>[c.start,c.id]).concat([[.28,'E01-13'],[1.29,'E01-45'],[1.76,'E01'],[31,'E07-11'],[33,'E07'],[35.4,'E07-96'],[36,'E08-08'],[37.43,'E08'],[87,'E17-02'],[87.26,'E17'],[97,'E19-05'],[98.25,'E19'],[145.88,'E29-82'],[147,'E30-24'],[149,'E30'],[175,'E36-05'],[176.55,'E36']]).sort((a,b)=>a[0]-b[0])
function picAt(t){
 let i=snapshots.length-1;while(i&&snapshots[i][0]>t)i--
 return Math.max(0,i)
}
function preload(i){
 const k=snapshots[i]?.[1];if(!k)return
 if(!photos.has(k)){
  const im=new Image()
  im.src='frames/'+k+'.webp'
  photos.set(k,im)
 }
 return photos.get(k)
}
function showStill(t){
 const i=picAt(t),current=preload(i)
 if(still.src!==current.src)still.src=current.src
 for(let j=1;j<5;j++)preload(i+j)
}
const now=()=>audio&&buf?audio.currentTime:performance.now()/1000
const position=()=>Math.max(0,Math.min(D,playing?home+now()-base:home))
function sound(){
 if(audio)return audio.resume()
 const Context=window.AudioContext||window.webkitAudioContext
 if(!Context)return Promise.resolve()
 audio=new Context()
 gain=audio.createGain();gain.connect(audio.destination)
 stream=fetch('sound.mp3').then(r=>r.arrayBuffer()).then(data=>audio.decodeAudioData(data)).then(b=>{buf=b}).catch(()=>{$('hint').textContent='音轨加载失败，当前为无声播放。'})
 return audio.resume()
}
const stopSound=()=>{if(source){source.stop();source.disconnect();source=null}}
function play(){
 if(playing||loading||!mode)return
 if(home>=D)home=0
 if(audio?.state==='suspended'){audio.resume().then(()=>{if(audio.state==='running')play()});return}
 base=now()
 if(audio&&buf){
  source=audio.createBufferSource();source.buffer=buf;source.connect(gain)
  source.start(0,home)
 }
 playing=true; $('toggle').textContent='暂停';reveal()
 raf=requestAnimationFrame(tick)
}
function pause(){
 if(!playing)return
 home=position();cancelAnimationFrame(raf);stopSound()
 playing=false; $('toggle').textContent=home>=D?'重看':'播放';reveal()
}
function toggle(){if(playing)pause();else play()}
const step=x=>Math.max(0,Math.min(1,x))
function render(t,force=false){
 const f=Math.min(4607,Math.floor(t*24))
 if(!force&&f===last)return
 last=f
 const time=f/24
 if(mode==='live')engine.draw(time)
 else showStill(time)
 const line=lines.find(x=>time>=x[0]&&time<x[1])
 caption.hidden=!sub||!line
 if(line)caption.textContent=line[2]
 const cut=Math.max(...[47,147,161].map(k=>step(1-Math.abs(time-k)/.36)))
 $('shade').style.opacity=String(Math.max(cut*.96,.97*step((time-187)/1.6)))
 $('end').hidden=time<187.65
 $('end').style.opacity=String(step((time-187.65)/.7))
 bar.value=t
 $('time').textContent=Math.floor(t/60)+':'+String(Math.floor(t%60)).padStart(2,'0')+' / 3:12'
}
function tick(){
 if(!playing)return
 const t=position()
 render(t)
 if(t>=D)pause()
 else raf=requestAnimationFrame(tick)
}
let engine
async function warmup(){
 const {start}=await import('./film.js')
 const mobile=matchMedia('(pointer: coarse)').matches||innerWidth<=800
 if(!canvas.getContext('webgl2',{preserveDrawingBuffer:true})?.getExtension('EXT_color_buffer_float'))throw Error('WebGL 2')
 const film=await start(canvas,mobile?640:960,mobile)
 if(loading)$('wait').textContent='正在准备灯光和反射…'
 film.draw(50);film.draw(home)
 return film
}
function select(next){
 const key=++token,wasPlaying=playing||!mode
 pause();loading=true
 $('live').disabled=next==='live';$('lite').disabled=next==='lite'
 $('wait').textContent=next==='live'?'正在准备三维场景…':'正在准备分镜与声音…'
 poster.hidden=false;$('controls').hidden=true;$('mode').hidden=true
 const task=sound().catch(()=>{})
 async function setup(){
  try{
   if(next==='live'){
    warm??=warmup()
    engine=await warm
   }else await preload(picAt(home)).decode()
   await Promise.all([task,stream])
   if(key!==token)return
   mode=next
   canvas.hidden=mode!=='live';still.hidden=mode!=='lite'
   $('mode').textContent=mode==='live'?'切换省电分镜':'切回 3D 正片'
   $('hint').textContent=!buf?'未能加载音轨，已保留剧情字幕。':mode==='live'?'实时 3D　·　若播放卡顿，可切换到同步分镜。':'省电分镜　·　静帧配完整音轨，保留当前进度。'
   poster.hidden=true;$('controls').hidden=false;$('mode').hidden=false
   $('live').disabled=$('lite').disabled=loading=false
   render(home,true)
   if(wasPlaying&&!document.hidden)play()
   else $('toggle').textContent='播放'
  }catch(e){
   if(key!==token)return
   console.error(e)
   if(next==='live'){warm=null;select('lite');return}
   $('wait').textContent='加载失败，请重新点按播放。'
   $('live').disabled=$('lite').disabled=loading=false
  }
 }
 setup()
}
function seek(t){
 const resume=playing;pause();home=Math.min(D,Math.max(0,t));render(home,true)
 if(resume&&home<D)play()
}
$('live').onclick=()=>select('live')
$('lite').onclick=()=>select('lite')
$('mode').onclick=()=>select(mode==='live'?'lite':'live')
$('toggle').onclick=toggle
$('cc').onclick=()=>{sub=!sub;$('cc').setAttribute('aria-pressed',sub);render(position(),true)}
$('mute').onclick=()=>{muted=!muted;if(gain)gain.gain.value=muted?0:1;$('mute').textContent=muted?'开声':'静音'}
let resume=false
bar.oninput=()=>{resume||=playing;pause();home=+bar.value;render(home,true)}
bar.onchange=()=>{if(resume&&home<D)play();resume=false}
const wide=()=>!!document.fullscreenElement||stage.classList.contains('wide')
function reveal(){
 stage.classList.remove('quiet');clearTimeout(hide)
 if(playing&&wide())hide=setTimeout(()=>stage.classList.add('quiet'),2300)
}
stage.addEventListener('pointermove',e=>{if(e.pointerType==='mouse')reveal()})
stage.addEventListener('focusin',reveal)
box.onclick=e=>{if(loading||!mode||!poster.hidden)return;if(wide()&&playing)reveal();else toggle()}
document.addEventListener('fullscreenchange',()=>{$('full').textContent=wide()?'退出':'全屏';reveal()})
$('full').onclick=async()=>{
 if(document.fullscreenElement)await document.exitFullscreen()
 else if(stage.classList.contains('wide'))stage.classList.remove('wide')
 else try{await stage.requestFullscreen()}catch{stage.classList.add('wide')}
 $('full').textContent=wide()?'退出':'全屏';reveal()
}
document.onvisibilitychange=()=>{if(document.hidden)pause()}
canvas.addEventListener('webglcontextlost',e=>{e.preventDefault();if(mode==='live'){warm=null;select('lite')}})
document.onkeydown=e=>{
 if(e.key==='Escape'&&stage.classList.contains('wide'))$('full').click()
 if(!mode||loading||e.target===bar)return
 if(e.code==='Space'&&e.target.tagName!=='BUTTON'){e.preventDefault();toggle()}
 if(e.key==='ArrowLeft'||e.key==='ArrowRight')seek(position()+(e.key==='ArrowLeft'?-5:5))
}
