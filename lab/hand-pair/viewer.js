'use strict';
const el=id=>document.getElementById(id),video=document.querySelector('video');
const keys=[...el('chapters').children],starts=[0,42,133,169];
const names=['靠近','扶稳','转动','松指回位','提起','移到右侧','落桌','松手'];
const tips=[
 '看左手先扶住瓶身，再看右手从上方扣住红盖。',
 '左手稳住瓶身，右手五指从瓶盖外圈合拢。',
 '观察红盖上的白色标记。右手带着盖子一起转，瓶身上的叶子保持朝前。',
 '右手短暂张开并回位。这时白色标记应停在原处。',
 '盖子越过瓶颈，左手仍扶住瓶身。',
 '右手把盖子移到右侧，左手开始撤开。',
 '盖子落到桌面后，右手才松开。',
 '红盖留在桌面，双手退出操作区。'];
const now=()=>Math.max(0,Math.min(215,Math.floor(video.currentTime*24+.00001)));
let data,prev=-1,rate=1;
function show(){
 const i=now(),c=starts.reduce((p,a,k)=>i>=a?k:p,0);
 keys.forEach((b,n)=>b.setAttribute('aria-pressed',String(n===c)));
 el('play').textContent=video.paused?'播放':'暂停';
 el('slider').value=i;
 if(!data)return;
 const [phase,angle,l,r,t]=data[i];
 el('phase').textContent=names[phase]+' · '+(i+1)+'/216';
 el('tip').textContent=tips[phase];
 el('turn').textContent=Math.min(5,Math.ceil(angle/32))+' / 5';
 el('angle').textContent=Math.min(160,Math.round(angle))+'°';
 el('stamp').textContent='原记录 '+t.toFixed(2)+' 秒';
 el('line').setAttribute('transform','translate('+(320*i/215)+' 0)');
}
function seek(i,run=false){
 if(!run)video.pause();
 video.currentTime=(Math.min(215,Math.max(0,i))+.1)/24;
 if(run)video.play().catch(()=>{});
 show();
}
keys.forEach((b,i)=>b.onclick=()=>seek(starts[i],true));
el('play').onclick=()=>video.paused?video.play():video.pause();
el('back').onclick=()=>seek(now()-1);
el('next').onclick=()=>seek(now()+1);
el('slider').oninput=e=>seek(Number(e.target.value));
el('slow').onclick=()=>{rate=rate===1?.5:rate===.5?.25:1;video.playbackRate=rate;el('slow').textContent=rate+'×'};
for(const name of ['play','pause','ended','loadedmetadata','seeked'])video.addEventListener(name,show);
fetch('monitor.json').then(r=>r.json()).then(rows=>{
 data=rows;
 for(const [which,ch] of [['left',2],['right',3]]){
  el(which).setAttribute('d',data.map((row,i)=>(i?'L':'M')+(320*i/215)+','+(96-12*row[ch])).join(' '));
 }
 show();
}).catch(()=>el('tip').textContent='未加载同步读数，请刷新后重试。');
function tick(){if(now()!==prev){prev=now();show()}requestAnimationFrame(tick)}
show();tick();
