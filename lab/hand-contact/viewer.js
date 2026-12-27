'use strict';
const el=id=>document.getElementById(id), video=document.querySelector('video');
const tabs=[...document.querySelectorAll('#tabs button')],clips=[...document.querySelectorAll('#clips button')];
const tips=['看拇指根部和掌心的连接，再看两个指腹如何夹住薄片。','看四指如何绕住杯壁。放回桌面后，拇指才松开。','留意掌心围住圆果的弧度，切到全景看手肘如何配合。'];
const ids=['HM-008','HM-006','HM-002'];
const pads=['拇指','食指','中指','无名指','小指'].map(name=>{
  const row=document.createElement('div');
  row.className='row';row.innerHTML='<span>'+name+'</span><div><i></i></div><output>—</output>';
  el('pads').appendChild(row);return [row.querySelector('i'),row.querySelector('output')];
});
let old=false,rate=1,rows,version=0,pending=null;
const active=(array,k)=>array.forEach((b,i)=>b.setAttribute('aria-pressed',String(i===k)));
const current=()=>Math.min(old?287:575,Math.max(0,Math.floor(video.currentTime*24+.00001)));
function show(){
  if(pending!==null)return;
  const f=current(),i=f%288,clip=Math.floor(i/96);
  active(tabs,old?2:Math.floor(f/288));active(clips,clip);
  el('play').textContent=video.paused?'播放':'暂停';
  el('code').textContent=ids[clip];el('tip').textContent=tips[clip];
  const row=rows?.[i];
  if(!row)return;
  el('phase').textContent=['伸手','握持','松手'][row[7]]+'  ·  '+String(i%96+1).padStart(2,'0')+'/96';
  el('status').textContent=old?'旧版没有手臂和指腹形变数据':'新版模型 · 按画面同步显示';
  el('wrist').textContent=old?'—':row[0].toFixed(1)+'°';
  el('elbow').textContent=old?'—':row[1].toFixed(1)+'°';
  pads.forEach(([bar,label],k)=>{
    const x=row[k+2];
    bar.style.width=(old?0:x/1.4*100)+'%';
    label.textContent=old?'—':x.toFixed(2);
  });
}
function seek(f, previous, play){
  const token=++version;
  const update=()=>{
    if(token!==version)return;
    pending=null;
    video.currentTime=(f+.12)/24;video.playbackRate=rate;
    if(play)video.play().catch(()=>{});else video.pause();
    show();
  };
  pending=f;
  if(old!==previous){
    old=previous;video.src=old?'old.mp4':'demo.mp4';
    video.addEventListener('loadedmetadata',update,{once:true});video.load();
  }else if(!video.readyState)video.addEventListener('loadedmetadata',update,{once:true});
  else update();
}
tabs.forEach((b,i)=>b.onclick=()=>seek((pending??current())%288+(i===1?288:0),i===2,!video.paused));
clips.forEach((b,i)=>b.onclick=()=>seek((current()>=288?288:0)+96*i,old,true));
el('play').onclick=()=>video.paused?video.play():video.pause();
el('slow').onclick=()=>{rate=rate===1?.5:rate===.5?.25:1;video.playbackRate=rate;el('slow').textContent=rate+'×'};
el('back').onclick=()=>seek(Math.max(0,current()-1),old,false);
el('next').onclick=()=>seek(Math.min(old?287:575,current()+1),old,false);
for(const type of ['pause','play','ended','seeked','loadedmetadata'])video.addEventListener(type,show);
let prev=-1;
function tick(){if(prev!==current()){prev=current();show()}requestAnimationFrame(tick)}
fetch('monitor.json').then(r=>r.json()).then(data=>{rows=data;show()}).catch(()=>el('status').textContent='未载入动作数据，请刷新重试。');
tick();
