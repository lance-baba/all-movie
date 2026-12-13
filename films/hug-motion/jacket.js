const {smooth,mix,track,rnd,stroke}=require('./engine')
const {sin,cos,PI,abs,exp,max,min}=Math
const {flower}=require('./room'), sc=require('./story.json')
const dark='#111327', gold='#efab50'
const hairs=Array.from({length:82},(_,i)=>({x:140*rnd(i)-70,y:119+140*rnd(i+84),r:6*rnd(i+171),s:.56+.58*rnd(i+260)}))
function roller(t){
 const up=smooth(...sc.up,t),lift=smooth(8.89,9.63,t),replay=smooth(sc.return,23.84,t)
 const x=133*(1-smooth(5.4,6.27,t))+lift*207-replay*65
 return {x,y:298-up*224+lift*37-replay*54+40*(smooth(9.54,10.25,t)-smooth(10.35,11.32,t)),angle:224*up/27+lift,up}
}
function curl(g,x,y,r,s,col){
 g.at(x,y,r,s);g.path('M-10 -2Q-3 2 1 0T10 2',null,col,1.46);g.end()
}
function coat(g,t){
 const {c,at,end,eye,path,rect,grad,line}=g
 const fabric=grad(-176,14,139,231,'#4c4a66','#24263f','#16192f','#28243d')
 path('M-135 24Q-140 -14 -51 -35L49 -35Q126 -22 136 22L115 316Q46 338 0 308Q-52 339 -119 315Z',fabric,'#151225',4)
 path('M-108 73L-119 302L-102 266Z','#ffffff0b')
 for(let i of [-1,1]){
  at(0,0,0,i,1)
  path('M100 211L100 225L123 221L122 206Z','#121126')
  path('M34 -30L93 -22L76 9L98 17L6 117Z',grad(23,-35,115,65,'#1a1c35','#4e5173','#20223d'),dark,3)
  path('M92 17L22 94',null,'#83819b',1.5)
  end()
 }
 path('M-49 -28L0 102L50 -28Z',grad(-40,0,45,70,'#fcdf9d','#fffef1','#f7c8ae'),dark,3)
 for(const y of [50,72,130,193,254]){
  eye(0,y,y<80?3:7,y<80?3:7,dark,'#98827a',1.5);eye(-1,y-2,2,1.3,'#bda385')
 }
 for(let i of [-1,1]){
  at(0,10,.08*sin(t*4),i,1)
  path('M2 -5 Q53 -45 51 -17L50 12Q52 32 7 8Z',grad(10,-20,34,25,'#ff7953','#b81b3a','#5d1637'),dark,3)
  path('M12 0L42 -9L34 5Z','#891435');end()
 }
 rect(-13,-2,26,25,7,'#e3273b','#5d1637',3)
 at(-96,50,.14*sin(4*t))
 for(let i=-1;i<=1;i++)eye(i*15,14,8,24,'#5b9872',dark,2,-i*.54)
 flower(g,0,0,1.45,t*.17);end()
 let {y:cy}=roller(t)
 hairs.forEach(({x,y,r,s},i)=>{
  if(t<sc.up[1]&&cy>y){
   const u=(t-sc.brush-.001*(x+72))/(.76+.59*rnd(i+81))
   const f=u>0&&u<1?sin(PI*u):0
   curl(g,x+(48+77*rnd(i))*f,y-(39+136*rnd(i+88))*f,r+f*7,s,'#fff6de')
  }
 })
 // New tufts are laid under the cat while it is still on the jacket.
 if(t>20.89){
  const centres=[[-9,200,39,30],[-67,160,14,18],[-30,133,15,21],[10,128,15,20],[47,148,14,19]]
  for(let i=0;i<157;i++){
   let [x,y,w,h]=centres[i<86?0:1+i%4], a=i*2.4, d=Math.sqrt(rnd(i+7))
   curl(g,x+w*cos(a)*d,y+h*sin(a)*d,rnd(i+56)*3,.45+.42*rnd(i+42),'#fff7df')
  }
 }
}
function tool(g,t){
 const {at,end,path,eye,rect,grad,line,c}=g
 const {x,y,angle,up}=roller(t)
 at(x,y)
 path('M-82 2H109Q119 2 119 14V109',null,dark,13)
 path('M-82 0H107Q117 0 117 13V109',null,'#bfcbd9',8)
 line(115,11,115,51,'white',2)
 rect(103,43,31,114,12,grad(103,0,136,0,'#086365','#3dc5aa','#047579','#143451'),dark,3)
 for(let i=0;i<3;i++)line(111,54+i*6,128,54+i*6,'#034756',2)
 if(x<250)eye(5,18,99,22,'#120b2533')
 rect(-89,-27,178,54,9,grad(0,-27,0,28,'#d4b6a1','#fff6cf','#fffef1','#d4c5b8','#99858a'),dark,3)
 // Cylindrical projection. Only hairs that reached the tangent may enter the visible half.
 c.save();c.beginPath();c.rect(-84,-26,168,52);c.clip()
 for(let j=0;j<3;j++){
  const a=angle+j*PI*2/3
  if(cos(a)>0)line(-87,-26*sin(a),88,-26*sin(a),'#ae95927a',1.5)
 }
 hairs.forEach((h,i)=>{
  let a=angle-(298-h.y)/27
  if(a>=0&&cos(a)<0)curl(g,h.x,25*sin(a),h.r,.78*h.s,'#73657c')
 })
 end()
 for(let i of [-1,1]){
  at(86*i,0,0,i,1)
  eye(0,0,7,26,'#387877',dark,2)
  eye(2,0,4,14,'#b8e9d7')
  eye(2,-20*sin(angle),2,4,'#fffbee')
  end()
 }
 end()
}
function arm(g,i,x,y,grip=false,open=false,layer=0){
 const {at,end,eye,path,rect,line,grad}=g
 const dx=x-i*117,dy=y-38,d=Math.hypot(dx,dy)
 const bx=(i*117+x)/2+i*min(72,max(10,140-.43*d)),by=(38+y)/2+max(14,112-.29*d)
 const jacket=grad(bx-30,by-60,bx+30,by+43,'#393950','#252641','#171632')
 if(layer!==2)for(const [f,w] of [[dark,72],[jacket,64]]){
  if(layer!==3)line(i*117,38,bx,by,f,w);line(bx,by,x,y,f,w-4)
 }
 if(layer===1)return
 const a=Math.atan2(y-by,x-bx)
 at(x,y,a);rect(-41,-27,26,54,5,'#fff0d1',dark,2);eye(-31,17,5,5,gold);end()
 at(x,y,grip?0:open?i*.4:a+PI/2,i,1)
 const skin=grad(-26,-29,16,34,'#ffdf99','#ffb07a','#d25b4c')
 if(grip){
  rect(-24,-26,56,57,21,skin,stroke,3)
  for(let j=0;j<4;j++)rect(-19,-25+j*13,35-j*2,16,8,skin,'#a74e41',1.5)
  eye(-14,-16,14,10,skin,'#a74e41',2,-.63)
 }else{
  for(let k=-1;k<=2;k++){
   let fx=(k-.5)*11,fy=-27+(k-.5)**2*3
   line(fx,0,fx*(open?1.68:1.12),fy,stroke,19)
  }
  for(let k=-1;k<=2;k++){
   let fx=(k-.5)*11,fy=-27+(k-.5)**2*3
   line(fx,0,fx*(open?1.68:1.12),fy,'#ffbb83',14)
  }
  eye(0,6,28,25,skin)
  eye(-24,-1,11,19,skin,'#ad5141',1.6,-.61)
 }
 end()
}
module.exports={coat,arm,tool,roller,hairs}
