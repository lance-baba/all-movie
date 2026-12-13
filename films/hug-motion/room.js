const {stage,createCanvas,Path2D,rnd}=require('./engine')
const {sin,cos,PI}=Math
function flower(g,x,y,s,phase){
 const {at,end,eye,halo,path}=g
 at(x,y,phase,s)
 for(let j=0;j<4;j++){
  for(let i=0;i<6;i++){
   at(0,0,i*PI/3+j*.52)
   eye(0,-9,11,12,halo(0,0,23,'#801635','#cd2244','#ff7b63','#ffcea0'))
   end()
  }
  g.c.scale(.72,.72)
 }
 eye(0,0,4,4,'#ffb451');end()
}
function scenery(g){
 const {c,at,end,rect,line,eye,path,grad,halo}=g
 rect(-870,-840,1740,1400,0,grad(-640,-500,520,170,'#83b9a5','#23636a','#132943'))
 for(let x=-780;x<850;x+=74){
  line(x,-780,x,474,'#fffde41a',2)
  for(let y=-703;y<420;y+=92){
   at(x+37,y);path('M0 -18 L9 0 L0 18 L-9 0Z',null,'#ddcd9a24',2);end()
  }
 }
 for(let x=-800;x<850;x+=124)rect(x,133,121,311,7,grad(x,0,x+130,0,'#332536','#703d3c','#41273a'),'#bf8053',4)
 for(let y of [128,141,414,440])rect(-900,y,1800,14,0,grad(0,y,0,y+15,'#fcc279','#8c4738','#311f37'))
 // arch garden and landscape beyond window
 at(-255,0)
 const arch='M-235 250V-303 A235 235 0 0 1 235 -303V250Z'
 path(arch,'#fff8ca','#491f27',45);path(arch,null,'#ffc87d',21);path(arch,null,'#914430',12)
 c.save();c.clip(new Path2D(arch))
 rect(-260,-557,530,820,0,grad(0,-555,0,200,'#72bec5','#ffe5b0','#fffadd','#fecd76'))
 for(let i=0;i<24;i++){
  const x=-250+i*24,h=rnd(i)*173
  rect(x,30-h,38,370,0,'#c1876a45')
 }
 for(let i=0;i<440;i++){
  const x=-280+rnd(i)*540,y=-490+750*rnd(i+1160)
  if(x>-150&&y<-120&&x<165)continue
  eye(x,y,5+rnd(71+i)*31,7+rnd(i)*26,['#ef785571','#ffe48d99','#40877471','#8ea64468','#eebab668'][i%5])
 }
 for(let i=-4;i<=4;i++){
  line(0,-280,310*sin(i*.39),-280-310*cos(i*.39),'#914438',7)
  line(i*81,-280,i*81,250,'#904233',10)
  line(i*81+5,-280,i*81+5,250,'#ffe896',3)
 }
 for(let y=-280;y<=226;y+=152)line(-236,y,236,y,'#9e5231',12)
 eye(-88,-281,246,246,halo(-88,-281,246,'#fffef9','#fff1b3a1','#fff1c100'))
 eye(50,-128,59,59,'#fff5ce','#e44134',4)
 c.fillStyle='#cb3334';c.font='bold 94px "Noto Serif CJK SC"';c.textAlign='center';c.fillText('囍',50,-94)
 c.restore()
 rect(-262,240,529,34,6,grad(0,240,0,274,'#fff1bc','#c17b44','#5c3030'))
 end()
 // family portrait and pendulum clock
 at(258,-243,.065)
 rect(-120,-166,240,332,6,'#4d2a31','#b87847',7)
 rect(-111,-157,222,314,3,'#edd194','#80432d',3)
 rect(-89,-136,178,268,83,grad(-80,-154,54,115,'#136775','#64ad97'))
 eye(0,-54,69,69,'#f8d47c')
 path('M-80 22 L-39 -28 L-1 0 L35 -38 L84 22V79Q66 137 0 132Q-66 137 -80 79Z','#1e4b59')
 path('M-47 100Q-12 81 -30 30L-25 6L-10 19L12 19L27 6L30 33Q18 65 35 100Z','#f8deba')
 path('M32 93Q65 92 54 56Q47 36 60 38',null,'#f8deba',9)
 end()
 // floor in perspective
 rect(-850,450,1700,650,0,grad(0,450,0,800,'#613037','#cf8056','#613248'))
 for(let i=-12;i<=12;i++)line(72*i,450,210*i,1100,'#4b233653',3)
 for(let y of [471,512,575,664,791,960])line(-850,y,850,y,'#57223588',3)
 path('M-501 451L-109 451L418 808L-289 808Z','#ffcf714d')
 for(let i=0;i<6;i++)line(-482+68*i,450,-283+i*117,802,'#5e2c3738',10)
 eye(-20,557,493,93,'#30183277')
 eye(-20,546,491,95,'#913133','#ffc76e',6)
 eye(-20,546,445,82,'#bd4840','#f7b464',4)
 eye(-20,546,399,64,'#9c3735','#722e39',3)
 for(let i=0;i<72;i++)eye(-20+426*cos(i*PI/36),546+73*sin(i*PI/36),8,3,'#ffb661')
 // cabinet
 rect(204,163,441,318,12,grad(208,180,592,370,'#98503f','#392035'),'#341a2c',6)
 for(let y of [192,315]){
  rect(226,y,320,105,6,null,'#d59958',4)
  for(let x of [273,458]){eye(x,y+53,16,16,'#51263a');eye(x,y+48,11,11,'#f8ba62')}
 }
 rect(183,137,484,36,6,grad(0,136,0,176,'#ffdb88','#a74e3c','#4c2b3f'))
 for(let i=0;i<19;i++){
  let x=314+208*(rnd(i+2)-.5),y=-75+122*rnd(i+34)
  line(314,112,x,y,'#274735',4)
  eye(x-15,y+21,12,39,'#54936c','#255649',1,x>314?.55:-.88)
  flower(g,x,y,1+rnd(i+323),i)
 }
 path('M277 10H347C320 71 410 76 353 140H268C217 83 303 67 277 10',grad(243,0,372,0,'#ffcf72','#4aabaa','#14646c','#132e46'),'#ffdc84',4)
 // travelling case
 rect(-543,280,332,196,26,grad(-522,320,-226,458,'#dc8350','#73303a'),'#381c2e',7)
 rect(-448,250,112,44,14,null,'#4b2830',12)
 line(-536,355,-215,355,'#522333',5)
 for(let x of [-475,-263]){
  rect(x,281,20,195,5,'#693039','#ffbe67',2)
  rect(x-6,333,32,44,4,'#e69646','#ffe490',4)
 }
}
function room(g,t){
 const {c,at,end,eye,path,grad,halo,rect,line}=g
 if(!room.cache){let b=createCanvas(2050,2300),z=stage(b.getContext('2d'));z.c.translate(1025,1060);z.c.scale(1.25,1.25);scenery(z);room.cache=b}
 c.drawImage(room.cache,-820,-848,1640,1840)
 // velvet curtain with a breeze
 for(let i=0;i<7;i++){
  at(-394-i*27,-722)
  const dx=sin(t*1.6+i*.3)*28
  path('M0 0 Q122 358 -18 712Q-40 829 '+dx+' 1080q-60 45 -119 13Q-91 788 -74 701Q-32 342 -73 0Z',grad(-80,0,37,0,'#59172f','#b12c3e','#f77854','#ffb75c'))
  end()
 }
 for(let i=0;i<4;i++){
  at(189+i*93,-667+16*sin(t+i),.07*sin(t*2+i))
  line(0,-110,0,35+i*33,'#ffce77',3)
  at(0,50+i*33);eye(0,0,48,49,halo(-23,-13,83,'#ffb33c','#d52c31','#6b1331'))
  eye(0,0,31,49,null,'#ffd67d80',2);rect(-18,46,36,9,2,'#ffb752')
  for(let j=-3;j<=3;j++)line(j*3,55,j*4+sin(t*4+i)*5,92,'#da3533',3)
  end();end()
 }
}
function air(g,t){
 const {c,at,end,eye,path,grad,halo}=g
 c.save();c.globalCompositeOperation='screen'
 for(let i=0;i<5;i++){
  at(-380+74*i,-445,-.51+.015*sin(t))
  const w=[76,12,62,38,94][i]
  path('M0 0H'+w+'L'+2*w+' 1320H-35Z',grad(0,0,0,1140,'#ffdb8a3b','#ffc77211','#ffec8b00'));end()
 }
 eye(-305,-296,459,459,halo(-305,-296,459,'#ffd37887','#ffa94715','#ff892100'))
 for(let i=0;i<154;i++){
  let y=730-((1100*rnd(i)+t*(10+25*rnd(i+3)))%1320),x=-490+920*rnd(i+87)+32*sin(t+i)
  eye(x,y,1+i%3,1+i%3,'#ffeba67a')
 }
 c.restore()
 for(let i=0;i<22;i++){
  let y=-648+(1500*rnd(i+36)+t*(47+34*rnd(i)))%1480,x=-510+960*rnd(i+78)+61*sin(t+i)
  at(x,y,2*sin(i+t),.75+sin(i)*.27)
  eye(0,0,10,1+5*Math.abs(cos(t*2+i)),i%2?'#ffc892ce':'#ff654ac9')
  end()
 }
}
module.exports={room,air,flower}
