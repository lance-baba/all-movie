import * as T from 'three'
const r=new T.WebGLRenderer({antialias:true,preserveDrawingBuffer:true}),S=new T.Scene(),cam=new T.PerspectiveCamera(30,2,.1,120)
r.setSize(1120,560);r.shadowMap.enabled=true;r.shadowMap.type=T.PCFSoftShadowMap
r.toneMapping=T.ACESFilmicToneMapping;r.toneMappingExposure=1.07
let state=17;const rnd=()=>((state=state*16807%2147483647)/2147483647),pi=Math.PI
function add(p,o,x=0,y=0,z=0){p.add(o);o.position.set(x,y,z);return o}
const group=(p,...a)=>add(p,new T.Group(),...a)
const mat=(color,opt)=>new T.MeshStandardMaterial({color,...opt})
function mesh(p,g,m,...a){const o=add(p,new T.Mesh(g,m),...a);o.receiveShadow=o.castShadow=true;return o}
function box(p,w,h,d,m,...a){return mesh(p,new T.BoxGeometry(w,h,d),m,...a)}
function disc(p,rad,h,m,...a){let o=mesh(p,new T.CylinderGeometry(rad,rad,h,80),m,...a);o.rotation.x=pi/2;return o}
function paint(w,h,fn){
 let c=document.createElement('canvas');c.width=w;c.height=h
 let k=c.getContext('2d');fn(k,w,h)
 let t=new T.CanvasTexture(c);t.colorSpace=T.SRGBColorSpace;t.anisotropy=4;return t
}
const wood=paint(1536,1024,(k,w,h)=>{
 k.fillStyle='#503226';k.fillRect(0,0,w,h)
 for(let i=0;i<18500;i++){k.fillStyle=rnd()>.5?'#ffc69316':'#120d132d';k.fillRect(rnd()*w-150,rnd()*h,13+rnd()*440,1+rnd()*2)}
 for(let y=0;y<h;y+=220){k.fillStyle='#180e0d';k.fillRect(0,y,w,6)}
})
const ink='#24363a',red='#ab3426'
function sheet(type){
 return paint(1500,1000,(k,w,h)=>{
 const bg=k.createRadialGradient(815,446,230,810,455,840);bg.addColorStop(0,'#e2d1a9');bg.addColorStop(1,'#ad895d')
 k.fillStyle=bg;k.fillRect(0,0,w,h)
 for(let i=0;i<60000;i++){k.fillStyle=rnd()>.5?'#433b2b11':'#ffffff14';k.fillRect(rnd()*w,rnd()*h,rnd()*6,1+rnd()*3)}
 const txt=(v,x,y,size,col=ink,ang=0)=>{
 k.save();k.translate(x,y);k.rotate(ang);k.fillStyle=col;k.font='bold '+size+'px "Noto Serif CJK SC"';k.textAlign='center';k.fillText(v,0,0);k.restore()}
 const line=(x,y,a,b,col=ink,d=3)=>{k.strokeStyle=col;k.lineWidth=d;k.beginPath();k.moveTo(x,y);k.lineTo(a,b);k.stroke()}
 const stamp=(label,x,y,ang=-.23)=>{
 k.save();k.translate(x,y);k.rotate(ang);k.globalAlpha=.74;k.strokeStyle=red;k.lineWidth=8;k.strokeRect(-162,-62,324,124);txt(label,0,26,69,red);k.restore()}
 k.strokeStyle=ink;k.lineWidth=5;k.strokeRect(46,44,1408,912);k.lineWidth=1.5;k.strokeRect(57,55,1386,890)
 if(type==='notice'){
 txt('南 岛 渡 口',750,183,56);line(130,246,1370,246)
 txt('停 航 公 告',750,442,121);txt('跨海大桥明晨六时通车',750,584,58)
 txt('今晚末班船后，本航线停运。',750,711,62);stamp('南岛渡运',1117,830)
 }else if(type==='school'||type==='ticket'){
 txt('南 岛 客 渡  ·  单 程 票',730,189,75);line(100,266,1400,266)
 txt('青 石 码 头    →    南 岛',747,480,94)
 txt('末 班     17 : 30',560,684,92);txt('贰 元',1170,687,95,red)
 line(100,756,1400,756);txt('NO.  0 0 1 7 2 3',385,880,49,red);txt('当日有效',1180,866,55)
 if(type==='ticket')stamp('已 检',977,535,-.4)
 }else if(type.startsWith('names')){
 txt('末班船改时联名簿',750,171,78)
 txt('九月二日起，末班改为十七点三十一分。',750,313,56)
 line(104,372,1390,372)
 const names='陈玉兰 林江 许海生 王金凤 郑建国 张秋菊 林小东 蔡文 徐福生 顾小梅 周铁 戴晓云 叶雨 丁川 朱水明 林平 宋小芳 赵兰 夏明 杨阿根 金秀 罗方 何远山'.split(' ')
 names.forEach((n,i)=>txt(n,196+217*(i%6),490+123*Math.floor(i/6)+19*rnd(),54+13*rnd(),i%4?'#243845':'#343331',rnd()*.21-.16))
 stamp('同 意',1253,822)
 }else{
 txt(type==='ledger'?'南 岛 渡 口   /   收 支 簿':'南 岛 渡 口   /   航 班 记 录',750,165,63)
 for(let i=0;i<6;i++)line(108,230+i*124,1390,230+i*124,'#405962',2)
 for(const x of [484,938])line(x,230,x,850,'#405962',2)
 for(let i=0;i<5;i++){
 let y=316+i*124
 txt('九月 '+(i+(type==='ledger'?1:type==='times'?2:13))+' 日',302,y,54)
 txt(type==='ledger'?['船票','橡皮','铅笔','煤油','船票'][i]:'青石 — 南岛',710,y,55)
 txt(type==='ledger'?['2.00','0.50','0.30','4.00','2.00'][i]:'17 : 31',1157,y,65,i===1?red:ink,.035*rnd()-.025)
 }}
 })
}
const desk=box(S,68,43,.7,mat(0xffffff,{map:wood,bumpMap:wood,bumpScale:.16}),0,0,-.37)
const brass=mat(0x956638,{metalness:.42,roughness:.42}),dark=mat(0x211b18),cream=mat(0xbfa37e)
let scenes={}
for(const name of ['notice','school','ticket','ledger','times','times2','names','names2','clock']){
 const p=scenes[name]=group(S)
 const note=group(p,0,0,.04);note.rotation.z=name==='ticket'?-.14:name==='notice'?.02:.064
 box(note,15.55,10.6,.21,mat(0x193631),0,0,.11)
 box(note,15.14,10.13,.27,cream,0,0,.34)
 mesh(note,new T.PlaneGeometry(15,10),mat(0xffffff,{map:sheet(name)}),0,0,.49)
 for(let j=0;j<4;j++)mesh(note,new T.TorusGeometry(.29,.047,8,22),brass,-7.45,-3+j*2,.47).rotateX(pi/2)
 const pen=group(p,8.66,-.6,.25);pen.rotation.z=-.38
 box(pen,.37,9,.39,mat(0x962913));box(pen,.4,.83,.42,brass,0,3.6,0)
 mesh(pen,new T.ConeGeometry(.26,1.23,10),cream,0,-5.1,0).rotation.z=pi
}
const clock=group(S,-9,3,1)
disc(clock,3.55,1.85,brass)
const face=paint(900,900,k=>{
 k.fillStyle='#c0aa7e';k.fillRect(0,0,900,900);k.translate(450,450);k.fillStyle=ink;k.font='bold 72px serif';k.textAlign='center'
 for(let i=0;i<60;i++){
 k.save();k.rotate(i*pi/30);k.fillRect(-3,-422,6,i%5?19:47);k.restore()
 if(i%5===0)k.fillText(i/5||12,315*Math.sin(i*pi/30),25-315*Math.cos(i*pi/30))
 }
 k.font='32px serif';k.fillText('N A N D A O',0,-128)
})
mesh(clock,new T.CircleGeometry(3.32,88),mat(0xffffff,{map:face}),0,0,.94)
mesh(clock,new T.TorusGeometry(3.39,.14,10,80),brass,0,0,1)
function hand(l,w,m,z,angle){const o=group(clock,0,0,z);box(o,w,l,.06,m,0,l*.39,0);o.rotation.z=angle;return o}
hand(2,.17,dark,1.06,-5.5*pi/6);hand(3.32,.114,dark,1.15,-pi);const second=hand(3.48,.039,mat(0x991f0b),1.24,0)
disc(clock,.19,.16,brass,0,0,1.29)
add(S,new T.HemisphereLight(0x9bceff,0xffbe8a,.73),0,1,1)
const key=add(S,new T.PointLight(0xffcb88,388,50,2),-5,4,10);key.castShadow=true;key.shadow.mapSize.set(768,768);key.shadow.bias=-.001
add(S,new T.PointLight(0x96caff,170,40,2),11,-5,9)
window.draw=(name,t,u)=>{
 for(let id in scenes)scenes[id].visible=id===name
 const [x,y,z]=({clock:[-8.6,2.63,16],notice:[0,0,25],school:[-1,.8,23],ticket:[.4,-1,17],ledger:[0,1.32,19],times:[2.15,.21,14],times2:[3.95,-1,11],names:[-.4,2.14,17],names2:[.14,-1.43,17]})[name]
 const a=x+(u-.5)*(name==='names2'?4:1.38),b=y-.6*u
 cam.position.set(a+1.7-u,b-5,z*(1.045-.095*u));cam.lookAt(a,b,.5);cam.rotateZ((.5-u)*.046)
 second.rotation.z=-Math.floor(t+43)*pi/30
 key.position.x=-5+1.28*Math.sin(t*.42);r.render(S,cam)
 return r.domElement.toDataURL('image/jpeg',.95).split(',')[1]
}
