// Procedural stereo track. Oscillators, filtered noise, modes, early reflections
// and a pair of damped comb banks. No recorded samples or network calls.
function soundtrack(sr=44100){
 const len=30*sr
 const L=new Float32Array(len),R=new Float32Array(len)
 const {PI,sin,cos,sqrt,pow,exp,min,max,abs,round}=Math
 const tau=PI*2
 let seed=67231
 function rnd(){seed=(1664525*seed+1013904223)>>>0;return seed/4294967296}
 function event(start,dur,pan,gain,fn){
  let l=sqrt(1-pan)*gain,r=sqrt(1+pan)*gain,a=round(sr*start),b=min(len,a+round(dur*sr))
  for(let i=a;i<b;i++){
   const t=(i-a)/sr,v=fn(t,t/dur)*min(1,(b-i)/100)
   L[i]+=l*v;R[i]+=r*v
  }
 }
 function note(start,duration,frequency,amp,decay,attack=.003,pan=0,glide=0,rate=18,phi=0){
  event(start,duration,pan,amp,(t)=>sin(phi+tau*(frequency*t+glide/rate*(1-exp(-t*rate))))*exp(-decay*t)*(1-exp(-t/attack)))
 }
 function band(low,high){
  let a=1-exp(-tau*low/sr),b=1-exp(-tau*high/sr),x=0,y=0
  let scale=sqrt(3*sr/(PI*(high-low)))
  return ()=>{
   let n=rnd()*2-1
   x+=(n-x)*a;y+=(n-y)*b;return (y-x)*scale
  }
 }
 function hiss(start,dur,lo,hi,gain,pan=0,attack=.003,decay=5){
  let sound=band(lo,hi)
  event(start,dur,pan,gain,(t,u)=>sound()*exp(-u*decay)*(1-exp(-t/attack)))
 }
 function rubber(t,g,pan){
  note(t,.55,84,g*.58,17,.001,pan,104,126)
  note(t,.47,169,g*.32,16,.0014,pan,72,97)
  note(t,.38,309,g*.163,24,.001,pan,46,103)
  note(t,.36,649,g*.076,28,.0009,pan)
  hiss(t,.098,260,3140,g*.224,pan,.0005,8)
  hiss(t+.007,.133,71,520,g*.13,pan,.001,7)
  note(t+.013,.78,53,.169*g,6,.004,pan,47,42)
 }
 function droplet(t,g,p,f=1000){
  note(t,.154,f,.139*g,49,.0008,p,-f*.51,68)
  note(t,.071,f*1.87,.048*g,58,.0005,p,-f*.52,81)
  hiss(t,.078,1200,5200,.044*g,p,.001)
 }
 function splash(t,g,p){
  note(t,.46,58,.38*g,10,.004,p,99,28)
  note(t,.17,291,.134*g,29,.001,p,-146,63)
  hiss(t,.76,56,358,.208*g,p,.009)
  hiss(t+.012,.46,415,2570,.139*g,p,.009)
  for(let i=0;i<8;i++)hiss(t+.03+.04*i,.36+rnd()*.44,820,4510,.054*g*(1-i*.059),rnd()*1.56-.78,.025)
  for(let i=0;i<230;i++){
   let u=rnd()**1.63
   droplet(t+.021+1.37*u,g*(1-u)*(.025+.21*rnd()),p*.25+.681*(rnd()*2-1),450+3200*rnd()**2)
  }
 }
 function whoosh(t,d,g,p){
  const a=band(75,420),b=band(531,2805)
  event(t,d,p,g,(x,u)=>(.65*a()+.17*b())*sin(PI*u)**3)
 }
 // The roof and the old mains, very low under the water sounds.
 for(const p of [-.71,.71]){
  let wind=band(80,453),air=band(1230,5480)
  event(0,29.34,p,1,(t,u)=>(.011*wind()+.0024*air())*(.69+.23*sin(.72*t+p)+.11*sin(2.23*t))*min(1,(1-u)*8))
 }
 for(let i=0;i<21;i++)droplet(.71+25*rnd(),.064+.2*rnd(),1.8*rnd()-.9,636+1492*rnd())
 for(let n of [47.13,70.51,94.38,141.21]){
  let phase=0
  event(0,27.11,rnd()-.5,.033*(55/n)**.56,(t,u)=>{
   phase+=tau*(n+sin(t*1.351)*.091)/sr
   return sin(phase)*(.48+.34*sin(.74*t+.01*n))*(.72+.28*cos(.31*t))
  })
 }
 function struck(t,n,g,pan){
  // Felt attack / slightly inharmonic overtones, softly detuned unison.
  let f=440*pow(2,(n-69)/12)
  hiss(t,.091,176,1320,.13*g,pan)
  for(let j=1;j<=10;j++){
   let decay=.58+pow(j,1.27)*.315,amp=g*[1,.49,.19,.096,.075,.053,.031,.023,.01,.006][j-1]
   let freq=f*j*sqrt(1+.00019*j*j)
   note(t,5.9,freq,amp*.73,decay,.0038,pan)
   note(t+.003,5.9,freq*1.0021,amp*.38,decay*1.057,.004,-pan)
  }
 }
 function swell(t,d,m,g){
  let f=440*pow(2,(m-69)/12)
  for(let j=0;j<4;j++){
   let phase=rnd()*5
   event(t,d,j%2?.59:-.59,g*.43,(v,u)=>{
    let a=tau*v*(f+(j-1.5)*.141)+phase+.08*sin(v*4.1)
    return (sin(a)+.26*sin(a*2.001)+.136*sin(a*3.01))*sin(piLocal*u)**1.52
   })
  }
 }
 const piLocal=PI
 splash(.2,1.02,-.12)
 whoosh(.43,.8,.14,.23)
 rubber(1.5,.93,.081);rubber(2.16,.56,.023);rubber(2.50,.27,0)
 rubber(2.67,.12,-.06);rubber(2.755,.052,-.06)
 hiss(2.49,1.1,169,596,.027,-.04,.08,3)
 for(let [t,n,g] of [[2.89,74,.142],[3.66,69,.128],[4.9,65,.113],[5.50,38,.16],[5.54,57,.099],[6.88,60,.055],[7.61,62,.084]])struck(t,n,g,.26*sin(n))
 swell(2.62,6.1,50,.071);swell(3.57,6.4,53,.053)
 whoosh(7.953,.632,.236,.14);hiss(8.13,.22,120,1750,.084,.17)
 whoosh(9.18,.899,.112,-.24)
 splash(9.9,1.16,.035)
 for(let t of [11.05,11.53,12.39])droplet(t,.4,rnd()-.5,865)
 swell(10.17,4.19,45,.11);swell(10.8,3.33,46,.069)
 // Reverse-pressure swell and short sucking vortex.
 for(let p of [-.48,.48]){
  let wash=band(115,1334)
  event(12.71,1.09,p,.094,(t,u)=>wash()*u**3.1)
 }
 splash(13.72,.796,0)
 note(13.52,2.4,37,.28,2.49,.079,0,126,6)
 for(let i=0;i<26;i++)droplet(13.53+.57*rnd(),.29,rnd()-.5,146+687*rnd())
 // Hollow ladder resonance and rungs at different depths.
 for(let [t,p] of [[15.14,.48],[15.97,.36],[16.98,.22]]){
  hiss(t,.12,270,3900,.088,p)
  for(let [f,v] of [[313,.09],[726,.041],[1182,.019],[2411,.017]])note(t,1.35,f,v,4+f*.002,.001,p)
  hiss(t+.036,.42,90,740,.056,p)
 }
 swell(15.44,6.6,38,.074);swell(16.8,5.65,53,.047)
 for(let j=0;j<8;j++){
  const t=17.67+j*.49,p=(j%2?1:-1)*.227,a=.61+.061*j
  hiss(t,.149,93,412,.163*a,p,.002)
  note(t,.24,92,.214*a,21,.003,p,55,60)
  hiss(t+.046,.174,323,2300,.099*a,p,.003)
  for(let k=0;k<17;k++)droplet(t+.044+.15*rnd(),.18*a,p+rnd()*.12,790+2000*rnd())
 }
 struck(21.298,74,.098,-.32)
 rubber(23.25,1.04,0);rubber(24.30,1.09,0)
 whoosh(24.59,.45,.064,.01)
 swell(24.84,2.23,50,.117);swell(25.2,1.94,57,.076)
 whoosh(26.136,.32,.192,-.15);whoosh(26.5,.79,.319,.04)
 // The final catch is close, with soft fabric and no subsequent rebound.
 hiss(26.962,.316,90,440,.39,0,.001)
 hiss(26.979,.139,460,3364,.194,0,.001)
 note(26.963,.42,68,.61,13,.002,0,130,81)
 note(26.984,.43,146,.28,17,.002,0)
 hiss(27.006,.51,360,2165,.088,.1,.054)
 for(let [t,n,v] of [[27.384,74,.114],[27.812,69,.116],[28.166,65,.121],[28.636,62,.112],[28.649,50,.102]])struck(t,n,v,.12)
 // Two independent echo trains, plus cross-fed damped reverberation.
 const out=[]
 for(let side=0;side<2;side++){
  const dry=side?R:L,other=side?L:R,wet=new Float32Array(len)
  for(let ms of [38,68,114,166]){
   let delay=round((ms+side*5)*.001*sr)
   for(let i=delay;i<len;i++)wet[i]+=(dry[i-delay]*.72+other[i-delay]*.28)*(.155*38/ms)
  }
  for(let n of [1621,2213,2647,2833,3217,3793,4547,5099]){
   const d=round((n+side*151)*sr/44100),buf=new Float32Array(d)
   let lp=0,fb=pow(.001,d/(sr*2.44))
   for(let i=0,j=0;i<len;i++){
    lp+=.41*(buf[j]-lp)
    wet[i]+=.088*lp
    buf[j]=(dry[i]*.64+other[i]*.36)+lp*fb
    if(++j===d)j=0
   }
  }
  const ch=new Float32Array(len)
  for(let i=0;i<len;i++){
   const t=i/sr
   let hush=t>14.24&&t<15.1?1-.87*sin(PI*(t-14.24)/.86):1
   ch[i]=.933*Math.tanh(1.76*(dry[i]+wet[i])*hush)*min(1,t*24,(30-t)*1.36)
  }
  out.push(ch)
 }
 return out
}
