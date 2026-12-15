const el=id=>document.getElementById(id),on=(id,fn)=>el(id).onclick=fn;
const film=el('film'),still=el('still'),monitor=el('monitor'),clock=el('clock');
const names=['alps','dunes','reef'],titles=['雪山','沙海','群岛'],query=new URLSearchParams(location.search);
let speed=1,mode='film',view='30',time=0,playing=false,ready=false,mediaLoad,actor=true,neutral=false;
let engine,shot,address,busy=false,dirty=false,serial=0,liveReady=false,timer=0,runId=0;
const index=()=>Math.min(2,Math.floor(time/5)),frame=()=>Math.min(179,Math.floor(time*12));
const center=n=>(Math.min(179,Math.max(0,n))+.5)/12;
const press=(b,x)=>b.setAttribute('aria-pressed',String(x));
const text=(id,value)=>{const node=el(id);node.textContent=value;node.hidden=!value};
const help=el('help').textContent;
const temp=document.createElement('canvas');temp.width=540;temp.height=960;
const pause=()=>{
 playing=false;runId++;film.pause();clearTimeout(timer);el('play').textContent='播放';
};
function ui(){
 const i=index();
 for(const b of document.querySelectorAll('[data-mode]'))press(b,b.dataset.mode===mode);
 for(const b of document.querySelectorAll('[data-speed]'))press(b,+b.dataset.speed===speed);
 for(const b of document.querySelectorAll('[data-scene]'))press(b,+b.dataset.scene===i);
 for(const b of document.querySelectorAll('[data-view]'))press(b,b.dataset.view===view);
 film.hidden=mode!=='film';monitor.hidden=mode!=='live'||!liveReady;
 still.hidden=mode==='film'||(mode==='live'&&liveReady);
 el('timeline').hidden=mode==='still';el('look').hidden=mode!=='still';el('camera').hidden=mode!=='live';
 el('play').disabled=mode==='film'&&!ready;
 clock.value=time;
 text('tc',time.toFixed(2).padStart(5,'0')+' s');
 text('frame',String(frame()+1).padStart(3,'0')+' / 180');
 text('degrees',Number(el('yaw').value).toFixed(1)+'°');
 text('cm',el('shift').value+' cm');
 text('actor',actor?'隐藏人物':'显示人物');
 text('mat',neutral?'完整材质':'简化材质');
 if(!still.hidden){
  const src=names[i]+'-'+(mode==='still'?view:'30')+'.webp';
  if(still.getAttribute('src')!==src)still.src=src;
 }
 const style={base:'简化材质',30:'完整材质',orbit:'换机位'};
 text('badge',(mode==='film'?'原片':mode==='still'?style[view]:liveReady?'本机三维':'参照图')+' · '+titles[i]);
 text('help',mode==='film'?help:mode==='live'?'三维试镜按设备速度逐帧绘制，上限 12 帧/秒。可随时停住并拖动。每次只保留一景，首次加载约 15–20 MB。':'试试群岛，留意水下沙洲、海面反光和远处岛屿的轮廓。');
}
function videoSeek(){
 if(!ready)return;
 film.currentTime=Math.min(time,film.duration-1/240);
}
async function loadMedia(){
 if(mediaLoad)return mediaLoad;
 text('wait','载入 15 秒节选 · 2.1 MB');
 mediaLoad=(async()=>{
  const resp=await fetch('./track.dat');
  if(!resp.ok)throw Error('HTTP '+resp.status);
  film.muted=true;film.playsInline=true;
  film.src=URL.createObjectURL(new Blob([await resp.arrayBuffer()],{type:'video/mp4'}));film.load();
 })().catch(()=>{mediaLoad=null;failVideo()});
}
function failVideo(){
 if(mode!=='film')return;
 pause();ready=false;mediaLoad=null;setMode('still');
 text('error','此处无法解码原片，已显示实测静帧。也可以点下方原片逐帧版。');
}
film.addEventListener('error',failVideo);
film.onloadedmetadata=()=>{ready=true;if(mode==='film'){text('wait','');videoSeek();ui()}};
film.onended=()=>{if(mode==='film'&&speed>0){pause();time=15;ui()}};
function follow(id){
 if(mode!=='film'||!playing||id!==runId)return;
 time=Math.min(15,film.currentTime);ui();requestAnimationFrame(()=>follow(id));
}
function rewind(id,stamp,from){
 if(mode!=='film'||!playing||id!==runId)return;
 // The browser plays H.264 forwards only. Seek to successive exposure centres.
 const n=Math.max(0,from-Math.floor((performance.now()-stamp)*12/1000));
 if(!film.seeking&&(frame()!==n||!n)){time=n===0?0:center(n);videoSeek();ui()}
 if(!n&&!frame()){pause();return}
 requestAnimationFrame(()=>rewind(id,stamp,from));
}
function liveFailure(e){
 console.warn(e);
 const old=engine;engine=shot=null;old?.destroy();liveReady=false;
 if(mode!=='live')return;
 setMode('still');text('error',(e?.message||'本机三维暂不可用')+'。已切到实测静帧，原片仍可回看。');
}
function askDraw(){
 serial++;dirty=true;if(shot?.stats.scene!==names[index()])liveReady=false;ui();
 if(!busy)draw();
}
async function draw(){
 busy=true;
 try{
  while(dirty&&mode==='live'){
   dirty=false;
   const ticket=serial,t=time,i=index(),begin=performance.now();
   const opt={shift:+el('shift').value/100,yaw:+el('yaw').value,neutral,hideActor:!actor};
   if(!engine){
    text('wait','检查本机 WebGPU…');
    if(!navigator.gpu||!window.DecompressionStream)throw Error('当前浏览器未提供完整的 WebGPU 或解压接口');
    const mod=await import('./gpu.js');address=(await import('./director.js')).address;
    engine=await mod.openGPU(el('gpu'),msg=>liveFailure(Error(msg)));
   }
   if(ticket!==serial)continue;
   const a=address(t);
   const loading=shot?.stats.scene!==a.name;
   if(loading){
    liveReady=false;ui();
    text('wait','载入'+titles[i]+' · '+[15.15,16.42,19.86][i]+' MB');
    shot=await engine.load(a.name,a.frame,opt);
   }else{
    const wait=setTimeout(()=>{if(ticket===serial)text('wait','正在绘制 '+t.toFixed(2)+' 秒…')},300);
    try{await shot.draw(a.frame,opt)}finally{clearTimeout(wait)}
   }
   if(ticket!==serial)continue;
   await engine.read(temp);
   if(ticket!==serial)continue;
   monitor.getContext('2d').drawImage(temp,0,0);
   const elapsed=performance.now()-begin;liveReady=true;
   monitor.dataset.state=JSON.stringify([a.name,a.frame,opt]);
   text('wait','');ui();
   text('note',(engine.startup.identity.fallback?'软件绘制 · ':'')+(loading?'含载入 ':'绘制及回读 ')+Math.round(elapsed)+' ms　·　540 × 960');
   if(playing){
    if(frame()===(speed<0?0:179)){pause();continue}
    timer=setTimeout(()=>{if(playing&&mode==='live'){time=center(frame()+Math.sign(speed));askDraw()}},Math.max(0,1000/(12*Math.abs(speed))-elapsed));
   }
  }
 }catch(e){liveFailure(e)}
 finally{busy=false}
}
function setMode(next){
 pause();serial++;dirty=false;mode=next;liveReady=false;
 text('wait','');text('note','');text('error','');ui();
 if(mode==='still')return;
 if(mode==='film'){if(ready)videoSeek();else loadMedia();return}
 askDraw();
}
function move(t){
 pause();time=Math.max(0,Math.min(15,t));
 if(mode==='live'){askDraw();return}
 ui();if(mode==='film')videoSeek();
}
for(const b of document.querySelectorAll('[data-mode]'))b.onclick=()=>{
 if(mode==='still'&&b.dataset.mode==='live')time=center(index()*60+30);
 setMode(b.dataset.mode);
};
for(const b of document.querySelectorAll('[data-scene]'))b.onclick=()=>move(+b.dataset.scene*5+(mode==='film'?0:center(30)));
for(const b of document.querySelectorAll('[data-speed]'))b.onclick=()=>{
 const resume=playing;pause();speed=+b.dataset.speed;ui();if(resume)el('play').click();
};
for(const b of document.querySelectorAll('[data-view]'))b.onclick=()=>{view=b.dataset.view;ui()};
clock.oninput=()=>move(+clock.value);
on('prev',()=>move(center(frame()-1)));on('next',()=>move(center(frame()+1)));
on('play',async()=>{
 if(playing){pause();return}
 if(speed>0&&frame()===179)move(0);
 if(speed<0&&frame()===0)move(center(179));
 playing=true;const id=++runId;text('play','暂停');
 if(mode==='live'){time=center(frame());askDraw();return}
 if(speed<0){rewind(id,performance.now(),frame());return}
 film.playbackRate=speed;
 try{await film.play();follow(id)}catch(e){if(id===runId){pause();text('error','播放被浏览器中断，可拖动时间条回看或打开下方逐帧版。')}}
});
el('yaw').oninput=el('shift').oninput=()=>move(time);
on('actor',()=>{actor=!actor;move(time)});on('mat',()=>{neutral=!neutral;move(time)});
on('reset',()=>{actor=true;neutral=false;el('yaw').value=el('shift').value=0;move(time)});
document.addEventListener('visibilitychange',()=>{if(document.hidden)pause()});
time=5*Math.max(0,names.indexOf(query.get('scene')));
setMode(query.get('mode')==='still'?'still':'film');
