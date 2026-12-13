// The Calder baths. K=10 ceramic, 11 limewash, 12 iron, 13 wood,
// 14 wet deck, 15 enamel, 16 paper, 17 translucent window, 18 dial.
function baths({id,seed,R,shade,tri,quad,prism,box,rod,arc,crag,vine,sprig}){
 const tile=[.091,.304,.247],milk=[.66,.65,.52],iron=[.075,.064,.051],ochre=[.602,.231,.042],red=[.41,.041,.017],green=[.042,.152,.13],paint=[.63,.518,.365],dark=[.011,.015,.018],board=[.32,.167,.067]
 const R2=rand(seed+413)
 const pipe=(a,b,r=.027,c=iron,n=8)=>rod(a,b,r,c,12,n)
 function path(points,r=.031,c=iron,n=7){
  for(let j=1;j<points.length;j++)pipe(points[j-1],points[j],r,c,n)
 }
 function plank(p,w,h,d,y,c=board,k=13){
  box(p,w,h,d,c,k,[cos(y),0,sin(y)],UP,[-sin(y),0,cos(y)])
 }
 function debris(x,y,z,w,d,num){
  for(let j=0;j<num;j++){
   let a=R2(0,tau),h=R2(.013,.097),l=R2(.026,.214),r=R2(0,1)
   let p=[x+cos(a)*r*w,y,z+sin(a)*r*d]
   if(j%5===0)plank(p,l*1.52,.028,l,R2(0,6),j%15?tile:milk,10)
   else if(j%7===0)plank(p,l*1.23,.007,l*1.83,R2(0,6),shade(milk),16)
   else crag(add(p,[0,-.013,0]),l*.77,h,l*.55,shade(j%3?stone:rock),5,1)
  }
 }
 function bench(x,y,z,angle){
  let A=[cos(angle),0,sin(angle)],C=cross(A,UP)
  let pos=(u,v,w)=>add([x,y,z],add(mul(A,u),add(mul(UP,v),mul(C,w))))
  for(let side of [-1,1]){
   let a=side*.86
   path([pos(a,.01,-.26),pos(a,.42,-.179),pos(a,.42,.176),pos(a,.01,.24)],.032)
   pipe(pos(a,.15,-.226),pos(a,.15,.209))
   pipe(pos(a,.41,-.18),pos(a,.95,-.27))
  }
  for(let i=-2;i<=2;i++)if(i!==2||R()>.34)box(pos(0,.459,i*.102),2.34,.055,.091,shade(board),13,A,UP,C)
  for(let j=0;j<2;j++)box(pos(0,.71+j*.163,-.189-.036*j),2.3,.132,.047,shade(board),13,A,UP,C)
  pipe(pos(-.86,.15,0),pos(.86,.15,0))
 }
 function locker(x,y,z,n){
  for(let i=0;i<n;i++){
   let u=x+.573*i,a=i%6==1?.86:i%5==2?.29:.013
   let c=shade(i%4?green:milk,.45,1.07)
   box([u,y+.978,z],.57,1.86,.53,c,12)
   box([u,y+.978,z+.28],.535,1.781,.033,dark,12)
   for(let h of [.48,1.52])box([u,y+h,z+.297],.49,.018,.053,c,12)
   let A=[cos(a),0,sin(a)],C=cross(A,UP)
   let loc=(p,h,d)=>add([u-.255,y+h,z+.311],add(mul(A,p),mul(C,d)))
   box(loc(.253,.978,0),.51,1.777,.035,c,12,A,UP,C)
   for(let k=0;k<6;k++)box(loc(.255,1.477+k*.034,.024),.278,.014,.011,iron,12,A,UP,C)
   box(loc(.22,1.317,.023),.156,.074,.018,paint,15,A,UP,C)
   pipe(loc(.431,.84,.062),loc(.431,1.07,.062),.019)
   for(let h of [.29,1.43])pipe(loc(.01,h,.019),loc(.01,h+.124,.019),.021)
  }
 }
 function hose(p,r,n,vertical=false){
  let b=[]
  for(let j=0;j<=n;j++){
   let t=j*.23,v=r*(1-.79*j/n)+.052*sin(t*2.5)
   b.push(add(p,[v*cos(t),vertical?v*sin(t):.035+.082*j/n,vertical?.084*j/n:v*sin(t)]))
  }
  path(b,.021,iron,5)
 }
 function ladder(x,y,z,s){
  for(let k of [-1,1]){
   let t=z+k*.321,b=[[x+s*.69,y,t],[x+s*.69,y+.47,t]]
   for(let j=0;j<=16;j++){
    let a=pi*j/16
    b.push([x+s*(.176+.514*cos(a)),y+.52+.514*sin(a),t])
   }
   b.push([x-s*.338,-.21,t]);path(b,.036,[.32,.274,.179],10)
   rod([x+s*.69,y,t],[x+s*.69,y+.09,t],.089,iron,12)
  }
  for(let j=0;j<6;j++)box([x-s*.338,y-.23-.31*j,z],.144,.042,.629,iron,12)
 }
 function buoy(p,r){
  arc(p,X,UP,r*.59,r,.115,red,44,0,tau,15,0)
  for(let j=0;j<4;j++)arc(p,X,UP,r*.566,r*1.024,.123,milk,5,j*pi*.5-.177,j*pi*.5+.177,15)
  arc(p,X,UP,r*1.12,r*1.16,.031,board,46,0,tau,13)
 }
 function frame(p,w,h,c=iron,k=12){
  for(let s of [-1,1]){
   box(add(p,[s*w*.5,0,0]),.07,h,.08,c,k)
   box(add(p,[0,s*h*.5,0]),w+.061,.07,.08,c,k)
  }
 }
 function notice(p){
  box(p,2.48,1.35,.081,board,13);frame(p,2.47,1.35)
  for(let j=0;j<15;j++){
   let a=R(-.28,.28),q=add(p,[R(-1,.98),R(-.42,.42),.047+j*.003])
   box(q,R(.201,.48),R(.25,.53),.004,shade(j%4?milk:ochre),16,[cos(a),sin(a),0],[-sin(a),cos(a),0])
  }
 }
 function room(){
  // The pool floor is 20 cm below the sheet of water. Deck at 1.64 m.
  let y=1.64
  const left=-4.87,right=4.13
  box([-.37,-.29,0],9,.24,20,tile,10)
  for(let side of [-1,1]){
   let x=side===1?right:left,w=8-abs(x)
   box([x+w*.5*side,.635,0],w,1.99,28,tile,10)
   box([x+w*.5*side,1.627,0],w,.026,28,milk,14)
   box([-.37,.635,side*12],9.001,1.99,4,tile,10)
   box([-.37,1.627,side*12],9,.026,4,milk,14)
   for(let h of [.61,1.356]){
    box([x-side*.012,h,0],.026,.128,19.99,green,10)
    box([-.37,h,side*9.981],9,.128,.042,green,10)
   }
   for(let i=0;i<32;i++)if((i+side*3)%17!==0)box([x,1.657,(i-15.5)*.625],.42,.112,.617,shade(milk),15)
   for(let i=0;i<15;i++)box([-.37+(i-7)*.6,1.653,side*10],.59,.119,.39,shade(milk),15)
   // Slot drains with grating.
   box([x+side*.45,1.647,0],.192,.014,20,dark,12)
   for(let j=0;j<294;j++)box([x+side*.45,1.662,-9.94+j*.068],.205,.018,.022,iron,12)
   for(let j=0;j<4;j++)box([x-side*.03,.755,8-5.21*j],.053,1.54,.18,milk,10)
   for(let h of [1.94,2.91])box([side*7.9,h,0],.32,.124,28,green,10)
   box([side*8,2.211,0],.419,1.33,28.2,tile,10)
   box([side*8,3.01,0],.64,.156,28.2,stone,11)
  }
  // Fourteen side bays. Semicircular heads built as stone wedges.
  for(let side of [-1,1])for(let j=0;j<7;j++){
   let z=j*4-12,x=side*8
   if(side===-1){
    let p=[x,6.02,z]
    for(let s of [-1,1])box([x,5.06,z+s*1.81],.48,4.23,.389,paint,11)
    for(let i=0;i<22;i++){
     let a=pi*i/22,b=pi*(i+1)/22
     let q=t=>[x,6.02+1.625*sin(t),z+1.625*cos(t)]
     let u=q(a),v=q(b),w=[x,8.86,v[2]],o=[x,8.86,u[2]]
     let r=[.24,0,0]
     prism(...[u,v,w,o].map(k=>sub(k,r)),...[u,v,w,o].map(k=>add(k,r)),paint,11)
    }
    for(let [r,s,d] of [[1.61,1.85,.64],[1.54,1.62,.581],[1.892,1.978,.57]])arc(p,Z,UP,r,s,d,shade(stone),21,0,pi,11)
    for(let a=-3;a<=3;a++){
     let h=sqrt(1.54**2-(a*.474)**2)
     box([x,4.53+h*.5,z+a*.474],.061,2.99+h,a%3?.033:.069,iron,12)
    }
    for(let i=0;i<9;i++){
     let h=3.14+i*.514
     let w=h<6.02?1.63:sqrt(1.54**2-(h-6.02)**2)
     box([x,h,z],.059,i===5?.082:.034,w*2,iron,12)
    }
    for(let k=0;k<11;k++){
     let a=j*4-12+R(-1.4,1.4),h=R(3.22,6.71)
     tri([x,h,a],[x,h+.31,a+.18],[x,h+.43,a-.12],[.52,.61,.54],17)
    }
    let tx=x-2.8
    for(let k=0;k<4;k++){
     const t=[tx-R(0,1.2),1.01,z+R(-2,2)],q=add(t,[R(-.74,.64),R(3,6),0])
     rod(t,q,.053,iron,12,6,.021)
     for(let b=0;b<6;b++){
      let a=add(q,[R(-2.61,2.61),R(-2.9,2.7),R(-1.7,1.7)])
      rod(lerp(t,q,R(.27,.97)),a,.023,iron,12,5,.009)
      for(let i=0;i<8;i++)sprig(add(a,[R(-.7,.7),R(-.52,.73),R(-.72,.81)]),R(.12,.68))
     }
    }
   }else{
    box([x,6.11,z],.51,6.32,4.01,paint,11)
    box([x-.33,4.64,z],.28,3.18,.308,stone,11)
   }
   let a=side*7.52
   box([a,5.76,z-1.987],.596,6.59,.428,stone,11)
   for(let h of [2.12,3.1,6.01,7.9,8.15])box([a,h,z-1.987],.746,.16,.71,cream,11)
   box([a,8.129,z],.44,.185,4.01,iron,12)
   if(j%3===1)for(let b=0;b<8;b++)vine([a-side*.27,R(7.34,8.32),z+R(-1.64,1.65)],R(.4,4.1))
  }
  // Rafters, truss gussets, collapsed roof sections and loose cables.
  for(let s of [-1,1]){
   let A=unit([1,-s*.24,0]),B=cross(Z,A)
   for(let j=0;j<7;j++)for(let k=0;k<6;k++){
    let d=.67+1.333*k,z=-12+4*j
    if(!(j===4&&k<=1||j===2&&k===2&&s>0))box([s*d,10.71-.24*d,z],1.393,.166,3.99,shade(board,.37,.63),13,A,B)
    else for(let t=0;t<6;t++){
     let l=R(.16,3.21)
     box([s*(d-.53+t*.213),10.7-.24*d,z-2+l*.5],.182,.177,l,board,13,A,B)
    }
    box([s*d,10.53-.24*d,z],.103,.184,4.22,iron,12,A,B)
   }
  }
  for(let j=0;j<=7;j++){
   let z=-14+4*j
   for(let s of [-1,1]){
    let a=[0,10.48,z],b=[s*7.58,8.582,z]
    for(let y of [0,-.18])pipe(add(a,[0,y,0]),add(b,[0,y,0]),.092)
    for(let i=0;i<6;i++){
     let q=lerp(a,b,i/6),p=[q[0],8.12,z]
     pipe(q,p,.036);pipe(p,lerp(a,b,(i+1)/6),.039)
     box(p,.253,.313,.153,iron,12)
    }
    pipe([0,8.127,z],[s*7.7,8.127,z],.07)
    let x=s*3.08
    if(j%3!==0){
     pipe([x,8.13,z],[x,7.08,z],.018)
     rod([x,6.93,z],[x,7.17,z],.32,green,12,14,.081)
     rod([x,6.912,z],[x,6.95,z],.305,milk,15,14)
    }
   }
   if(j<7)for(let k=0;k<2;k++){
    let x=R(-6,6),l=R(.1,2.44)
    path(Array.from({length:20},(_,i)=>[x+.21*sin(i*.22),8.12-l*sin(pi*i/19),z+4*i/19]),.018,iron,4)
   }
  }
  for(let side of [-1,1]){
   let z=side*14
   box([0,6,z],16.1,9.7,.401,paint,11)
   box([0,2.43,z-.24*side],16,1.77,.145,tile,10)
   box([0,4.97,z-side*1.01],16,.28,2.26,stone,11)
   for(let x=-7;x<=7;x++){
    let q=z-side*2.117
    pipe([x,5.08,q],[x,6.12,q],.033)
    if(x<7){
     for(let y of [5.51,6.11])pipe([x,y,q],[x+1,y,q])
     for(let k=0;k<4;k++)pipe([x+.25*k,5.1,q],[x+.25*k,5.53,q],.013)
    }
    if(x%3===0)box([x,3.15,z-side*1.964],.34,3.48,.42,green,12)
   }
   for(let x of [-6,-3,0,3,6]){
    box([x,6.07,z-side*.28],2.22,1.91,.184,dark,12)
    frame([x,6.07,z-side*.448],2.26,1.92)
    for(let m of [-1,0,1])box([x+.56*m,6.07,z-side*.441],.042,1.95,.061,green,12)
   }
  }
  // Station clock and abandoned public gallery.
  const center=[0,8.01,-13.51]
  rod(center,add(center,[0,0,.18]),.91,milk,18,48)
  arc(add(center,[0,0,.12]),X,UP,.89,1.013,.323,iron,48,0,tau,12)
  for(let j=0;j<12;j++){
   let a=tau*j/12
   pipe(add(center,[.779*cos(a),.779*sin(a),.191]),add(center,[.856*cos(a),.856*sin(a),.191]),.019)
  }
  for(let p of [[-.42,.295,.23],[.24,.714,.227]])pipe(add(center,[0,0,.21]),add(center,p),.029)
  for(let x of [-6,-2,2])locker(x,1.65,-13.357,6)
  notice([5.6,3.07,-13.52]);buoy([3.9,3.61,-13.27],.474)
  for(let z of [-7.32,-2.9,2.05,7.5])bench(6.94,y,z,pi*.5+R(-.2,.2))
  bench(-6.18,y,-5.86,-1.36);bench(1.7,y,-11.13,.08)
  hose([5.32,y,2.41],.78,96)
  for(let s of [-1,1])for(let z of [-6.57,6.83])ladder(s===1?right:left,y,z,s)
  for(let j=0;j<74;j++){
   let z=R(-9.4,9.4),s=R()<.45?1:-1,x=s===1?R(5.32,7.32):R(-7.61,-6.1)
   debris(x,y+.015,z,.57,.74,8)
   if(j%3===1)for(let i=0;i<6;i++)sprig([x+R(-.3,.3),y,z+R(-.4,.4)],R(.22,1.08))
  }
  for(let z of [-4.31,4.41]){
   for(let i=0;i<19;i++)plank([R(-1.62,1.9),R(.02,.123),z+R(-1.38,1.44)],R(.33,2.61),.076,R(.1,.29),R(-1,1),shade(board))
   debris(1,.013,z,1.97,1.55,73)
  }
  for(let i=0;i<86;i++){
   let z=R2(-8.8,8.8),x=R2(4.52,5.96)
   debris(x,y+.014,z,.31,.48,3)
  }
  for(let i=0;i<9;i++)debris(R(-6,6),y+.018,-11.6,.91,1.12,18)
  for(let s of [-1,1])for(let j=0;j<12;j++){
   let a=s===1?right:left,h=R(.24,1.4),z=R(-9.8,9.8)
   for(let i=0;i<12;i++)box([a-s*.017,h+R(-.17,.17),z+R(-.54,.54)],.048,.137,.156,shade(rock),11)
  }
 }
 function basement(){
  const floor=.019
  box([0,-.12,0],10,.271,21,stone,14)
  box([0,4.39,0],10,.48,21,rock,11)
  for(let s of [-1,1]){
   box([s*4.96,2.16,0],.35,4.5,21,paint,11)
   box([s*4.8,.91,0],.25,1.82,21,green,15)
   box([s*4.76,1.916,0],.26,.072,21,green,15)
   box([0,2.2,s*10.33],10.25,4.5,.53,paint,11)
  }
  for(let i=0;i<7;i++){
   let z=9-i*3
   box([0,3.99,z],9.78,.72,.41,stone,11)
   for(let s of [-1,1])box([4.51*s,1.89,z],.522,3.79,.55,stone,11)
   for(let j=0;j<7;j++){
    let x=-3.72+j*.59,h=j===2?3.13:3.29
    let r=j%2?.114:.21
    pipe([x,h,z],[x,h,z-3],r,j%3?iron:red,12)
    pipe([x,h,z+.028],[x,h,z-.087],r+.058,iron,12)
    pipe([x,3.74,z],[x,h,z],.035)
   }
   box([2.54,3.728,z],1.82,.273,.4,iron,12)
   box([2.54,3.576,z],1.67,.063,.28,i===5?[.104,.18,.25]:milk,i===5?4:15)
   if(i%2)path(Array.from({length:22},(_,k)=>[.5+sin(k*.6)*.07,3.679-1.44*sin(k*pi/21),z-k/7]),.022)
  }
  function valve(p,r){
   const [x,y,z]=p
   pipe([x,y,z-.51],p,.048,iron)
   arc(p,X,UP,r*.859,r,.051,red,22,0,tau,12,0)
   for(let j=0;j<6;j++)pipe(p,add(p,[r*cos(j*pi/3),r*sin(j*pi/3),0]),.022,red)
   pipe(add(p,[0,0,.04]),add(p,[0,0,.127]),.062)
   rod([x,y+.62,z-.12],[x,y+.62,z-.026],.17,milk,18,27)
   arc([x,y+.62,z-.04],X,UP,.159,.202,.108,iron,24,0,tau,12)
   pipe([x,y+.24,z-.072],[x,y+.46,z-.072],.026)
   // Each needle, scale and mounting bolt has a physical depth.
   let theta=R2(-.5,3.58),at=(a,d,b=.005)=>[x+d*cos(a),y+.62+d*sin(a),z+b]
   pipe(at(theta,0),at(theta,.116),.008,dark)
   pipe(at(0,0,-.04),at(0,0,.018),.021)
   for(let k=0;k<=24;k++){
    let a=(k-3)*pi/18
    pipe(at(a,k%4?.128:.108,-.023),at(a,.148,-.023),k%4?.003:.006,k<4?red:dark,4)
   }
   for(let k=0;k<6;k++){
    let a=k*pi/3+.31
    pipe(at(a,.18,0),at(a,.18,.033),.012,iron,6)
   }
  }
  for(let i=0;i<3;i++){
   let z=2-i*3.69,x=-2.66
   rod([x,.08,z],[x,2.61,z],.91,shade(green),12,34)
   rod([x,2.61,z],[x,2.93,z],.91,green,12,34,.49)
   for(let y of [.21,1.67,2.62])rod([x,y,z],[x,y+.066,z],.98,iron,12,34)
   pipe([x,2.86,z],[x,3.38,z],.21,red,18)
   valve([x+.28,1.17,z+1.264],.27)
   for(let j=0;j<7;j++)box([x-.51+.078*j,1.92,z+.887],.052,.23,.035,paint,15)
   pipe([x,.762,z],[x+1.365,.762,z],.163,red,12)
   pipe([x+1.365,.762,z],[x+1.365,.08,z],.175,red,12)
   pipe([x+1.365,.24,z],[x+1.365,.34,z],.246,iron,14)
   for(let j=0;j<12;j++)pipe([x+1.365+.21*cos(j*pi/6),.312,z+.21*sin(j*pi/6)],[x+1.365+.21*cos(j*pi/6),.407,z+.21*sin(j*pi/6)],.024,iron,6)
  }
  for(let j=0;j<5;j++){
   let p=[2.419+j*.43,1.301,1.02]
   pipe(add(p,[0,-1.306,0]),add(p,[0,1.71,0]),.128,j%2?green:iron,13)
   for(let h of [.38,1,2.32,2.48])pipe([p[0],h,p[2]],[p[0],h+.073,p[2]],.183,iron)
   if(j%2===0)valve(add(p,[0,0,.434]),.293)
  }
  for(let i=0;i<5;i++){
   let x=-2.34+i*.87
   box([x,1.17,-5.87],.86,2.29,.63,green,12)
   box([x,1.57,-5.53],.732,.72,.096,iron,12)
   for(let j of [-1,1]){
    box([x+j*.159,1.72,-5.46],.233,.18,.072,milk,18)
    pipe([x+j*.159,1.41,-5.46],[x+j*.159,1.41,-5.36],.067,j===1?red:green)
   }
   for(let k=0;k<8;k++)box([x,.71-.048*k,-5.54],.56,.021,.061,iron,12)
   pipe([x,2,-5.78],[x,4,-5.78],.041)
  }
  locker(2,.032,-3.67,5);locker(-4,.04,-9.47,6)
  notice([.32,2.78,-5.94])
  for(let h of [.151,2.22]){
   for(let i=0;i<5;i++){
    let x=-2.34+i*.87
    for(let s of [-1,1]){
     box([x+s*.36,h,-5.522],.061,.086,.068,iron,12)
     if(h>1)continue
     pipe([x+s*.33,.98,-5.488],[x+s*.33,1.237,-5.488],.022)
     box([x+s*.165,1.72,-5.411],.012,.078,.011,dark,12)
     box([x+s*.165,1.96,-5.452],.13,.058,.024,ochre,16)
    }
    box([x,h,-5.53],.84,.027,.031,iron,12)
   }
  }
  for(let j=0;j<8;j++){
   let x=R2(-2,3.6),z=R2(-4.6,2),length=R2(.9,2.72)
   path(Array.from({length:29},(_,i)=>[x+.15*sin(i*.24+j),4.19-length*sin(i*pi/28),z-i*.11]),.012,iron,5)
  }
  for(let i=0;i<12;i++){
   let x=R2(-2.41,1.94),y=R2(.73,2.07)
   let p=[x,y,-5.321],w=R2(.064,.13),l=R2(.14,.34),a=R2(-.32,.32)
   let u=[cos(a),sin(a),0],v=[sin(a),-cos(a),0]
   let q=add(p,mul(v,l))
   quad(sub(p,mul(u,w)),add(p,mul(u,w)),add(q,mul(u,w)),sub(q,mul(u,w)),shade(milk),16)
   pipe([x,y,-5.56],[x,y,-5.303],.014,red)
  }
  notice([1.41,2.46,-9.96]);bench(2.217,.013,-1.94,.21)
  hose([.99,.015,1.88],1.19,131);hose([-1.25,.031,-1.04],.65,86)
  for(let k=0;k<27;k++)debris(R(-3,3),.035,R(-7,6),.96,1,11)
  for(let j=0;j<4;j++)path(Array.from({length:49},(_,i)=>[sin(i*.217+j*1.3)*1.46-.3,.064+.01*j,i*.26-6.22]),.021,iron,5)
 }
 if(id===2)room();else basement()
}
scenes.push(
 {name:'白瓷浴场',seed:1841,sun:[-.913,.354,-.539],extent:19,center:[0,4,0],
 shots:[[[5.78,3.44,8.72],[5.22,3.14,3.18],[-2.47,2.38,-4.18],62],[[-1.84,1.53,5.35],[-2.31,1.25,2.94],[3.61,1.37,-2.34],69],[[-5.46,5.91,-11.49],[-2.93,5.76,-11.32],[2.09,2.57,3.42],65]]},
 {name:'地下机房',seed:2103,sun:[-.69,.31,-.53],extent:14,center:[0,2,0],
 shots:[[[.19,1.62,6.61],[.24,1.57,3.87],[-.81,1.44,-3.45],68],[[.26,1.53,4.4],[1.74,1.46,2.71],[3.04,1.58,.91],57],[[-.53,1.58,-.51],[.17,1.64,-3.21],[.14,2.01,-5.55],58]]}
)
