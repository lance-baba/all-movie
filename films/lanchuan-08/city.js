// Lanchuan. +Y is up, the river runs east (+X); all dimensions in metres.
const {sin,cos,abs,min,max,PI:pi,floor,sqrt,pow,exp}=Math,tau=pi*2
const add=(a,b)=>a.map((x,i)=>x+b[i]),sub=(a,b)=>a.map((x,i)=>x-b[i]),mul=(a,m)=>a.map(x=>x*m)
const unit=a=>mul(a,1/(Math.hypot(...a)||1)),cross=([a,b,c],[x,y,z])=>[b*z-c*y,c*x-a*z,a*y-b*x]
const mix=(a,b,t)=>add(a,mul(sub(b,a),t))
const X=[1,0,0],Y=[0,1,0],Z=[0,0,1],basis=d=>{let x=unit(cross(d,Y));return [...x,...cross(x,d),...d]}
function rand(seed){return (lo=0,hi=1)=>{seed=(1664525*seed+1013904223)>>>0;return lo+(hi-lo)*seed/4294967296}}
const south=x=>184+22*sin(.006*x+1.1)+8*sin(.015*x),north=x=>-181+18*sin(.006*x-.4)+4*sin(.023*x)
function city(){
 const R=rand(4319)
 const chalk=[.69,.71,.7],iron=[.089,.108,.14],slate=[.16,.196,.215],warm=[.84,.54,.24],earth=[.216,.235,.225],grass=[.158,.212,.07]
 const tone=(a,l=.79,h=1.19)=>mul(a,R(l,h))
 let count=0,raw=new Float32Array(1<<22),batches=[],start=0
 function flush(){
  if(start===count)return
  let lo=[1e8,1e8,1e8],hi=[-1e8,-1e8,-1e8]
  for(let i=start;i<count;i+=12)for(let j=0;j<3;j++){
   let p=raw[i+j];lo[j]=min(lo[j],p);hi[j]=max(hi[j],p)
  }
  batches.push([start/12,(count-start)/12,...mix(lo,hi,.5),Math.hypot(...sub(hi,lo))*.5+3])
  start=count
 }
 function tri(a,b,c,col,k=0,uv,norm){
  if(count+36>raw.length){let tmp=new Float32Array(raw.length*2);tmp.set(raw);raw=tmp}
  let n=norm||unit(cross(sub(b,a),sub(c,a))),i=0
  for(const v of [a,b,c]){
   for(let s of [v,n,uv?uv[i]:[0,0],col])for(let z of s)raw[count++]=z
   raw[count++]=k;i++
  }
 }
 function quad(a,b,c,d,col,k=0,u=1,v=1,x=0,y=0,norm){
  const p=[x,y],q=[x+u,y],r=[x+u,y+v],s=[x,y+v]
  tri(a,b,c,col,k,[p,q,r],norm);tri(a,c,d,col,k,[p,r,s],norm)
 }
 function box(p,w,h,d,C,k=0,A=X,B=Y,D=Z){
  let a=mul(A,w*.5),b=mul(B,h*.5),c=mul(D,d*.5)
  function sides(x,y,z,l,r){
   for(let s of [1,-1]){
    let q=add(p,mul(z,s))
    quad(sub(sub(q,x),y),sub(add(q,x),y),add(add(q,x),y),add(sub(q,x),y),C,k,l,r)
   }
  }
  sides(a,b,c,w,h);sides(c,b,a,d,h);sides(a,c,b,w,d)
 }
 function rod(p,q,w,c,k=0,n=5,w2=w){
  let d=unit(sub(q,p)),a=unit(cross(d,abs(d[1])>.98?X:Y)),b=cross(d,a),u=a
  for(let i=1;i<=n;i++){
   let v=add(mul(a,cos(tau*i/n)),mul(b,sin(tau*i/n)))
   quad(add(p,mul(u,w)),add(p,mul(v,w)),add(q,mul(v,w2)),add(q,mul(u,w2)),c,k)
   u=v
  }
 }
 function strip(path,width,C,k=0,n=150){
  let a,b
  for(let i=0;i<=n;i++){
   let u=i/n,p=path(u),side=mul(unit(cross(Y,sub(path(u+.0001),path(u-.0001)))),width*.5)
   let c=add(p,side),d=sub(p,side)
   if(i)quad(a,b,d,c,C,k)
   a=c;b=d
  }
 }
 function wall(path,y,h,C,k,n=200){
  for(let i=0;i<n;i++){
   let a=path(i/n),b=path((i+1)/n)
   quad([a[0],y,a[1]],[b[0],y,b[1]],[b[0],h,b[1]],[a[0],h,a[1]],C,k)
  }
 }
 // Real silhouettes, individual crowns and service floors. Curtain-wall detail in metres.
 const glass=[[.128,.214,.256],[.16,.24,.283],[.26,.248,.224],[.105,.164,.197],[.226,.286,.305]]
 function tower(x,z,w,d,H,type,shape=0){
  let skin=tone(glass[type-1],.84,1.1)
  let n=shape===2?28:shape?12:4,theta=shape?-.27:0
  let curve=(i,r,y,angle=0)=>{
   let a=tau*i/n+pi/4,sg=v=>Math.sign(v)*pow(abs(v),shape===2?1:.43)
   let u=shape?sg(cos(a)):Math.sign(cos(a)),v=shape?sg(sin(a)):Math.sign(sin(a))
   return [x+r*.5*w*(u*cos(angle)-v*sin(angle)),y,z+r*.5*d*(v*cos(angle)+u*sin(angle))]
  }
  function section(l,h,r,s,C,k,t=0,b=t,cap=false){
   let u=0
   for(let j=0;j<n;j++){
    let A=curve(j,r,l,t),B=curve(j+1,r,l,t),D=curve(j,s,h,b),E=curve(j+1,s,h,b)
    let width=Math.hypot(...sub(A,B))
    quad(A,B,E,D,C,k,width,h-l,u,l-4)
    if(cap)tri(D,E,[x,h,z],slate,12)
    u+=width
   }
  }
  let roof=H+4
  if(shape===3){
   const r=u=>1-.37*u-.126*sin(pi*u),top=u=>theta+u*.94
   for(let j=0;j<12;j++){
    let a=j/12,b=(j+1)/12,y=4+H*a
    section(y,y+H/12,r(a),r(b),skin,type,top(a),top(b),j===11)
    if(j%3===0)section(y,y+3,r(a)+.012,r(a)+.011,iron,0,top(a))
    if(j%3===0)section(y+3,y+3.91,r(a)+.014,r(a)+.014,warm,8,top(a))
    for(let i=0;i<12;i++)rod(curve(i,r(a),y,top(a)),curve(i,r(b),y+H/12,top(b)),.55,chalk,0,4)
   }
   section(roof,roof+22,.63,.52,chalk,5,top(1),top(1)+.04,true)
   section(roof+22,roof+23,.52,.518,warm,8,top(1)+.04)
   rod([x,roof,z],[x,roof+56,z],1.86,slate,0,7,.29)
   box([x,roof+55,z],1.17,1,1.17,[1,.034,.01],8)
  }else{
   let r=1,levels=(H>80&&shape!==2&&R()<.48)?3:1
   for(let j=0;j<levels;j++){
    let lo=4+H*(j?j===1?.66:.88:0),hi=4+H*(j===levels-1?1:j?.88:.66)
    section(lo,hi,r,r,skin,type,0,0,true)
    section(hi-1.31,hi+.15,r+.007,r+.007,H>88?warm:slate,H>88?8:0)
    if(H>150)for(let i=0;i<n;i+=shape?3:1)rod(curve(i,r,lo),curve(i,r,hi),.48,type===3?warm:chalk,0,4)
    r*=.852
   }
   if(H>65){
    let h=R(3,11)
    box([x,roof+h*.5,z],w*r*.72,h,d*r*.64,slate,12)
    for(let j=0;j<4;j++)box([x+R(-.23,.23)*w*r,roof+h+1,z+R(-.19,.19)*d*r],w*r*.12,2.7,d*.17,earth,12)
    if(H>125&&R()<.64)rod([x,roof+h,z],[x,roof+h+R(6,32),z],.42,iron,0,4,.18)
   }
  }
  if(H>110)box([x,10,z],w*1.13,11.9,d*1.122,slate,4)
 }
 let core=[[48,-550,99,99,421,1,3],[-105,-440,64,61,260,4,2],[-195,-505,76,61,309,5,1],[179,-435,65,58,248,3,1],[258,-567,72,72,327,1,2],[319,-392,61,55,173,4,0],[-299,-410,54,55,180,2,0],[20,-371,79,54,149,2,1],[117,-344,58,47,113,3,0],[-377,-537,75,69,228,3,1],[622,-433,75,81,271,1,3],[-635,-437,65,64,233,4,2]]
 for(let t of core){tower(...t);flush()}
 for(let row=0;row<15;row++){
  for(let i=-20;i<21;i++){
   let x=i*96+R(-8,8),z=-333-row*96+R(-9,9),front=row<7
   if(abs(x-482)<49||core.some(([a,b])=>abs(a-x)<92&&abs(b-z)<92))continue
   let h=R(20,69)+R(0,157)*exp(-.00093*abs(x)-.0016*abs(z+666))
   if(abs(x)>810&&i%7===0)h+=R(54,150)
   if(row===0)h*=.65
   tower(x,z,R(42,69),R(42,69),h,1+floor(R(0,5)),front&&R()<.21?1:0)
   if(i%4===0)flush()
  }
  flush()
 }
 // Low, dense apartment neighbourhoods across the river.
 for(let row=0;row<9;row++){
  for(let i=-16;i<=16;i++){
   let x=i*108+R(-6,6),z=607+row*104
   if(abs(x-482)<66)continue
   tower(x,z,54,50,R(24,87)+(R()<.11?R(56,172):0),1+floor(R(0,5)))
   if(i%4===0)flush()
  }
  flush()
 }
 // Remote ridges.
 for(let k=0;k<4;k++){
  let p
  for(let i=0;i<=640;i++){
   let a=tau*i/640,r=2350+420*k
   let h=(86+k*66)*(1+.32*sin(7*a+k)+.22*sin(16*a+2*k)+.102*sin(41*a)+.085*cos(93*a)+R(-.032,.032))
   let q=[r*cos(a),h,r*sin(a)]
   if(i)quad([p[0],-50,p[2]],[q[0],-50,q[2]],q,p,[.046,.128,.129],18)
   p=q
  }
 }
 flush()
 // River embankments, one sheltered lake cut out of the park mesh.
 const pool=x=>336+12*sin(x*.024),span=x=>sqrt(max(0,1-((x+120)/170)**2))*(49+8*sin(x*.05))
 for(let side of [-1,1]){
  let f=side===1?south:north
  for(let i=-510;i<510;i++){
   let x=i*5,y=x+5
   function bank(lo,hi,h,C,k){quad([x,h,lo(x)],[y,h,lo(y)],[y,h,hi(y)],[x,h,hi(x)],C,k)}
   function slab(offset,w,H,C,k){bank(x=>f(x)+side*offset,x=>f(x)+side*(offset+w),H,C,k)}
   wall(u=>[x+u*5,f(x+u*5)],-4,4.15,slate,0,1)
   slab(-.1,4.6,4.16,chalk,0);slab(4.5,7,4.17,[.41,.33,.262],12)
   slab(11.5,7,4.14,earth,0)
   if(i%3===0)box([x,3.81,f(x)],1.16,1.15,1.13,warm,8)
   if(side===1){
    const a=x=>pool(x)-span(x),b=x=>pool(x)+span(x)
    bank(x=>f(x)+18,a,4,grass,10);bank(b,()=>544,4,grass,10)
    bank(()=>544,()=>2300,4,earth,12)
    if(x>=-290&&x<50)for(let fn of [a,b]){
     const f=t=>fn(t)+(fn===a?1:-1)*min(span(t),6.74)
     quad([x,4,fn(x)],[y,4,fn(y)],[y,.08,f(y)],[x,.08,f(x)],mul(grass,.66),10)
     wall(u=>[x+u*5,f(x+u*5)],-.5,.1,earth,0,1)
    }
   }else bank(x=>f(x)-18,()=>-2200,4,earth,12)
   if(i%25===0)flush()
  }
 }
 function path(z,w,c=chalk,k=0){strip(t=>[t*1720-860,4.21,z(t*1720-860)],w,c,k,410)}
 path(x=>south(x)+31+8*sin(x*.029),5.23,[.51,.236,.139])
 path(x=>south(x)+37+8*sin(x*.029),4)
 path(x=>448+41*cos(x*.012)+9*sin(x*.044),6)
 path(x=>north(x)-97,24,slate,7)
 path(x=>532,19,slate,7)
 for(let j=0;j<2;j++)strip(t=>[-120+(181+6*j)*cos(t*tau),4.16,pool(-120+181*cos(t*tau))+(63+6*j)*sin(t*tau)],j?2.2:6,j?[.475,.21,.102]:chalk)
 for(let x of [-350,113,266])strip(t=>[x+37*sin(t*7+1),4.17,213+327*t],6,chalk)
 for(let i=-18;i<18;i++)box([48+i*96,4.055,-1000],16,.067,1460,iron,7)
 for(let i=0;i<14;i++)box([0,4.067,-381-i*96],3600,.09,15,iron,7)
 flush()
 // Foliage clusters use two crossed crown planes each; the shader trims their edges.
 function tree(x,z,h,detailed=false,bronze=false){
  let y=4,rr=h*R(.246,.422)
  let c=bronze?tone([.45,.164,.047],.66,1.52):tone([R(.037,.112),R(.068,.153),R(.027,.071)],.67,1.3)
  rod([x,y,z],[x,y+.69*h,z],.021*h,iron,0,4,.011*h)
  for(let j=0;j<(detailed?5:1);j++){
   let a=j*2.4+x,r=(j?.71:1)*rr
   let m=[x+(j?.72*rr*cos(a):0),y+h*(j?R(.49,.69):.76),z+(j?.72*rr*sin(a):0)]
   // Additional clusters tilted away from the crossed planes in the lakeside grove.
   if(detailed&&abs(x+140)<188&&abs(z-336)<114){
    let rng=rand((x*1e6+z*70+j)|0)
    for(let b=0;b<6;b++){
     let t=b*2.4+a,rad=r*rng(.31,.61)
     let center=add(m,[r*.61*cos(t),r*rng(-.26,.62),r*.61*sin(t)])
     let u=[rad*cos(t),rng(-.24,.24)*rad,rad*sin(t)],v=[-rad*sin(t)*.66,rad*.84,rad*cos(t)*.66]
     quad(sub(sub(center,u),v),add(sub(center,v),u),add(add(center,u),v),add(sub(center,u),v),mul(c,rng(.67,1.4)),6,2,2,-1,-1)
    }
   }
   if(j)rod([x,y+h*.31,z],m,.012*h,earth,0,3,.003*h)
   for(let k=0;k<2;k++){
    let u=mul([cos(a+pi*k/2),0,sin(a+pi*k/2)],r*1.18),v=mul(Y,r*1.24)
    quad(sub(sub(m,u),v),add(sub(m,v),u),add(add(m,u),v),add(sub(m,u),v),c,6,2,2,-1,-1)
   }
  }
 }
 for(let block=-18;block<18;block++){
  const x0=block*68
  for(let j=0;j<67;j++){
   let x=x0+R(0,68),z=R(south(x)+42,524)
   if(abs(z-pool(x))<span(x)+11&&abs(x+120)<207||abs(x-480)<38||abs(x+451)<57&&z<300)continue
   if(z<350&&z>south(x)+70&&cos(x*.045)>-.18)continue
   tree(x,z,R(5.1,18.62),abs(x)<570,R()<.066)
  }
  for(let j=0;j<10;j++){
   let x=x0+j*6.8
   if(abs(x-482)<33)continue
   if(x< -241||x>55)tree(x,north(x)-25,R(6,10))
   tree(x,north(x)-77,R(7,11))
   if(j%2===0&&abs(x+445)>56)tree(x,south(x)+23,R(6,9),abs(x)<448)
  }
  flush()
 }
 // Concert hall. Three ribbed ceramic petals over a glazed foyer.
 const base=-93
 box([base,4,-234],229,3.4,107,chalk)
 box([base,12,-237],174,14,69,glass[0],2)
 for(let j=-1;j<=1;j++){
  let x=base+j*58
  function shell(u,v){
   let a=pi*u
   return [x+39*cos(a)+12*v,13+sin(a)*(32+14*cos(v*2.4+j)-13*j*j+9*v)+9*v, -289+108*v]
  }
  for(let i=0;i<28;i++)for(let l=0;l<24;l++){
   let a=i/28,b=(i+1)/28,c=l/24,d=(l+1)/24
   let A=shell(a,c),B=shell(b,c),C=shell(b,d),D=shell(a,d)
   quad(A,B,C,D,[.82,.83,.79],12)
   if(l%3===0)rod(A,B,.335,slate,0,4)
   if(l===23){
    rod(C,D,1.14,chalk,0,6);rod(add(C,[0,-1,1]),add(D,[0,-1,1]),.36,warm,8,4)
    let h=min(C[1],D[1])
    quad([D[0]-4,6,-185],[C[0]-4,6,-185],add(C,[-4,0,-4]),add(D,[-4,0,-4]),glass[3],1,4,h-6)
    rod([C[0]-4,6,-184],add(C,[-4,0,-3]),.188,chalk,0,5)
   }
  }
 }
 flush()
 // Riverside lanterns, paths and a slender arched boardwalk over the lake.
 for(let s of [-1,1])for(let i=-39;i<=39;i++){
  let x=i*21,z=(s<0?north(x):south(x))+s*9.21
  if(s<0&&abs(x-base)<122)continue
  rod([x,4,z],[x,10.4,z],.138,slate,0,5,.074)
  box([x,10.4,z],.41,.17,1.66,warm,8)
 }
 let arch=u=>[-114+17*sin(pi*u),4.62+8.9*sin(pi*u),256+169*u]
 for(let i=0;i<44;i++){
  let a=arch(i/44),b=arch((i+1)/44),L=Math.hypot(...sub(a,b))
  let d=unit(sub(b,a)),x=unit(cross(Y,d))
  box(mix(a,b,.5),7,1.18,L+.15,[.69,.397,.162],12,x,cross(d,x),d)
  for(let s of [-1,1]){
   let u=add(a,[s*3.46,.36,0]),v=add(b,[s*3.46,.36,0])
   rod(u,add(u,[0,1.53,0]),.065,slate)
   rod(add(u,[0,1.53,0]),add(v,[0,1.53,0]),.083,chalk)
   rod(u,v,.136,warm,8)
   if(i%8===2)rod([u[0],0,u[2]],u,.53,slate)
  }
 }
 flush()
 // Double mast cable-stayed viaduct.
 function bridge(x,primary){
  const h=primary?22:13,w=primary?35:22
  box([x,h,0],w,2.8,924,slate)
  box([x,h+1.5,0],w,.23,924,iron,7)
  for(let s of [-1,1]){
   box([x+s*w*.5,h+.7,0],1,3.6,923,chalk)
   box([x+s*(w*.5+.53),h+1.21,0],.39,.63,922,warm,8)
  }
  for(let a of [-1,1]){
   let z=a*117
   box([x,2,z],w+12,4.87,17,earth)
   for(let s of [-1,1]){
    let ox=x+s*(w*.5+1.67)
    let mid=[x+s*6,h+101,z]
    let end=[x-s*2,h+162,z-a*12]
    rod([ox,3,z],mid,5.29,chalk,0,8,3.16)
    rod(mid,end,3.16,chalk,0,8,1.27)
    rod(add(mid,[s*3,0,0]),add(end,[s*1.23,0,0]),.51,[.41,.765,.99],8)
    box(end,1.77,1.25,2,[1,.038,.009],8)
    for(let j=1;j<=16;j++)for(let r of [-1,1]){
     let u=j/16,b=lerpMast(u)
     function lerpMast(u){return u<.6?mix([ox,h+34,z],mid,u/.6):mix(mid,end,(u-.6)*2.32)}
     rod(b,[x+s*(w*.5),h+2.11,z+r*(13+6.32*j)],.251,slate,13,4)
    }
   }
   for(let j=0;j<5;j++)box([x,2+h/2,z+a*(119+54*j)],w*.6,h-4,5.72,earth)
  }
 }
 bridge(482,true);bridge(-992,false)
 for(let z=-420;z<=420;z+=28){
  for(let s of [-1,1]){
   let p=[482+s*16,23,z]
   rod(p,add(p,[0,8,0]),.123,slate);rod(add(p,[0,8,0]),add(p,[-s*3,8.5,0]),.124,warm,8)
  }
 }
 // Riparian planting, arranged in drifts so the water line is broken by reeds.
 const J=rand(1337)
 function shrub(x,y,z,r,h,C){
  for(let j=0;j<3;j++){
   let a=j*1.047+z
   let m=[x,y+h*.48,z],u=[cos(a)*r,.046,sin(a)*r],v=[.1,h*.74,.1]
   quad(sub(sub(m,u),v),add(sub(m,v),u),add(add(m,u),v),add(sub(m,u),v),C,6,2,2,-1,-1)
  }
 }
 for(let s of [1,-1]){
  for(let j=0;j<126;j++){
   let a=J(-282,42),c=J()<.14?[.667,.123,.17]:[J(.055,.21),J(.156,.315),.048]
   for(let k=0;k<12;k++){
    let x=a+J(-6,6),u=J(.12,6.8),z=pool(x)+s*(span(x)-u)
    if(abs(x+98)<6)continue
    let y=3.86-u*.586
    shrub(x,y,z,J(.41,1.39),J(.52,1.94),mul(c,J(.54,1.18)))
    if(k===0)rod([x,y-.25,z],[x+.21,y+.41,z],.83,earth,0,6,.52)
   }
   if(j%3===0&&abs(a+100)>11)tree(a,pool(a)+s*(span(a)+J(1,5)),J(5,13),true)
   if(j%16===0)flush()
  }
  for(let i=0;i<53;i++){
   let x=-449+i*17,z=444+41*cos(x*.012)+9*sin(x*.044)+s*11
   if(i%4!==0)tree(x,z,J(8,16),true)
  }
  flush()
 }
 // Urban edge, bridge approaches and a landing for the ferry.
 for(let s of [-1,1]){
  const A=unit([0,-.079,s]),B=unit([0,1,.079*s])
  box([482,12.88,s*577],35,2.8,232,slate,0,X,B,A)
  box([482,14.38,s*577],35,.28,232,iron,7,X,B,A)
  for(let d of [-1,1]){
   box([482+d*17.5,14,s*577],.86,2.48,232,chalk,0,X,B,A)
   for(let j=0;j<2;j++)box([482+d*(.9+j*.36),23.81,0],.15,.167,922,chalk)
  }
  for(let j=0;j<5;j++)box([482,12-2*j,s*(457+43*j)],21,17-3.4*j,5,earth)
  for(let i=-54;i<=54;i++){
   let x=i*13
   if(abs(x-482)<29||abs(x+82)<148)continue
   let z=north(x)-54
   if(i%3===0)box([x,10,z],32,J(13,19),25,glass[2],5)
   tree(x,z+s*17,J(8,14))
  }
 }
 for(let i=0;i<8;i++)box([base,4+i*.201,-175.7-i*.62],221,.441,1.93,chalk)
 for(let i=-10;i<=10;i++){
  let x=base+i*10
  box([x,4.27,-173],5,.59,2,earth)
  shrub(x,4.53,-173,2,.79,[.117,.185,.04])
  if(i%3===0){
   rod([x,4,-175],[x,14,-175],.085,chalk)
   box([x+1,11,-175],1.89,5,.08,i%2===0?[.81,.114,.073]:[.038,.417,.621])
  }
 }
 for(let i=0;i<6;i++)box([-230,2.1,-149+i*3.6],56-i*4,4-i*.46,4,earth)
 box([-224,.62,-121],62,1.27,13,slate)
 for(let s of [-1,1])for(let j=0;j<8;j++)box([-252+j*8,1,-121+s*5.5],.77,3.8,.81,chalk)
 for(let s of [1,-1]){
  box([-451,4.28,253+s*17],82,.64,23,earth)
  box([-451,6,253+s*13],41,4,8,glass[1],2)
  box([-451,8.21,253+s*13],45,.55,11,chalk)
 }
 flush()
 // Edge blocks and planted medians break up the large apron below the towers.
 const U=rand(2625)
 for(let r=0;r<8;r++){
  for(let i=-11;i<=11;i++){
   let x=i*96,z=-333-r*96
   if(abs(x-482)<56)continue
   if(core.some(([a,b])=>abs(x-a)<82&&abs(z-b)<84))continue
   let h=U(8,20),w=U(71,78),d=U(68,78)
   box([x,4+h/2,z],w,h,d,glass[i%2?1:3],i%2?2:5)
   for(let y of [h+4,9])box([x,y,z],w+.85,.72,d+.85,y===9?warm:earth,y===9?8:0)
   for(let j=0;j<5;j++){
    let px=x+U(-27,27)
    box([px,h+5,z+33.2],U(2,6),1.48,2.19,slate,12)
    if(r<4)tree(px,z+39,U(6,12))
   }
  }
  flush()
 }
 for(let i=-57;i<55;i++){
  let x=i*10.2,z=north(x)-44
  if(abs(x+87)<135||abs(x-482)<28)continue
  for(let j=0;j<4;j++){
   tree(x+U(-4,4),z+U(-12,13),U(6,16),true)
   box([x+U(-5,5),4.65,north(x)-91+U(-2,2)],4.7,1.28,2.1,j%3?iron:chalk)
  }
  if(i%7===0)flush()
 }
 // Pocket groves, occasional richly coloured canopy islands.
 for(let i=0;i<85;i++){
  let x=U(-688,510),z=U(237,520)
  if(abs(x-480)<55||abs(z-pool(x))<span(x)+26&&abs(x+120)<218||abs(x+451)<65&&z<303)continue
  for(let j=0;j<9;j++){
   let a=x+U(-15,15),b=z+U(-14,14)
   if(abs(b-448-41*cos(a*.012)-9*sin(a*.044))<6||b<south(a)+51)continue
   tree(a,b,U(7,16),true,U()<.045)
  }
  flush()
 }
 // Ribbed promenade canopies and a run of terrace lighting.
 for(let i=-11;i<=10;i++){
  let x=i*9+base
  for(let s of [-1,1])rod([x+s*2,4.3,-177],[x,9,-180],.098,iron,0,5)
  box([x,9,-180],8.97,.32,4.1,slate)
  box([x,8.81,-178],8.91,.21,.19,warm,8)
 }
 for(let s of [-1,1]){
  for(let i=-43;i<=43;i++){
   let x=i*11,z=s>0?south(x):north(x)
   if(s<0&&abs(x-base)<123)continue
   for(let k=0;k<4;k++){
    let a=x+k*2.75
    rod([a,4,z],[a,5.44,z],.067,iron,0,4)
   }
   rod([x,5.44,z],[x+11,5.44,s>0?south(x+11):north(x+11)],.097,earth,0,4)
  }
 }
 flush()
 // Rail consist and opposing traffic are animated in the vertex program.
 for(let i=0;i<6;i++){
  let x=482,z=i*19
  box([x,25.92,z],4.8,3.92,18.54,chalk,14)
  box([x,24.56,z],4.87,.48,18.55,[.075,.427,.51],14)
  box([x,27.94,z],3.92,.29,17.28,slate,14)
  for(let j=-4;j<=4;j++)box([x,26.35,z+j*1.9],4.88,1.37,1.68,[.026,.083,.12],14)
  box([x,26.4,z-9.33],4.46,1.61,.16,iron,14)
 }
 for(let s of [-1,1])for(let i=0;i<60;i++){
  let x=482+s*(5.1+floor(R(0,3))*3.51),z=-415+i*14+R(-2,2)
  const c=R()<.55?chalk:R()<.5?iron:[.53,.077,.047]
  box([x,24.35,z],2.22,1.17,4.59,c,15)
  box([x,25.08,z],1.94,.71,2.7,slate,15)
  for(let a of [-1,1])for(let b of [-1,1]){
   let u=[x+a*1.11,24.04,z+b*1.48]
   rod(u,add(u,[-a*.22,0,0]),.43,[.017,.018,.021],15,6)
  }
  box([x,25.51,z],1.93,.19,2.62,c,15)
  for(let f of [-1,1])box([x,24.46,z+2.31*f],1.93,.255,.13,f===s?[2,1.8,1.3]:[1.73,.03,.009],15)
 }
 flush()
 // Wheel with level, suspended cabins. Axis is along the river bank normal.
 const hub=[-451,84,253]
 for(let s of [-1,1])for(let j of [-1,1])rod(add(hub,[j*32,-81,s*17]),add(hub,[0,0,s*7]),2.23,chalk,0,7,1.25)
 rod(add(hub,[0,0,-11]),add(hub,[0,0,11]),6.31,slate,0,18)
 function at(t,l,z){return add(hub,[cos(t)*l,sin(t)*l,z])}
 for(let j=0;j<96;j++){
  let a=tau*j/96,b=tau*(j+1)/96
  for(let s of [-1,1]){
   const z=3.67*s
   for(let r of [68,71.4])rod(at(a,r,z),at(b,r,z),.43,chalk,17,5)
   rod(at(a,68,z),at(b,71.4,z),.16,chalk,17,4)
   rod(at(a,71.4,z),at(b,71.4,-z),.14,chalk,17,3)
   if(j%2===0)rod(at(a-.71,4,7*s),at(a,68,z),.129,chalk,17,4)
  }
  if(j%3===0){
   for(let s of [-1,1]){
    rod(at(a,71,s*3.67),at(a,73.69,s*3.67),.195,chalk,17,4)
    box(add(at(a,73.69,0),[0,-1.45,0]),4.91,.73,6.8,[.077,.49,.53],19)
    for(let q of [-1,1])box(add(at(a,73.69,0),[q*1.29,0,s*3.36]),.092,4.12,.14,chalk,19)
   }
   box(at(a,73.69,0),4.71,4.28,6.62,[.102,.218,.283],19)
   for(let h of [-1,1])box(add(at(a,73.69,0),[0,h*2,0]),4.95,.54,6.76,chalk,19)
  }
 }
 flush()
 // White river catamarans.
 for(let j=0;j<3;j++){
  let z=-72+76*j,x=-370+j*271
  for(let s of [-1,1]){
   box([x,.89,z+s*3.28],33,2.93,2.7,[.063,.186,.232],11)
   box([x,2.4,z+s*4.49],33,.77,.28,warm,11)
  }
  box([x,2.64,z],36,1.31,10,chalk,11)
  for(let i=0;i<2;i++){
   box([x+1,4.6+2.96*i,z],27-4*i,2.8,8.96,glass[3],11)
   box([x+1,6.02+2.96*i,z],31-i*4,.45,10,chalk,11)
   for(let k=-6+i;k<=6-i;k++)box([x+1+2*k,4.6+2.96*i,z],.21,2.91,9.05,chalk,11)
  }
  box([x,9.65,z],6,1.23,4,chalk,11)
  rod([x,10,z],[x,14,z],.144,slate,11)
 }
 // Close shot LOD. Bow railings, antennae and passenger deck.
 for(let j=0;j<2;j++)for(let s of [-1,1]){
  const z=4+s*4.94,y=3.27+j*2.98,w=17.66-j*2.48
  for(let h of [.45,.98])rod([-99-w,y+h,z],[-99+w,y+h,z],.046,chalk,21,4)
  for(let i=-15;i<=15;i+=2)rod([-99+i*w/15,y,z],[-99+i*w/15,y+1,z],.044,chalk,21,4)
  rod([-99+w,y+.98,z],[-99+w,y+.98,4],.046,chalk,21,4)
  rod([-99-w,y+.98,z],[-99-w,y+.98,4],.046,chalk,21,4)
  box([-99,3.1,4+s*5.02],36,.24,.11,[.04,.237,.32],21)
  for(let x of [-110,-105,-90,-86])box([x,4.18,z],.67,.67,.29,[.93,.176,.037],21)
 }
 for(let x of [-107,-91])rod([x,9,4],[x,10.29,4],1.28,chalk,21,9,.92)
 rod([-99,13,2],[-99,13,6],.086,chalk,21)
 // Against the sun, taper the primaries and bank the whole flock away.
 for(let i=0;i<24;i++){
  const p=[J(-135,-63),J(18,36),J(24,61)],a=J(-.13,.62)
  const axis=[cos(a),0,sin(a)],fwd=[sin(a),0,-cos(a)]
  const tint=[p[0],i,0]
  for(let s of [-1,1]){
   let v=(l,e)=>{
    let u=l/9,r=1.19*u,width=.199*(1-u**3)
    return add(p,add(mul(axis,s*r),add(mul(fwd,(e?width:-width)+.21*sin(3.66*u)),[0,.21*sin(3.94*u),0])))
   }
   for(let k=0;k<9;k++)quad(v(k,0),v(k,1),v(k+1,1),v(k+1,0),tint,20)
  }
  rod(add(p,mul(fwd,-.39)),add(p,mul(fwd,.21)),.043,tint,20,6,.111)
  rod(add(p,mul(fwd,.21)),add(p,mul(fwd,.497)),.111,tint,20,6,.014)
 }
 // Winter gulls. Hinged wing geometry deformed in the vertex program.
 for(let i=0;i<41;i++){
  let p=[R(-140,-64),R(18,37),R(16,63)]
  for(let s of [-1,1])for(let k=0;k<6;k++){
   let v=(l,e)=>add(p,[e?.32-l*.046:-.12-l*.243*sin(l*.46),.29*sin(l*.64),l*.23*s])
   quad(v(k,0),v(k,1),v(k+1,1),v(k+1,0),[p[2],i,s],16)
  }
 }
 flush()
 return {mesh:raw.slice(0,count),batches}
}
const layout={size:[80,32,80],step:19,origin:[40,2,49],scale:.055,stride:12,color:8,material:11,
 skip:[6,11,14,15,16,17,18,19,20,21],emit:[]}
