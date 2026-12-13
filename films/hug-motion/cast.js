const {stage,stroke,mix,smooth,track,jump,rnd}=require('./engine')
const {sin,cos,abs,max,min,PI,exp}=Math
const {flower}=require('./room')
const sc=require('./story.json')
const navy='#13152d', brown='#582432', gold='#ffc869'
function blink(t,list){
 let a=1;for(const s of list)a=Math.min(a,smooth(0,.115,abs(t-s)))
 return a
}
function face(g,t,p){
 const {c,at,end,eye,path,line,grad,halo,star}=g
 const surprise=p.shock, look=p.look, smile=p.smile
 const shut=blink(t,[.56,2.82,4.56,7.41,10.37,12.16,16.31,17.76,21.7,23.36])*(1-p.hug)
 const skin=halo(-62,-38,221,'#ffe1a4','#ffbf85','#e4745b','#ad4150')
 const hair=grad(-87,-173,48,64,'#ec8751','#7c3c3c','#312037','#1c172b')
 at(-16*p.hug,-167+p.nod,-.09*look+.14*p.hug+.027*sin(t*4))
 eye(0,-33,157,153,hair,stroke,4)
 for(let i of [-1,1]){
  eye(i*135,17,26,36,skin,brown,3)
  eye(i*139,18,12,20,'#d76256')
 }
 path('M-141 -58C-164 68 -92 112 -20 127Q10 135 43 124Q156 94 140 -46Q114 -136 0 -132Q-120 -138 -141 -58',skin,brown,4)
 path('M-140 -26Q-140 68 -78 92',null,'#ffe8aa',7)
 at(look*19,look*12+p.nod*.25+p.down*20)
 for(let i of [-1,1]){
  at(i*65,-1,0,i,1)
  eye(20,41,38,23,halo(20,41,36,'#ef505479','#ee575500'))
  for(let j=0;j<3;j++)eye(6+j*10,40-7*(j%2),1.6,1.6,'#af493f')
  const b=-45-14*surprise+7*sin(3*t+i)+4*look*i
  path('M-28 '+b+'q32 '+(-27+smile*16)+' 59 0q-32 -9 -57 10Z',stroke,stroke,4)
  if(shut<.55||p.happy>.65){
   path('M-26 11Q-4 -17 25 9',null,stroke,7)
  }else{
   at(0,0,0,1,(.83+.34*surprise)*shut)
   eye(0,0,29,36,'#fff6df',brown,3)
   at(look*8*i,look*9+p.down*18)
   eye(0,0,19,27,grad(0,-15,0,26,'#27162c','#784233','#e89239'))
   eye(0,-4,14,21,'#241528')
   eye(-6*i,-14,7,7,'white');eye(7*i,7,3,3,'#ffeebc')
   end()
   path('M-29 -2Q-20 -47 18 -31Q26 -28 31 -21',null,stroke,5)
   end()
  }
  end()
 }
 path('M-6 21q-8 13 10 11',null,'#cd644d',4)
 const w=29-17*surprise+6*smile, open=p.talk*24+surprise*21
 at(0,60,.045*sin(6*t))
 if(open>2){
  eye(0,0,w,open*.64+3,'#6c2536',brown,3);eye(0,open*.32+1,w*.6,open*.28+1,'#ff8171')
 }else path('M-'+w+' 0Q4 '+(6+24*smile)+' '+w+' -4',null,brown,5)
 end();end()
 // swept fringe, curled cowlick and rim
 path('M-137 12Q-211 -92 -140 -153Q-102 -197 -35 -183Q59 -231 134 -205Q117 -187 102 -177Q190 -164 161 -76L139 7Q121 -83 80 -93Q25 -53 -44 -64Q-16 -72 -13 -92Q-94 -50 -137 -65Z',hair,stroke,4)
 path('M-153 -66Q-145 -142 -76 -152M-67 -150Q26 -194 99 -194M-134 -86Q-79 -81 13 -124M76 -118Q54 -82 13 -79',null,'#ffb57083',5)
 path('M-168 -80Q-173 -170 -51 -187',null,'#ffed9a',7)
 at(-49,-171,.08*sin(7*t)+.18*surprise);path('M0 0Q-66 -20 -61 -62Q-47 -29 16 0',hair,stroke,3);end()
 end()
}
function paw(g,x,y,k,r){
 const {at,end,eye,line,grad}=g
 at(x,y,r,k)
 eye(0,0,24,26,grad(0,-22,0,22,'#fffbe5','#fff8ed','#ecb7aa'),stroke,2.5)
 eye(0,6,11,9,'#f58a87')
 for(let i of [-1,0,1])eye(i*11,-7-5*(1-abs(i)),4,5,'#f8848c')
 end()
}
function catState(t){
 let a=smooth(12.07,12.95,t),s=smooth(17.48,17.91,t)-smooth(17.91,18.12,t)
 let x=mix(-610,-218,a),y=370-abs(sin(a*PI*3))*24
 if(t>=sc.jump[0])[x,y]=jump(t,...sc.jump,[-218,370],[-28,75],93)
 if(t>=sc.drop[0])[x,y]=jump(t,...sc.drop,[-28,75],[-218,370],81)
 const h=smooth(18.52,18.9,t)-smooth(20.55,20.96,t)
 const lift=sin(PI*smooth(...sc.jump,t))+sin(PI*smooth(...sc.drop,t))
 const land=exp(-((t-21.58)**2)*142)+exp(-((t-18.61)**2)*160)
 const squash=s*.28+.12*land-.16*lift
 return {x:x+19*h*sin(8*t),y:y+165*squash-39*h*(.5+.5*sin(10*t)),h,lift,squash}
}
function cat(g,t){
 const {at,end,eye,path,line,grad,halo,star}=g
 let {x,y,h,lift,squash}=catState(t)
 let fur=grad(-84,-87,29,95,'#ffefb6','#fffef1','#fffcf3','#f3cfbc')
 const close=blink(t,[13.12,14.93,17.79,21.55,22.4])*(1-h)
 const ask=smooth(13.43,14.06,t)-smooth(17.2,17.8,t)
 const chirp=sin(PI*smooth(11.7,12.56,t))+sin(PI*smooth(13.75,14.35,t))
 at(x,y,(t<20?-.22:.23)*lift+.06*sin(3*t),1+.6*squash,1-squash)
 // tail follows in segments
 let tx=-38,ty=107
 for(let k=0;k<15;k++){
  const a=2.85+.16*k+.5*sin(4*t-.16*k)
  const nx=tx+cos(a)*12,ny=ty+sin(a)*12
  line(tx,ty,nx,ny,k>11?'#fffbec':'#efcbb5',25+k*.37);tx=nx;ty=ny
 }
 eye(0,97,67,62,fur,stroke,3)
 for(let i of [-1,1]){
  let z=149+lift*8+sin(t*18+i*PI/2)*10*(1-smooth(12.83,13,t))
  eye(i*38,z,26,17,fur,stroke,3)
  for(let j of [-1,1])line(i*38+j*6,z+8,i*38+j*6,z+15,'#da998c',2)
 }
 for(let i of [-1,1]){
  let f=i>0?ask:0
  let px=i*(45+lift*30+f*34),py=108-54*f-lift*101+h*10
  line(i*43,71,px,py,'#ffe8cf',32)
  paw(g,px,py,.86,i*.34+f*sin(12*t)*.33)
 }
 eye(0,63,62,16,'#bc2540')
 at(0,61,.34*sin(t*8)*(lift+ask+.1));eye(0,17,14,14,halo(-5,12,20,'#fffba0','#ffc651','#ae4f1c'),brown,2);line(0,22,0,30,brown,3);end()
 at(0,0,.19*ask-.17*h+.045*sin(t*4))
 for(let i of [-1,1]){
  at(i*59,-32,i*(.04+.12*sin(6*t+i)+.16*lift+.09*h),i,1)
  path('M-39 -15Q-2 -57 25 -66Q39 -50 31 23Z',fur,stroke,3)
  path('M-18 -14Q5 -39 19 -47Q28 -26 21 7Z','#ff9790')
  end()
 }
 path('M-89 -13C-89 -96 85 -105 93 -13L103 -6L94 0L103 12L92 13C82 83 -83 83 -94 13L-104 11L-96 2L-105 -5Z',fur,stroke,3)
 path('M-84 -23Q-66 -69 3 -74',null,'#fffdda',5)
 for(let i of [-1,1]){
  at(i*42,-5)
  eye(13*i,32,22,10,'#ffb5a780')
  if(close>.49){
   at(0,0,0,1,close)
   const r=25+6*ask
   eye(0,0,r,r+2,grad(0,-26,0,28,'#153047','#19686b','#6ed4b8','#ffe883'),stroke,3)
   eye(2+2*ask,-3-1.6*ask,r*.8,r*.93,'#13162e')
   eye(-7,-15,8+2*ask,8+2*ask,'white');eye(9,-4,4,4,'#ffedc1')
   star(6,12,7*ask)
   end()
  }else path('M-20 0Q0 17 20 -3',null,stroke,5)
  for(let j=-1;j<=1;j++)line(i*24,23+j*6,i*78,24+j*18,'#854559',1.8)
  end()
 }
 if(chirp>.1)eye(0,29,10,4+12*chirp,'#a94152',brown,2)
 path('M-8 13Q0 9 8 13Q0 26 -8 13','#f17173',brown,1.8)
 path('M-15 25Q-10 35 0 22Q10 34 16 25',null,brown,3)
 end();end()
}
module.exports={catState,cat,face}
