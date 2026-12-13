const fs=require('fs'), {stage,createCanvas,smooth,track,mix,stroke,rnd}=require('./engine')
const {room,air}=require('./room'),{catState,cat,face}=require('./cast'),{coat,arm,roller,tool}=require('./jacket')
const S=require('./story.json')
const {sin,cos,PI,abs,max,min,exp}=Math
const speech=require('./mouth.json')
const pose=(t,...p)=>track(t,...p)
function camera(t){
 if(t<0)return [-200,40,1.12+.12*smooth(-1.5,0,t)]
 if(t<2.65)return [0,170-48*sin(PI*smooth(.7,1.9,t)),2.43-.33*smooth(0,2.57,t)]
 if(t<5.4)return [10,-54,1.21+.24*smooth(2.75,4.22,t)]
 if(t<9.7)return [28,pose(t,[5.4,100],[6.5,192],[8.85,129]),pose(t,[5.4,1.33],[6.4,2.13],[8.83,2.62],[9.69,2.08])]
 if(t<12.99){const k=smooth(11.78,12.78,t);return [-212*k,mix(-53,341,k),1.36+.44*k]}
 if(t<15.97)return [-220,385,2.32+.37*smooth(13.4,14.65,t)]
 if(t<17.41)return [-26,-148,1.64+.16*sin(PI*smooth(16,17.4,t))]
 if(t<18.85)return [-62,98-86*smooth(17.92,18.58,t),1.08]
 if(t<21.05)return [-29,-54,1.44+.18*smooth(18.85,20.6,t)]
 if(t<21.83)return [-56,105,1.12]
 if(t<22.92)return [0,166,2.26+.56*smooth(21.83,22.3,t)]
 return [34,-30,1.35-.19*smooth(23,23.83,t)]
}
function actor(g,t){
 const {at,end,eye,path,line,rect,grad,star,c}=g
 const shock=pose(t,[0,.4],[.83,0],[1.2,.9],[2.7,.15],[3.18,.93],[4.31,0],[11.64,0],[11.83,1],[12.72,0],[21.3,0],[21.89,1],[23.24,1],[23.9,0])
 const look=pose(t,[0,.9],[2.5,.88],[2.91,-.26],[4.53,0],[5.4,.73],[9.81,.9],[10.25,0],[11.59,0],[11.91,-1],[18.15,-.75],[19,-.4],[20.88,0],[21.58,.92],[23.31,.92],[23.77,0])
 const hug=smooth(18.53,18.9,t)-smooth(20.45,20.95,t)
 const smile=pose(t,[0,-.8],[3,-.38],[4.2,.52],[5.52,-.33],[9.58,.94],[11.6,1],[12.1,-.25],[16,0],[16.92,1],[21,1],[21.66,-.95],[23.44,-.7],[24.12,.7])
 const nod=pose(t,[0,15],[2.5,21],[2.96,-5],[3.45,2],[4,12],[4.42,-8],[5.6,17],[9.66,12],[10.5,-8],[11.8,8],[16,16],[16.6,-3],[17,14],[17.4,0],[18.5,0],[18.73,20],[19.45,10],[21,5],[21.91,19],[23.69,-2])
 const sway=pose(t,[0,0],[3,0],[4,.035],[5.4,0],[9.84,0],[10.52,-.035],[11.82,0],[12.6,-.075],[17.55,-.05],[18.6,0],[23,0],[23.9,.03])
 eye(0,532,169,23,'#29162c77')
 for(let i of [-1,1]){
  at(i*62,0,0,i,1)
  path('M-49 279H50L38 501H-42Z',grad(-49,0,48,0,'#10122c','#2d2f4e','#12162e'),stroke,4)
  path('M-39 483H39C50 506 96 491 88 531Q38 543 -40 533Z',grad(0,489,0,540,'#512d3b','#130e22'),stroke,3)
  path('M47 507Q66 501 78 514',null,'#ac7470',4)
  end()
 }
 const y=4*sin(4*t)+pose(t,[0,0],[.74,10],[.94,-4],[1.5,0],[9.36,0],[10.4,-9],[11.78,0],[17.1,0],[17.94,25],[18.48,0],[18.67,22],[19,0],[20.94,0],[21.42,12],[21.86,0])
 const ask=smooth(16.35,17.9,t)-smooth(21,21.53,t)
 at(0,y,sway)
 coat(g,t)
 face(g,t,{look,down:smooth(11.7,12.1,t)-smooth(18.3,18.6,t),shock,smile,nod,hug,happy:max(sin(PI*smooth(9.95,11.74,t)),hug),talk:speech[Math.round((t+S.intro)*S.fps)]||0})
 const u=smooth(3.32,4.15,t)-smooth(4.67,5.4,t)
 let ax=-151-u*86-53*ask,ay=269-226*u-130*ask
 const swipe=pose(t,[0,0],[.72,1],[1.02,2],[1.69,3])
 let bx=pose(swipe,[0,153],[1,-54],[2,156],[3,166]),by=pose(swipe,[0,267],[1,196],[2,101],[3,262])
 const hand=roller(t)
 const holding=t>=5.4&&t<11.9||t>=22.92

 bx+=ask*55
 by-=ask*139
 const reach=smooth(11.46,11.85,t)-smooth(23,23.26,t)
 if(holding){bx=mix(hand.x+118,bx,reach);by=mix(hand.y+86,by,reach)}
 else if(t>11.46)tool(g,t)
 if(ask){
  ax=mix(ax,-93,hug);ay=mix(ay,177,hug);bx=mix(bx,40,hug);by=mix(by,183,hug)
  arm(g,-1,ax,ay,false,true)
  arm(g,1,bx,by,false,true)
 }else{
  arm(g,-1,ax,ay,false,u>.3)
  if(holding){
   arm(g,1,bx,by,true,false,1);tool(g,t);arm(g,1,bx,by,reach<.2,false,2)
  }else arm(g,1,bx,by,false,swipe>0&&swipe<2.3)
 }
 if(t>=9.51&&t<11.55){
  for(let i=0;i<5;i++)star((i%2?1:-1)*(54+29*sin(i*4)),98+41*i,19*sin(PI*smooth(9.54+i*.17,10.42+i*.17,t)),'#fff8ae',.4*t)
 }
 end()
 // Airborne wisps break loose with the departing cat. They never animate clean fabric by themselves.
 if(t>=20.92&&t<22.15){
  for(let i=0;i<18;i++){
   const k=smooth(20.92+rnd(i)*.28,21.64+.49*rnd(84+i),t)
   if(k>0&&k<1){
    at(-16+sin(i*52)*75-(i%2?153:-98)*k,119+109*rnd(23+i)-96*sin(k*PI)+132*k,k*7+i)
    path('M-9 0Q-3 -4 1 0T10 0',null,'#ffffde',1.9*sin(PI*k))
    end()
   }
  }
 }
 if(t>=12){
  const z=catState(t)
  const wind=sin(PI*smooth(17.99,18.47,t))
  if(wind>0){
   for(let i=0;i<3;i++){
    let x=z.x-69+61*i,y=z.y+112
    line(x,y,x-25*wind,y+86*wind,'#fff0a6a1',4*wind)
   }
  }
  eye(z.x,536,83-42*z.lift,13,'#2c10285a')
  cat(g,t)
 }
 if(hug>.12){
  at(0,y,sway)
  arm(g,-1,ax,ay,false,true,3)
  arm(g,1,bx,by,false,true,3)
  end()
 }
 // Short, hand-drawn reaction accents appear only on the two reveals.
 for(const start of [11.68,21.94,23.65]){
  let v=smooth(start,start+.43,t)
  if(v>0&&v<1){
   at(146,-214,.25,1)
   if(start>20&&start<23) {c.translate(-60,380);c.rotate(-.37)}
   if(start>23){c.translate(44,204)}
   for(let j=-1;j<=1;j++){
    at(2,-5,j*.58)
    line(18+v*47,0,18+v*47+39*sin(v*PI),0,'#ffe37f',8*sin(v*PI));end()
   }
   end()
  }
 }
 if(t>13.3&&t<15.93){
  for(let i=0;i<5;i++)star(-219+(i%2?1:-1)*(123+12*sin(i)),274+45*i,12*sin(PI*smooth(13.38+i*.26,14.53+i*.26,t)),'#fff39a',t)
 }
}
function paint(c,t,lock=null){
 const g=stage(c),{at,end,eye,halo,rect,line,star,path}=g
 const [x,y,k]=lock||camera(t)
 c.fillStyle='#392538';c.fillRect(0,0,720,1280)
 at(360-x*k*.85,640-y*k*.85,0,k)
 room(g,t)
 end()
 at(360-x*k,640-y*k,0,k)
 if(t>=0)actor(g,t)
 end()
 at(360-x*k*1.12,640-y*k*1.12,0,k)
 air(g,t)
 end()
 // Falloff around edges
 rect(0,0,720,1280,0,halo(360,562,823,'#28112800','#23083600','#28133367'))
 c.textAlign='center';c.lineJoin='round'
 if(t<0){
  for(let j=0;j<13;j++){
   at(745-(817+j*18)*smooth(-1.61+j*.04,-.2+j*.054,t),524+j*18+33*sin(j+t*6),j+t*6)
   path('M-25 0 Q-13 -8 0 0T25 0',null,'#fff8da',3)
   end()
  }
  rect(0,0,720,1280,0,'#22182d60')
  c.font='bold 133px "Noto Serif CJK SC"'
  Array.from(S.title).forEach((letter,i)=>{
   const u=smooth(-1.53+.069*i,-1.02+.069*i,t)
   at(150+140*i,680+74*(1-u),.14*(1-u),u||.001)
   c.strokeStyle="#57243e";c.lineWidth=8;c.strokeText(letter,0,0);c.fillStyle='#6b2834';c.fillText(letter,2,9);c.fillStyle='#fff1c4';c.fillText(letter,0,0);end()
  })
  star(610,513,25*sin(PI*smooth(-1.17,-.02,t)),'#fffbb7',1.5*t)
 }
 for(const [a,b,v,s] of S.lines)if(t>=a&&t<b){
  c.font='bold 48px "Noto Sans CJK SC"';c.strokeStyle='#1d1529';c.lineWidth=8
  c.strokeText(s,360,1069);c.fillStyle=v===3?'#fff9e9':'#ffde92';c.fillText(s,360,1069)
 }
 if(t>24.24){rect(0,0,720,1280,0,'rgba(16,9,23,'+smooth(24.24,24.48,t)+')')}
}
module.exports={paint,camera}
