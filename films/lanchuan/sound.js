// River lights — 80 bpm. One bar per cut, no samples or external instruments.
function soundtrack(){
 const sr=44100,n=sr*30,L=new Float32Array(n),R=new Float32Array(n)
 const {sin,cos,exp,PI,min,max,pow}=Math,w=2*PI,hz=k=>440*pow(2,(k-69)/12)
 let seed=1938
 function rand(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/2147483648-1}
 function play(t,d,amp,p,fn){
  const i0=Math.floor(t*sr),len=min(n-i0,d*sr),l=amp*Math.sqrt(.5-p*.5),r=amp*Math.sqrt(.5+p*.5)
  for(let i=0;i<len;i++){
   let u=i/sr,x=fn(u)*min(1,(d-u)*21)
   L[i+i0]+=l*x;R[i+i0]+=r*x
  }
 }
 function keys(t,note,v,pan=0){
  const f=hz(note)*w
  play(t,2.9,v,pan,(u)=>{
   let b=f*u
   return min(1,u*260)*(sin(b)+.47*sin(b*2.002)*exp(-u*3.8)+.16*sin(3.006*b)*exp(-u*5)+.078*sin(b*6.03)*exp(-u*14)+.23*sin(.997*b))*exp(-u*2.1)
  })
 }
 function strings(t,k,amp,pos){
  let f=w*hz(k),ph=rand()*3
  play(t,3.67,amp,pos,u=>{
   let a=f*u+.09*sin(29*u+ph)
   return (sin(a)+.74*sin(a*1.004+ph)+.49*sin(a*.996)+.3*sin(2*a+ph)+.13*sin(3*a))*min(1,u*1.6,(3.67-u)*1.38)*(.84+.12*cos(w*u/.75))
  })
 }
 const bars=[
 [38,50,57,61,64,66],[35,50,54,57,62,66],[31,47,50,54,57,62],
 [33,45,52,59,61,64],[35,47,54,57,62,66],[31,47,50,54,57,62],
 [38,50,54,57,61,64],[33,45,52,57,59,64],[31,47,50,54,57,62],[38,50,54,57,62,64]]
 const theme=[
 [81,0,78,0,76,0,74,0],[73,0,74,0,0,69,0,0],[71,0,74,0,78,0,81,0],
 [76,0,0,0,0,73,74,76],[81,0,78,0,76,0,74,0],[83,0,81,0,78,0,74,0],
 [76,78,81,0,85,0,86,0],[88,0,85,0,81,0,76,0],[83,0,81,0,78,0,76,0],[74,0,0,0,0,0,0,0]]
 for(let j=0;j<10;j++){
  let b=j*3,[root,...chord]=bars[j],intensity=j===0?.68:j>=4&&j<8?1.13:.91
  chord.forEach((x,i)=>{
   strings(b,x,.027*intensity,(i-2)*.33)
   if(j===0||j===9)keys(b+.057*i,x,.068,(i-2)*.32)
  })
  let f=w*hz(root)
  play(b,3.19,.144,0,t=>min(1,22*t,(3.19-t)*5)*(.63+.29*exp(-t*3))*(sin(f*t)+.257*sin(f*2*t)))
  for(let i=0;i<8;i++){
   let t=b+i*.375,k=theme[j][i]
   if(k)keys(t,k,.101+(i===0?.033:0),.18*rand())
   if(j>0&&j<9)keys(t+.009,chord[[0,2,1,3,1,4,2,3][i]],.043*intensity,cos(i*1.9)*.62)
   if(j>0&&j<9&&i%2===0&&(i===0||j>=4&&j<=7||i===4)){
    play(t,.54,.206,0,u=>min(1,u*346)*exp(-8.3*u)*sin(w*49*u+7*(1-exp(-57*u))))
   }
   if(j>=3&&j<9&&i%4===2){
    for(let a=0;a<3;a++)play(t+a*.012,.237,.049,.34*rand(),u=>rand()*exp(-22*u))
   }
   let low=0
   if(j>1&&j<9)play(t,.156,i%2?.034:.015,rand()*.7,u=>{
    let x=rand();low+=.69*(x-low);return (x-low)*exp(-31*u)
   })
  }
 }
 // Air, distant water and the pass of the elevated train.
 for(let pan of [-.84,.84]){
  let lp=0,mid=0
  play(0,30,.105,pan,t=>{
   let s=rand();lp+=.039*(s-lp);mid+=.318*(s-mid)
   let pass=exp(-((t-19.21)**2)*2.03)
   return lp*(.32+.2*cos(t*1.72)+1.32*pass)+.152*mid*(pass+.45*exp(-t*.42))
  })
 }
 for(let j=0;j<6;j++){
  let a=rand()*.18
  play(6.27+j*.267+a,.168,.012,.6*rand(),u=>sin(w*((1900+j*56)*u+4150*u*u))*sin(PI*u/.168)**3)
 }
 for(let [delay,decay] of [[.372,.151],[.259,.136],[.079,.107],[.109,.102],[.137,.098],[.162,.106]]){
  const d=Math.floor(delay*sr)
  for(let i=d;i<n;i++){L[i]+=R[i-d]*decay;R[i]+=L[i-d]*decay}
 }
 for(let i=0;i<n;i++){
  const g=min(1,i/900,(n-i)/56900)
  L[i]=.88*g*Math.tanh(1.63*L[i]);R[i]=.88*g*Math.tanh(1.63*R[i])
 }
 return [L,R]
}
