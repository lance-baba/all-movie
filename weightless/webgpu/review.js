import {openGPU} from './gpu.js';
const $=s=>document.querySelector(s), all=s=>Array.from(document.querySelectorAll(s));
const scenes=['alps','dunes','reef'], sizes=[15.1,16.4,19.9],titles=['雪山','沙海','群岛'];
const manual=$('#try');
const bar=$('#split'),box=$('figure'),canvas=$('#monitor'),run=$('#run'),status=$('#status');
let index=0,mode=1,pos=50,enabled=false,busy=false,interrupted=false,live=false;
let gpu=null,shot=null,loaded=-1,drawTask=null,version=0;
const choice=(selector,i)=>all(selector+' button').forEach((a,k)=>a.setAttribute('aria-pressed',String(k===i)));
function move(p){
 pos=Math.max(0,Math.min(100,Math.round(p)));
 bar.setAttribute('aria-valuenow',pos);box.style.setProperty('--x',pos+'%');
 $('#a').hidden=pos<20;$('#b').hidden=pos>74;
}
function pointer(e){const r=box.getBoundingClientRect();move(100*(e.clientX-r.left)/r.width)}
bar.onpointerdown=e=>{bar.setPointerCapture(e.pointerId);pointer(e)};
bar.onpointermove=e=>{if(bar.hasPointerCapture(e.pointerId))pointer(e)};
bar.onkeydown=e=>{if(['ArrowLeft','ArrowRight'].includes(e.key)){move(pos+(e.key==='ArrowLeft'?-3:3));e.preventDefault()}};
function display(active){
 live=active;
 $('#new').hidden=$('#old').hidden=active;
 canvas.hidden=!active;bar.hidden=active||mode!==1;
 $('#modes').hidden=active;$('#camera').hidden=!active||busy;
 $('#caption').textContent=active?'本机绘制 · 540 × 960　可调整时间与机位。':'同机位静帧，左右拖动对照。右侧由 SwiftShader 渲染。';
 if(active){$('#a').hidden=true;$('#b').hidden=false;$('#b').textContent='本机 WebGPU'}
 else{$('#b').textContent='WebGPU';move([100,pos,0][mode])}
}
function prompt(){
 manual.hidden=!enabled||live;manual.disabled=!enabled;
 run.disabled=!enabled;
 run.textContent=!enabled?'本机暂不可实测':loaded===index?'重新测试 60 帧':'本机实测 60 帧　·　约 '+sizes[index]+' MB';
}
function select(i){
 if(busy)return;
 index=i;mode=1;pos=50;
 choice('#scenes',i);choice('#modes',1);
 $('#old').src=scenes[i]+'-cpu.webp';$('#new').src=scenes[i]+'-gpu.webp';
 $('.meter').hidden=true;display(false);prompt();
 if(enabled)status.textContent='试镜和实测仅加载'+titles[i]+'。测试完成后可手动横移相机。';
}
all('#scenes button').forEach((a,i)=>a.onclick=()=>select(i));
all('#modes button').forEach((a,i)=>a.onclick=()=>{mode=i;pos=50;choice('#modes',i);display(false)});
function setBusy(v){
 busy=v;all('nav button, #modes button, #camera input, #camera button').forEach(a=>a.disabled=v);
 run.disabled=false;
}
function fail(message){
 interrupted=true;enabled=false;setBusy(false);display(false);prompt();
 $('#device').textContent='静帧模式';status.textContent='本机实测未完成，静帧仍可对照。'+message;
}
function labels(){
 $('#frame').textContent=(Number($('#at').value)+1)+' / 60';
 $('#offset').textContent=$('#move').value+' cm';
}
function redraw(){
 if(!live||busy||!shot)return;
 labels();version++;
 if(drawTask)return;
 drawTask=(async()=>{
  try{let v;
   do{v=version;await shot.draw(+$('#at').value,+$('#move').value/100);await gpu.read(canvas);canvas.dataset.revision=String(v)}while(v!==version&&live&&!busy);
  }catch(e){fail(e.message)}finally{drawTask=null}
 })();
}
$('#move').oninput=$('#at').oninput=redraw;
$('#reset').onclick=()=>{$('#move').value=0;$('#at').value=30;redraw()};
$('#still').onclick=()=>{mode=1;pos=50;choice('#modes',1);display(false);prompt()};
document.addEventListener('visibilitychange',()=>{if(document.hidden&&busy)interrupted=true});
function deviceName(i){
 if(i.fallback)return '软件渲染 · '+(i.architecture||i.vendor||'回退设备');
 return 'WebGPU 可用'+(i.vendor?' · '+i.vendor:'');
}
manual.onclick=()=>start(false);
run.onclick=()=>start(true);
async function start(measure){
 if(busy){interrupted=true;status.textContent='正在停止…';return}
 setBusy(true);interrupted=false;manual.hidden=true;run.textContent='停止测试';
 $('.meter').hidden=true;$('#camera').hidden=true;
 const began=performance.now(),cold=loaded!==index;
 try{
  if(drawTask)await drawTask;
  if(!gpu){
   status.textContent='准备着色器…';
   gpu=await openGPU($('#gpu'),fail);
   $('#device').textContent=deviceName(gpu.startup.identity);
  }
  if(interrupted)return;
  status.textContent='正在准备画面…';
  if(cold){
   status.textContent='加载'+titles[index]+'的三维数据…';
   loaded=-1;shot=await gpu.load(scenes[index]);loaded=index;
  }else await shot.draw(30);
  if(interrupted)return;
  const firstMS=performance.now()-began;
  await gpu.read(canvas);
  display(true);
  if(!measure){
   $('#at').value=30;$('#move').value=0;labels();
   status.textContent='手动试镜中。改变相机位置可观察人物与远景的相对移动。';
   return;
  }
  $('#first').textContent=(firstMS/1000).toFixed(2);
  $('#first').nextElementSibling.textContent=cold?'首次出图 · 秒':'再次出图 · 秒';
  $('#duration').textContent=$('#fps').textContent='—';$('.meter').hidden=false;
  let duration=0,last=performance.now();
  for(let k=0;k<60;k++){
   if(interrupted)return;
   duration+=await shot.draw(k);
   // Mirror the actual texture independently of the compositor. Readback time is excluded.
   if(performance.now()-last>180||k===59){await gpu.read(canvas);last=performance.now()}
   status.textContent='正在绘制　'+(k+1)+' / 60 帧';
   $('#b').textContent='本机 WebGPU';
  }
  if(interrupted)return;
  if(!duration)throw Error('浏览器计时精度不足');
  const fps=60000/duration;
  $('#duration').textContent=(duration/60).toFixed(1);$('#fps').textContent=fps.toFixed(2);
  status.textContent=(fps>=24?'达到 24 fps 预览速度。':fps>=12?'达到 12 fps 试剪速度。':'本次低于 12 fps。')+'结果仅保留在本机。';
  $('#at').value=59;$('#move').value=0;labels();
 }catch(e){fail(e.message)}
 finally{
  setBusy(false);prompt();
  if(interrupted){display(false);$('.meter').hidden=true;if(enabled)status.textContent='本轮已停止，未计入成绩。'}
  else if(live)display(true);
 }
};
async function detect(){
 try{
  if(!navigator.gpu||!window.DecompressionStream)throw Error();
  const adapter=await navigator.gpu.requestAdapter({powerPreference:'high-performance'});
  if(!adapter)throw Error();
  const info=adapter.info||{};
  $('#device').textContent=deviceName({fallback:info.isFallbackAdapter||adapter.isFallbackAdapter,architecture:info.architecture,vendor:info.vendor});
  enabled=true;prompt();
 }catch{
  $('#device').textContent='静帧模式';
  status.textContent='当前浏览器未提供所需的 WebGPU 或解压功能。静帧可正常对照，也可用最新版 Safari 或 Chrome 打开。';
  prompt();
 }
}
detect();
