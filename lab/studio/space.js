import * as T from 'three'
import {finish} from 'materials'
import profile from 'profile'
export function build(room,pump,U,maps){
 const scene=new T.Scene(),w=room.width/2,d=room.length/2,H=room.height
 const batches=new Map(),materials={},shapes={box:new T.BoxGeometry(),tube:new T.CylinderGeometry(1,1,1,24),ring:new T.TorusGeometry(1,.094,9,32),bolt:new T.CylinderGeometry(1,1,1,6)}
 let seed=profile.seed+(pump?31:0)
 const rand=()=>((seed=seed*16807%2147483647)/2147483647)
 const cream=0xcac1a6,blue=0x528180,rust=0x653529,black=0x343738,gold=0xe9a13a,red=0xb5381b,iron=0x646462,white=0xfbf0cc
 for(const kind of ['floor','stone','tile','window','iron','bulb','ceramic'])materials[kind]=finish(U,maps,kind)
 const rig=new T.Object3D()
 function add(type,mat,c,x,y,z,sx,sy,sz,rx=0,ry=0,rz=0){
  const key=type+mat
  if(!batches.has(key))batches.set(key,{type,mat,parts:[]})
  rig.position.set(x,y,z);rig.rotation.set(rx,ry,rz);rig.scale.set(sx,sy,sz);rig.updateMatrix()
  batches.get(key).parts.push([rig.matrix.clone(),new T.Color(c)])
 }
 const box=(...p)=>add('box',...p),beam=(...p)=>box('iron',...p),pi=Math.PI
 function pipe(c,x,y,z,r,len,axis='y',type='tube'){
  add(type,'iron',c,x,y,z,r,len,r,axis==='z'?pi/2:0,0,axis==='x'?pi/2:0)
 }
 function wheel(x,y,z,r,c=red){
  add('ring','iron',c,x,y,z,r,r,r)
  for(let j=0;j<3;j++)beam(c,x,y,z,.09*r,2*r,.12*r,0,0,pi*j/3)
  pipe(iron,x,y,z,.22*r,.18,'z','bolt')
 }
 function panel(id,top,bottom,bg='#18383b'){
  const c=document.createElement('canvas');c.width=768;c.height=352
  const ctx=c.getContext('2d');ctx.fillStyle=bg;ctx.fillRect(0,0,768,352)
  ctx.strokeStyle=ctx.fillStyle='#ffecc3';ctx.lineWidth=6;ctx.strokeRect(12,12,744,328)
  ctx.font='bold 172px sans-serif';ctx.textAlign='center';ctx.fillText(top,384,210,680)
  ctx.font='bold 51px monospace';ctx.fillText(bottom,384,304,680)
  for(let i=0;i<4600;i++){
   ctx.fillStyle='rgba(29,18,13,'+rand()*.7+')';ctx.fillRect(rand()*768,rand()*352,rand()*7,rand()*3)
  }
  materials[id]=finish(U,maps,'label',new T.CanvasTexture(c))
 }
 panel('sign',pump?'P–02':'B   07',pump?'DRAINAGE  /  EAST':'SERVICE   DEPOT')
 panel('alert','440 V','KEEP CLEAR','#812a16')
 panel('unit',pump?'04':'17','EQUIPMENT','#413f30')
 panel('dial','100','0  /  BAR  /  200','#afa481')
 box('floor',0x888581,0,-.10,0,2*w,.2,2*d)
 box('stone',cream,0,H+.18,0,2*w+.8,.36,2*d+.6)
 for(const sign of [-1,1]){
  box('stone',cream,0,H/2,sign*(d+.2),2*w+.4,H,.4)
  box('tile',blue,0,.86,sign*(d-.008),2*w,1.72,.11)
  beam(black,0,1.72,sign*(d-.065),2*w,.079,.054)
 }
 box('stone',cream,w+.2,H/2,0,.4,H,2*d)
 box('tile',blue,w-.012,.86,0,.08,1.72,2*d)
 beam(iron,w-.09,1.72,0,.12,.064,2*d)
 const [low,high,span]=room.opening
 box('stone',cream,-w-.2,low/2,0,.4,low,2*d)
 box('tile',blue,-w+.024,low/2,0,.075,low,2*d)
 box('stone',cream,-w-.2,(H+high)/2,0,.4,H-high,2*d)
 let cursor=-d
 for(let z of room.windows){
  let start=z-span/2
  box('stone',cream,-w-.2,(high+low)/2,(start+cursor)/2,.4,high-low,start-cursor)
  cursor=z+span/2
  box('window',white,-w-.49,(low+high)/2,z,.02,high-low+.09,span+.22)
  box('stone',cream,-w+.12,low,z,.57,.14,span+.3)
  const rows=pump?3:7,cols=pump?4:6
  for(let j=0;j<=rows;j++)beam(black,-w-.04,low+j*(high-low)/rows,z,.11,j%3?.036:.087,span)
  for(let i=0;i<=cols;i++)beam(black,-w-.06,(low+high)/2,z-span/2+span*i/cols,.16,high-low,i%3?.038:.11)
  for(let k=0;k<5;k++)if(rand()<.47)beam(rust,-w+.055,low+.12+rand()*(high-low-.24),z+rand()-.5,.093,.13,1.7,rand()*.6-.28)
 }
 box('stone',cream,-w-.2,(low+high)/2,(d+cursor)/2,.4,high-low,d-cursor)
 for(let i=0;i<4;i++){
  const x=w-.39-i*.29
  pipe(i%2?rust:iron,x,H-.35,0,i===0?.145:.078,2*d,'z')
  pipe(i%2?rust:iron,-w+.12,.3+i*.213,0,.065,2*d,'z')
  for(let z=1-d;z<d;z+=2.35){
   pipe(black,x,H-.35,z,i===0?.175:.098,.115,'z')
   pipe(iron,-w+.12,.3+i*.213,z,.084,.088,'z')
  }
 }
 for(let z of (pump?[-6.94,-3.3,3.25,7.1]:[-12.5,-7.5,-2.5,2.5,7.5,12.5])){
  for(let s of [-1,1]){
   const x=s*(w-.21)
   box('stone',cream,x,H*.5,z,.45,H,.48)
   beam(blue,x,.68,z,.5,1.36,.51)
   beam(black,x,.115,z,.68,.23,.72)
   for(let y of [.36,1.1])for(let dx of [-.13,.13])pipe(iron,x+dx,y,z+.26,.035,.036,'z','bolt')
   beam(rust,x-s*.67,H-.83,z,.15,2.11,.178,0,0,-s*.86)
  }
  for(let y of [H-.16,H-.96])beam(black,0,y,z,2*w,.114,.123)
  for(let i=-w+.5;i<w;i++)beam(iron,i,H-.56,z,.068,1.22,.077,0,0,Math.abs(i%2)===.5?.9:-.9)
  if(!pump){
   for(let i=-1;i<=1;i+=2){
    pipe(black,i*2.12,H-1.4,z,.02,1.37)
    pipe(black,i*2.12,H-2.1,z,.37,.25)
    pipe(gold,i*2.12,H-2.22,z,.31,.044)
   }
  }
 }
 function cable(x,y,z,dx,dy,dz,sag,r=.024){
  const curve=new T.QuadraticBezierCurve3(new T.Vector3(x,y,z),new T.Vector3(x+dx*.5,y+dy*.5-sag,z+dz*.5),new T.Vector3(x+dx,y+dy,z+dz))
  let geo=new T.TubeGeometry(curve,24,r,6,false)
  let obj=new T.InstancedMesh(geo,materials.iron,1)
  obj.setColorAt(0,new T.Color(black));scene.add(obj)
 }
 for(let i=0;i<5;i++)cable(-w+.3,H-1.03,-2.4+i*.076,2*w-.6,-.18,-.48,(pump ? .48 : 1.7)+rand()*(pump ? .82 : 1.9),.016+rand()*.018)
 function plant(x,z,s){
  box('stone',0x888375,x,.115,z,2.02*s,.23,1.31*s)
  beam(black,x,.25,z,1.89*s,.09,1.18*s)
  const y=.3+.47*s
  pipe(blue,x,y,z,.462*s,1.56*s,'x')
  for(let i=-7;i<=7;i++)pipe(i%7?blue:iron,x+i*.102*s,y,z,.51*s,.041*s,'x')
  pipe(iron,x-.88*s,y,z,.19*s,.29*s,'x')
  beam(blue,x+.1,y+.46*s,z,.49*s,.27*s,.51*s)
  const a=x+.71*s
  pipe(rust,a,1.28,z,.165*s,1.65)
  for(let v of [1.38,1.53,2.05]){
   pipe(iron,a,v,z,.254*s,.082)
   for(let i=0;i<7;i++)pipe(black,a+Math.sin(i*.898)*s*.21,v+.05,z+Math.cos(i*.898)*s*.21,.035,.052,'y','bolt')
  }
  if(x<0||z>0)pipe(rust,a,2.1,(z-d)*.5,.158*s,z+d+.14,'z')
  pipe(rust,a,1.65,z+.19,.074,.49,'z');wheel(a,1.65,z+.448,.257*s)
  pipe(iron,x-.36,1.23,z,.026,.64)
  pipe(black,x-.36,1.55,z,.19,.15,'z')
  add('tube','ceramic',white,x-.36,1.55,z+.078,.16,.03,.16,pi/2)
  for(let i=0;i<=20;i++){
   let a=-2.32+i*.232
   beam(black,x-.36+Math.sin(a)*.13,1.55+Math.cos(a)*.13,z+.102,.007,i%5?.013:.032,.008,0,0,-a)
  }
  beam(red,x-.34,1.6,z+.102,.012,.15,.011,0,0,-.5)
  pipe(black,x-.36,1.55,z+.113,.023,.013,'z')
  for(let j=0;j<8;j++){
   const a=j*.7854
   pipe(iron,x-.76*s,y+Math.sin(a)*.37*s,z+Math.cos(a)*.37*s,.047,.14,'x','bolt')
  }
  for(let j=0;j<12;j++)beam(black,x-.787*s,y-.24*s+j*.044*s,z,.016,.018,.56*s)
  for(let i of [-.54,.54])beam(black,x+i*s,.36,z,.16,.25,1.03*s)
  box('unit',white,x+.08,y+.47*s,z+.268*s,.35,.145,.02)
 }
 function rack(x,z){
  beam(blue,x,1.05,z,1.25,2.1,.48)
  for(let i=-1;i<2;i+=2){
   beam(iron,x+.296*i,1.11,z+.245,.562,1.92,.065)
   for(let j=0;j<10;j++)beam(black,x+.296*i,1.65+j*.032,z+.284,.39,.016,.017)
   beam(black,x+i*.095,1.07,z+.316,.034,.29,.068)
  }
  box('alert',white,x-.26,1.34,z+.29,.38,.19,.016)
 }
 if(pump){
  for(let i=0;i<3;i++)plant(2.29,-5.85+3.12*i,1.04)
  plant(-2.15,-5.29,.91);rack(-.42,-7.62)
  for(let i=0;i<3;i++){
   pipe(i?blue:rust,-3.24+i*.36,1.74,-6.93,.145,3.48)
   pipe(iron,-3.24+i*.36,2.45,-6.93,.2,.124)
  }
  for(let x of [-2.,-1.74,-1.49])pipe(rust,x,3.15,0,.1,15.8,'z')
  box('sign',white,.19,2.81,-d+.08,2.34,1.056,.07)
 }else{
  for(let i=0;i<2;i++)rack(3.67+i*1.37,-12.57)
  for(let j=0;j<37;j++)beam(j%4?iron:black,0,.069+j*.125,-d+.135,5.54,.117,.16)
  for(let x of [-2.9,2.9])beam(black,x,2.46,-d+.16,.28,4.92,.46)
  box('sign',white,0,5.67,-d+.14,3.32,1.47,.11)
  for(let z of [-6.2,.7,6.9]){
   box('stone',cream,w-1.05,1.23,z,2.08,.17,3.82)
   for(let x of [w-1.88,w-.2])for(let v of [z-1.63,z+1.63])beam(black,x,.58,v,.12,1.16,.12)
   for(let i=0;i<13;i++)pipe(rand()>.5?iron:rust,w-1.4+rand(),1.52,z+rand()*2.94-1.47,.098,.41)
  }
  for(let x of [-.81,.81]){beam(black,x,.011,0,.118,.022,2*d);beam(iron,x,.03,0,.063,.024,2*d)}
  for(let z=-d+.5;z<d;z+=.68)for(let x of [-.9,.9])beam(rust,x,.028,z,.29,.054,.095)
  for(let z of [-7.5,2.5,7.5])for(let i=0;i<3;i++){
   let x=-w+1.06+i*.66
   pipe(i%2?rust:blue,x,.46,z,.302,.92)
   for(let y of [.04,.29,.61,.92])pipe(black,x,y,z,.316,.031)
   pipe(iron,x+.1,.93,z+.12,.05,.03)
  }
  for(let z of [-9,-2,5]){
   for(let i=0;i<4;i++)beam(iron,3.13,.69+i*.34,z,.081,.079,4.5)
   for(let k of [-2,0,2])beam(rust,3.13,.76,z+k,.11,1.52,.1)
  }
  beam(black,3.13,.735,2.38,.23,1.41,.19)
  pipe(iron,3.13,1.03,2.5,.122,.34,'z')
  wheel(3.13,1.03,2.72,.444)
  // Track service trolley, wheel flanges on both rails.
  const Z=-2.92
  for(let x of [-.81,.81])for(let dz of [-.82,.82]){
   pipe(black,x,.267,Z+dz,.224,.162,'x')
   pipe(rust,x+Math.sign(x)*.09,.267,Z+dz,.241,.052,'x')
   pipe(iron,x+Math.sign(x)*.13,.267,Z+dz,.097,.06,'x','bolt')
  }
  beam(black,0,.49,Z,2.15,.246,2.51)
  beam(gold,0,.61,Z,2.18,.12,2.54)
  for(let i=-4;i<=4;i++)beam(black,.238*i,.554,Z+1.278,.113,.229,.021,0,0,-.45)
  for(let i=-1;i<=1;i++)beam(blue,i*.567,.99,Z-.33,.552,.67,1.26)
  for(let i=-1;i<=1;i++)for(let j=0;j<7;j++)beam(black,i*.567,.863+j*.051,Z+.312,.382,.029,.02)
  beam(iron,0,1.36,Z-.33,1.81,.104,1.38)
  for(let x of [-.96,.96]){
   pipe(gold,x,1.03,Z+1.15,.042,.81)
   pipe(iron,x,1.37,Z+1.15,.052,.14)
  }
  pipe(gold,0,1.426,Z+1.15,.04,1.97,'x')
  box('unit',white,0,1.036,Z+.333,.45,.2,.033)
  for(let j=0;j<2;j++)pipe(red,-.66+j*.282,.98,Z+.74,.112,.62)
  for(let j=0;j<9;j++)pipe(iron,.32,1.18,Z+.63+j*.04,.188,.03,'z')
  for(let x of [-.74,.74]){
   pipe(black,x,.546,Z+1.308,.096,.09,'z')
   box('bulb',0xff3212,x,.546,Z+1.37,.115,.085,.027)
  }
  cable(.79,1.37,Z-.91,.46,-1.34,2.87,.33,.029)
 }
 for(let i=0;i<8;i++){
  let x=(rand()-.5)*2*w
  cable(x,.042,-d+rand()*2,(rand()-.5)*5,0,2+rand()*4,-.11,.022)
 }
 const [x,y,z]=room.practical
 pipe(black,x,y+.2,z,.23,.14);pipe(black,x,(H+y)/2,z,.015,H-y)
 add('tube','bulb',0xffb557,x,y+.033,z,.109,.174,.109)
 pipe(black,x,y-.064,z,.142,.026)
 for(let i=0;i<6;i++)pipe(iron,x+.12*Math.sin(i*1.047),y+.027,z+.12*Math.cos(i*1.047),.009,.23)
 for(let i=0;i<480;i++){
  const X=(rand()-.5)*2*w,Z=(rand()-.5)*2*d
  if(Math.abs(X)<1.58&&rand()<.85)continue
  let a=.016+.135*rand()**3
  box('stone',rand()>.5?cream:iron,X,a*.12,Z,a,a*.26,a*(.42+rand()),.11,rand()*pi,.04)
 }
 for(let i=0;i<28;i++){
  let x=(rand()-.5)*2*(w-.5)
  box('stone',rand()>.5?cream:gold,x,.009,(rand()-.5)*d*1.75,.124,.016,.19,0,rand()*3)
 }
 const glass=[],floor=[]
 for(const {type,mat,parts} of batches.values()){
  const batch=new T.InstancedMesh(shapes[type],materials[mat],parts.length)
  parts.forEach(([m,c],i)=>{batch.setMatrixAt(i,m);batch.setColorAt(i,c)})
  if(mat==='window'||mat==='bulb')glass.push(batch)
  if(mat==='floor')floor.push(batch)
  scene.add(batch)
 }
 return {scene,glass,floor}
}
