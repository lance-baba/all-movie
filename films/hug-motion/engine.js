/* Canvas stage. All times in seconds from the first story frame. */
const C=require('@napi-rs/canvas'), {createCanvas,Path2D}=C
const {sin,cos,sqrt,PI,exp,pow,abs,min,max}=Math, tau=2*PI
const clamp=x=>max(0,min(x,1)), mix=(a,b,k)=>a+(b-a)*k
function smooth(a,b,t){const u=clamp((t-a)/(b-a));return u*u*(3-2*u)}
function track(t,...p){let [s,x]=p[0];for(let [end,y] of p.slice(1)){
 if(t<=end)return mix(x,y,smooth(s,end,t));s=end;x=y}return x}
function rnd(i){const u=sin(i*37.715+17.45)*19742.092;return u-Math.floor(u)}
function jump(t,a,b,from,to,arc){
 const k=clamp((t-a)/(b-a))
 return [mix(from[0],to[0],k),mix(from[1],to[1],k)-4*arc*k*(1-k)]
}
const stroke='#332032'
function stage(c){
 c.lineCap='round';c.lineJoin='round'
 function ink(p,f,l,w){if(f){c.fillStyle=f;c.fill(p)}if(l){c.strokeStyle=l;c.lineWidth=w||1;c.stroke(p)}}
 const path=(s,f,l,w)=>ink(new Path2D(s),f,l,w)
 function eye(x,y,a,b,f,l,w,r=0){const p=new Path2D();p.ellipse(x,y,a,b,r,0,tau);ink(p,f,l,w)}
 function rect(x,y,a,b,r,f,l,w){const p=new Path2D();p.roundRect(x,y,a,b,r);ink(p,f,l,w)}
 function line(x,y,a,b,f,w){c.beginPath();c.moveTo(x,y);c.lineTo(a,b);c.strokeStyle=f;c.lineWidth=w;c.stroke()}
 function stops(g,q){q.forEach((col,i)=>g.addColorStop(i/(q.length-1),col));return g}
 const grad=(x,y,a,b,...q)=>stops(c.createLinearGradient(x,y,a,b),q)
 const halo=(x,y,r,...q)=>stops(c.createRadialGradient(x,y,0,x,y,r),q)
 function at(x,y,r=0,s=1,h=s){c.save();c.translate(x,y);c.rotate(r);c.scale(s,h)}
 function end(){c.restore()}
 function star(x,y,s,f='#ffefb6',r=0){if(s<=.03)return;at(x,y,r,s);path('M0 -1 Q.06 -.09 .77 0 Q.06 .09 0 1 Q-.06 .09 -.77 0 Q-.06 -.09 0 -1',f);end()}
 return {c,at,end,eye,line,path,rect,grad,halo,star}
}
module.exports={stage,createCanvas,Path2D,stroke,mix,clamp,smooth,track,jump,rnd}
