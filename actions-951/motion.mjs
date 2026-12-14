// Metres, seconds, Y up. Node transforms are absolute in the action frame.
// Each pose is [x,y,z,yaw,pitch,roll], radians, Euler YXZ. No scene state.
const {sin,cos,PI,exp}=Math, tau=2*PI
const prop=(name,shape,w,h,d,params={})=>({name,shape,w,h,d,...params})
const cup=prop("搪瓷杯","cup",.092,.106,.092)
const phone=prop("手机","phone",.074,.012,.15)
const box=prop("木盒","case",.128,.085,.09)
const tin=prop("茶罐","tin",.083,.14,.083)
const vial=prop("玻璃瓶","bottle",.064,.197,.064)
const cell=prop("电池","cell",.038,.102,.038)
const rig=(title,duration,contact,curve,events,props)=>({title,duration,contact,curve,events,props})
export const library={
 pickup:rig("抓取提起",2.8,"双侧夹点 · 底心","五次缓入缓出，先闭合再提起",
  [[0,"接近"],[.94,"闭合"],[1.32,"握稳"],[1.55,"提起"],[2.48,"保持"]],[cup,phone,box]),
 door:rig("转把开门",3.2,"铰链 · 把轴 · 握点","手部目标跟随把手，先解锁再推门",
  [[0,"伸向把手"],[.72,"握稳"],[.9,"压下"],[1.5,"推开"],[2.94,"停稳"]],
  [prop("木门","wood",.94,2.1,.055,{side:1}),prop("右铰柜门","locker",.56,1.02,.032,{side:-1}),prop("舱门","hatch",1.18,1.65,.102,{side:1})]),
 shake:rig("桌面震动",3,"底心 · 支撑面","青岭站 S03 双频振荡，末段加淡出",
  [[0,"起振"],[.86,"持续"],[2.48,"衰减"]],[cup,tin,phone]),
 tick:rig("指针跳动",2.4,"表盘轴心","青岭站 S06 双脉冲，逐步停稳",
  [[0,"等待"],[.176,"第一跳"],[.27,"停稳"],[1.176,"第二跳"],[1.27,"停稳"]],
  [prop("站钟","clock",.68,.68,.056,{start:216,step:6}),prop("压力表","gauge",.17,.17,.043,{start:-65,step:39}),prop("仪表盘","dial",.34,.235,.07,{start:-50,step:24})]),
 slide:rig("滑落着地",2,"底面 · 台边 · 落点","水平匀速离台，抛物线下落后摩擦制动",
  [[0,"停放"],[.25,"滑动"],[.85,"离台"],[1.15,"着地"],[1.52,"停止"]],[phone,box,cell]),
 tip:rig("倾倒回弹",2.1,"底部右缘 · 侧面","绕支点加速倾倒，两次衰减回弹",
  [[0,"停放"],[.2,"倾斜"],[1.21,"触地"],[1.55,"再触地"],[1.74,"停稳"]],[tin,box,vial]),
 sway:rig("风摆回弹",3.6,"根部 · 八段骨链","逐节延迟，受风后阻尼回摆",
  [[0,"起风"],[.85,"弯曲"],[1.4,"回弹"],[3.25,"归位"]],
  [prop("枝条","twig",.05,1.2,.04,{bend:.57}),prop("帘布","cloth",.85,1.65,.014,{bend:.28}),prop("长旗","flag",.39,1.08,.018,{bend:.72})]),
 reveal:rig("遮挡揭示",2.5,"前景边缘 · 后景中心","正交构图，横向移开前景",
  [[0,"遮挡"],[.32,"移开"],[2,"揭示"]],
  [prop("立柱","pillar",.74,2.7,.74),prop("厢车","van",3.4,1.98,1.45),prop("隔墙","wall",2.12,2.4,.15)])
}
const clamp=x=>Math.min(1,Math.max(0,x))
function smooth(x){x=clamp(x);return x*x*(3-2*x)}
function ease(x){x=clamp(x);return x**3*(10+x*(-15+6*x))}
export function sample(id,p,time,{origin=[0,0,0],speed=1}={}){
 const a=library[id]
 if(!a?.props?.some(q=>q.shape===p.shape)||![p.w,p.h,p.d,speed].every(n=>Number.isFinite(n)&&n>0)
    ||!Number.isFinite(time)||origin.length!==3||!origin.every(Number.isFinite))throw Error("invalid action or rig")
 const t=Math.min(a.duration,Math.max(0,time*speed)),u=(a,b)=>ease((t-a)/(b-a))
 const {w,h,d}=p, nodes={}
 function put(k,x,y,z,ry=0,rx=0,rz=0){
  nodes[k]=[x+origin[0],y+origin[1],z+origin[2],ry,rx,rz]
  if(!nodes[k].every(Number.isFinite))throw Error("invalid transform")
 }
 switch(id){
 case "pickup":{
  const lift=u(1.55,2.48), x=.7*w*u(1.8,2.48), y=Math.max(.09,h*1.28)*lift
  const approach=1-u(0,.94), gap=w*(.5+.31*(1-u(.94,1.32)))
  const grip=y+.54*h+approach*(h+.075),z=approach*d*.44
  put("body",x,y,0)
  put("left",x-gap,grip,z);put("right",x+gap,grip,z)
  put("wrist",x,grip+.66*h+.027,z)
  break
 }
 case "door":{
  const s=p.side
  if(Math.abs(s)!==1)throw Error("hinge side")
  const angle=s*1.12*u(1.5,2.94),turn=s*.55*u(.9,1.4)
  put("body",0,0,0,angle)
  function handle(name,dist,reach){
   const x=s*.84*w-dist*s*cos(turn), z=d*.5+w*.09+reach
   put(name,x*cos(angle)+z*sin(angle),h*.49-dist*s*sin(turn),z*cos(angle)-x*sin(angle),angle,0,turn)
  }
  handle("lever",0,0);handle("wrist",w*.13,w*.5*(1-u(0,.72)))
  break
 }
 case "shake":{
  const phase=tau*(t*6.15+.14*t*t)
  const v=(.65*sin(phase)+.35*sin(phase*.561))*smooth((t-.14)/.72)*(.62+.38*cos(6.2*t)**2)*(1-u(2.48,3))
  put("body",.00044*v,0,.00182*v)
  break
 }
 case "tick":{
  const n=smooth((t-.176)/.094)+smooth((t-1.176)/.094)
  put("needle",0,0,0,0,0,-(p.start+p.step*n)*PI/180)
  break
 }
 case "slide":{
  // The trailing edge clears the ledge at .85 s. Horizontal guide holds orientation.
  const v=Math.max(.58,2.5*w), air=Math.min(.3,Math.max(0,t-.85)),brake=Math.min(.37,Math.max(0,t-1.15))
  const x=w*.5+v*(Math.min(1.15,Math.max(.25,t))-.85+brake-brake**2/.74)
  put("body",x,.5*9.81*(.09-air**2),0)
  break
 }
 case "tip":{
  const bounce=(a,b,k)=>k*Math.max(0,(t-a)*(b-t))*4/(b-a)**2
  const angle=PI/2*clamp((t-.2)/1.01)**2-bounce(1.21,1.55,.147)-bounce(1.55,1.74,.037)
  put("body",.5*w*(1-cos(angle)),.5*w*sin(angle),0,0,0,-angle)
  break
 }
 case "sway":{
  const sign=p.shape==="twig"?1:-1
  let x=0,y=0
  for(let i=0;i<8;i++){
   const r=t-i*.043,f=Math.max(0,r-1.05)
   const roll=-sign*p.bend*(.12+i/8)*ease(r/.82)*cos(7*f)*exp(-2.05*f)*(1-u(3,3.25))
   put("bone"+i,x,y,0,0,0,roll)
   x-=sign*h/8*sin(roll);y+=sign*h/8*cos(roll)
  }
  break
 }
 case "reveal":
  put("body",-w*1.05*u(.32,2),0,d*.58)
  put("target",0,h*.51,-w*.42)
 }
 return {t,phase:a.events.filter(([at])=>t>=at).at(-1)[1],nodes}
}
