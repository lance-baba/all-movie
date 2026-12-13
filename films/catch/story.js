// Catch / 接住. World space in metres, +Y up. One unbroken action clock.
const shots=[0,.875,2.75,5.5,8.125,9.5,12,14.75,17.25,20.5,22.5,24.875,27,30]
const clamp01=t=>max(0,min(1,t))
function ease(u){let t=clamp01(u);return t*t*(3-2*t)}
function arcFlight(a,b,t,d){
 const p=lerp(a,b,t/d)
 p[1]+=4.905*t*(d-t)
 return p
}
function prop(t){
 const end=[5.84,1.80,.88],g=4.905
 if(t<.2)return [[1.1,-.21,.25],-1.5]
 if(t<1.50)return [arcFlight([1.1,0,.25],[5.06,1.80,.56],t-.2,1.30),7.55*(t-1.5)-4.92]
 if(t<8.2){
  let v=1-pow(max(0,1-(t-1.5)/1.76),2.64)
  let b=lerp([5.06,1.8,.56],end,v)
  for(let [l,r] of [[1.5,2.16],[2.16,2.50],[2.50,2.67],[2.67,2.755]])if(t>=l&&t<r)b[1]+=g*(t-l)*(r-t)
  return [b,4.92*(v-1)]
 }

 if(t<9.9)return [arcFlight([5.21,2.47,.81],[0,0,-1.25],t-8.2,1.7),-4.3*(t-8.2)]
 if(t<14.01){
  let u=t-9.9
  return [[-.32*(1-Math.exp(-u)),.096-.19*Math.exp(-3.35*u)*cos(12*u)+.021*sin(5.5*u)-.41*ease((t-13.51)/.46),-1.25-.10*sin(u)],.73*Math.exp(-1.45*u)*sin(5*u)+.11*sin(u*2.3)]
 }
 if(t<17.25)return [[0,-2,0],0]
 let z=-4.38
 for(let i=0;i<8;i++)z+=.52*ease((t-17.17-i*.49)/.64)

 if(t<22.5)return [[5.36+.072*sin((t-22.5)*4.4),2.67+.033*sin(12.83*(t-22.5)),z],.117*sin(4*t)]
 if(t<24.875){
  let h=t<22.829?0:t<23.25?.87-g*(t-22.829)**2:t<24.30?g*(t-23.25)*(24.30-t):g*(t-24.30)*(25.20-t)
  return [[5.36,1.80+(t<22.829?.87:h),-.22],.21*sin(5.9*(t-22.5))]
 }
 if(t<26.25)return [lerp([5.36,2.767,-.22],[5.17,2.43,-.54],ease((t-25.46)/.76)),.1*sin(t*3)]
 return [arcFlight([5.17,2.43,-.54],[5.69,2.976,2.7],t-26.25,.75),4*(t-26.25)]
}
function take(t){
 const s=shots.findIndex(v=>v>t)-1
 const u=(t-shots[s])/(shots[s+1]-shots[s])
 const line=(a,b)=>lerp(a,b,u)
 const [ball,spin]=prop(t)
 let eye,at,fov
 switch(s){
 case 0:
  eye=line([3.09,.44,2.56],[3.26,.86,2.87]);at=lerp([1.1,.30,.25],ball,.90*ease((t-.09)/.37));fov=48;break
 case 1:
  eye=line([6.68,2.35,2.08],[6.53,2.07,1.83]);at=lerp(ball,[5.25,2.1,.72],.24);fov=43;break
 case 2:
  eye=line([6.43,2.08,1.48],[6.15,1.915,1.57]);at=[5.80,1.79,.83];fov=40;break
 case 3:
  eye=line([5.85,3.38,7.87],[5.42,3.14,5.15]);at=line([-2.71,3,-3.78],[-1.54,1.51,-2.8]);fov=60;break
 case 4:
  eye=line([5.92,3.09,1.71],[5.48,3.18,1.25]);at=lerp([.5,2.09,-1.2],ball,t<8.2?0:.77*ease((t-8.16)/.42));fov=65;break
 case 5:
  eye=line([2.27,.597,.16],[1.81,.37,.14]);at=lerp([-.1,.35,-1.25],ball,.76*(1-ease((t-9.66)/.32)));fov=49;break
 case 6:
  eye=line([.61,.318,-.54],[.20,.25,-.63]);at=[-.32,.086,-1.212];fov=39;break
 case 7:
  eye=line([-3.63,1.14,5.81],[-3.31,1.38,3.92]);at=line([1.12,1.68,-3.41],[4.36,1.38,-6.31]);fov=54;break
 case 8:{
  const z=-4.38+1.065*(t-17.64)
  eye=[5.70,2.44,z+.55];at=[5.36,1.64,z-.12];fov=42;break
 }
 case 9:
  eye=line([5.96,1.94,1.38],[5.74,2.48,1.75]);at=lerp([5.36,1.64,-.69],ball,ease(u*1.46+.275));fov=44;break
 case 10:
  eye=line([6.49,2.013,1.59],[6.12,2.13,1.51]);at=[5.36,2.27,-.22];fov=45;break
 default:
  eye=line([5.78,2.91,3.28],[5.69,3.035,2.7]);at=lerp([5.36,2.56,-.22],ball,.22+.78*ease((t-26.16)/.56));fov=36
 }
 let jitter=.004+.008*(s===3||s===4||s===7?1:0)
 if(s!==11)eye=add(eye,mul([sin(3.66*t),sin(6.74*t),cos(4*t)],jitter))
 return {eye,dir:unit(sub(at,eye)),fov,ball,spin,s}
}
function cast({tri,quad}){
 let R=rand(1342)
 function pt(i,j){let a=i*tau/72,h=(j/40-.5)*pi;return [cos(h)*cos(a),sin(h),cos(h)*sin(a)]}
 for(let j=0;j<40;j++)for(let i=0;i<72;i++){
  let a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1)
  tri(a,b,c,X,20,[a,b,c]);tri(a,c,d,X,20,[a,c,d])
 }
 // Three bursts, each consisting of an expanding crown and ballistic droplets.
 for(let k=0;k<3;k++){
  for(let j=0;j<396;j++){
   let h=[R(),R(),R()],a=[0,-1,0],b=[0,1,0]
   for(let l=0;l<4;l++){
    let c=[cos(l*pi/2),0,sin(l*pi/2)],d=[-c[2],0,c[0]]
    tri(c,a,d,h,21+k);tri(d,b,c,h,21+k)
   }
  }
  for(let i=0;i<156;i++){
   let a=i*tau/156,b=(i+1)*tau/156
   let p=(r,h)=>[cos(r),h,sin(r)]
   quad(p(a,0),p(b,0),p(b,1),p(a,1),X,24+k)
  }
 }
}
