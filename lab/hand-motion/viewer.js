'use strict';
const $=id=>document.getElementById(id), movie=$('movie');
const buttons=[...document.querySelectorAll('#chapters button')];
for(const btn of buttons) btn.onclick=()=>{
  movie.currentTime=Number(btn.dataset.start); movie.play().catch(()=>{});
};
movie.ontimeupdate=()=>buttons.forEach((b,i)=>b.classList.toggle('on',i===Math.min(2,Math.floor(movie.currentTime/4))));
movie.onerror=()=>{movie.insertAdjacentHTML('afterend','<a href="demo.mp4">直接播放 MP4</a>')};
const cv=document.querySelector('canvas'), ctx=cv.getContext('2d');
let item, frames, u=0.42, right=true, running=false, speed=1, yaw=-.36, pitch=-.27;
const add=(a,b)=>a.map((x,i)=>x+b[i]),mul=(a,b)=>a.map(x=>x*b);
const cross=([x,y,z],[a,b,c])=>[y*c-z*b,z*a-x*c,x*b-y*a];
function project([x,y,z]){
  const a=Math.cos(yaw),b=Math.sin(yaw),c=Math.cos(pitch),d=Math.sin(pitch);
  x*=right?1:-1; y-=33; z-=88;
  const h=a*y+b*z;
  return [b*y-a*z,x*c-h*d,h*c+x*d];
}
function draw(){
  if(!item)return;
  const w=cv.clientWidth,h=cv.clientHeight,ratio=Math.min(window.devicePixelRatio||1,2);
  if(cv.width!==Math.round(w*ratio)||cv.height!==Math.round(h*ratio)){
    cv.width=Math.round(w*ratio); cv.height=Math.round(h*ratio);
  }
  ctx.setTransform(ratio,0,0,ratio,0,0);ctx.clearRect(0,0,w,h);
  const sc=Math.min(w/249,h/218);
  ctx.translate(w*.49,h*.534);ctx.scale(sc,sc);
  const version=$('version').value, choice=item.variants[version];
  const frame=u*96,idx=Math.min(95,Math.floor(frame)),t=frame-idx;
  function get(n){
    const j=(choice.offset+idx)*63+n*3;
    return [0,1,2].map(i=>(frames[j+i]*(1-t)+frames[j+63+i]*t)/100);
  }
  const points=Array.from({length:20},(_,i)=>get(i));
  const shapes=[];
  function line(a,b,color,width,z=0){
    let p=project(a),q=project(b);
    shapes.push([(p[2]+q[2])/2+z,()=>{
      ctx.beginPath();ctx.moveTo(...p.slice(0,2));ctx.lineTo(...q.slice(0,2));
      ctx.lineWidth=width;ctx.lineCap='round';ctx.strokeStyle=color;ctx.stroke();
    }]);
  }
  function dot(a,color,r){
    const [x,y,z]=project(a);
    shapes.push([z+1,()=>{
      ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fillStyle=color;ctx.fill();
      ctx.lineWidth=1;ctx.strokeStyle='#103531';ctx.stroke();
    }]);
  }
  if(version==='fit'){
    const prop=item.prop,center=add(prop.center,mul(get(20),-1));
    function ring(c,x,y,r){
      let old=add(c,mul(x,r));
      for(let i=1;i<=40;i++){
        const angle=i*Math.PI/20;
        const next=add(c,add(mul(x,r*Math.cos(angle)),mul(y,r*Math.sin(angle))));
        line(old,next,'#e8e5bcaa',1);old=next;
      }
    }
    if(prop.axis){
      const n=prop.axis,base=cross(n,[0,1,0]),x=mul(base,1/Math.hypot(...base)),y=cross(n,x);
      const a=add(center,mul(n,prop.height/2)),b=add(center,mul(n,-prop.height/2));
      ring(a,x,y,prop.radius);ring(b,x,y,prop.radius);
      for(let i=0;i<12;i++){
        const d=add(mul(x,prop.radius*Math.cos(i*Math.PI/6)),mul(y,prop.radius*Math.sin(i*Math.PI/6)));
        line(add(a,d),add(b,d),'#d0e4bd77',.9);
      }
    }else{
      for(let i=0;i<3;i++){
        const dirs=[[1,0,0],[0,1,0],[0,0,1]];ring(center,dirs[i],dirs[(i+1)%3],prop.radius);
      }
    }
  }
  const origin=[0,0,0];
  dot(origin,'#c5ddd5',5);
  for(let i=4;i>=0;i--){
    const color=['#ffb07c','#79eac6','#d7eee7','#bdddd4','#abc9c5'][i];
    const finger=points.slice(4*i,4*i+4);
    line(origin,finger[0],'#92bab1',3,-2);
    if(i>0)line(points[4*i-4],finger[0],'#89aaa3',2,-2);
    for(let j=0;j<4;j++){
      if(j<3)line(finger[j],finger[j+1],color,4.7-j*.35);
      dot(finger[j],color,j===3?5:3.7);
    }
  }
  shapes.sort((a,b)=>a[0]-b[0]);shapes.forEach(s=>s[1]());
  $('phase').textContent=frame<36?'伸手':frame<=60?'握持':'松手';
  $('scrub').value=Math.round(960*u);
}
function run(on){
  running=on;$('play').textContent=on?'Ⅱ':'▶';
}
function select(row){
  item=row;
  for(const btn of $('actions').children)btn.classList.toggle('on',btn.dataset.id===row.id);
  $('version').replaceChildren();
  if(row.fit)$('version').add(new Option('已校准道具','fit'));
  for(const key of Object.keys(row.variants)){
    if(key!=='fit')$('version').add(new Option('真人记录 '+key.toUpperCase()+(key===row.default?' · 代表':' '),key));
  }
  $('name').textContent=row.title;$('code').textContent=row.id;
  choose();
}
function choose(){
  const key=$('version').value;
  $('info').textContent=(key==='fit'?'已校准指尖与道具的接触。':'显示手套记录的开合轨迹，未校准道具。')+
    '拖动旋转，橙色是拇指，绿色是食指。';
  u=.47;run(false);draw();
}
$('version').onchange=choose;
$('flip').onclick=()=>{right=!right;$('flip').textContent=right?'右手 ⇄':'左手 ⇄';draw()};
$('play').onclick=()=>{if(u>=1)u=0;run(!running)};
$('scrub').oninput=e=>{run(false);u=e.target.value/960;draw()};
$('speed').onclick=()=>{speed=speed===1?.5:speed===.5?.25:1;$('speed').textContent=speed+'×'};
$('reset').onclick=()=>{yaw=-.36;pitch=-.27;draw()};
let pointer;
cv.onpointerdown=e=>{cv.setPointerCapture(e.pointerId);pointer=[e.clientX,e.clientY]};
cv.onpointermove=e=>{
  if(!pointer)return;
  yaw+=(e.clientX-pointer[0])*.012; pitch+=(e.clientY-pointer[1])*.012;
  pointer=[e.clientX,e.clientY];draw();
};
cv.onlostpointercapture=()=>{pointer=undefined};
let prev=0;
function tick(time){
  if(running && item){
    u+=Math.min(60,time-prev)*speed/4000;
    if(u>=1)u=0;draw();
  }
  prev=time; requestAnimationFrame(tick);
}
async function start(){
  const [data,bin]=await Promise.all([fetch('catalog.json').then(r=>r.json()),fetch('motions.bin').then(r=>r.arrayBuffer())]);
  frames=new Int16Array(bin);
  for(const i of [7,5,1,2,0,3,4,6]){
    const row=data.data[i],btn=document.createElement('button');
    btn.dataset.id=row.id;btn.textContent=row.title;btn.onclick=()=>{select(row);u=0;run(true);draw()};
    $('actions').append(btn);
  }
  select(data.data[7]);window.addEventListener('resize',draw);
  requestAnimationFrame(tick);
}
start().catch(()=>{$('info').textContent='未能加载动作，请刷新重试。离线请先按说明启动本地服务。'});
