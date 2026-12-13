// Lightfield · metres, +Y up, camera looks down −Z at zero yaw.
const pi=Math.PI, tau=2*pi, {sin,cos,sqrt,abs,min,max,floor,pow}=Math
const add=(a,b)=>a.map((v,i)=>v+b[i]), sub=(a,b)=>a.map((v,i)=>v-b[i]), mul=(a,n)=>a.map(v=>v*n)
const cross=([a,b,c],[x,y,z])=>[b*z-c*y,c*x-a*z,a*y-b*x]
const dot=(a,b)=>a.reduce((s,v,i)=>s+v*b[i],0),unit=a=>mul(a,1/(sqrt(dot(a,a))||1))
const UP=[0,1,0], X=[1,0,0], Z=[0,0,1]
const basis=d=>{let r=unit(cross(d,UP));return [...r,...cross(r,d),...d]}
const lerp=(a,b,t)=>add(mul(a,1-t),mul(b,t))
function rand(seed){return (a=0,b=1)=>{seed=(Math.imul(1664525,seed)+1013904223)>>>0;return a+(b-a)*(seed/4294967296)}}
const stone=[.52,.445,.335],cream=[.74,.67,.51],metal=[.083,.083,.075],gold=[.48,.259,.065],leaf=[.13,.26,.052],rock=[.135,.147,.16]
function geometry(id,seed){
 const R=rand(seed),shade=(c,a=.72,b=1.15)=>mul(c,R(a,b))
 let raw=new Float32Array(1<<21),count=0
 function tri(a,b,c,col,k=0,ns){
  if(count+30>raw.length){const t=new Float32Array(raw.length*2);t.set(raw);raw=t}
  let n=ns||unit(cross(sub(b,a),sub(c,a)))
  for(const v of [a,b,c]){
   const f=ns?n[v===a?0:v===b?1:2]:n
   for(const p of [v,f,col]){raw[count++]=p[0];raw[count++]=p[1];raw[count++]=p[2]}
   raw[count++]=k
  }
 }
 function quad(a,b,c,d,col,k=0){tri(a,b,c,col,k);tri(a,c,d,col,k)}
 function prism(a,b,c,d,e,f,g,h,col,k){
  quad(a,b,c,d,col,k);quad(h,g,f,e,col,k);quad(a,e,f,b,col,k);quad(d,c,g,h,col,k);quad(a,d,h,e,col,k);quad(b,f,g,c,col,k)
 }
 function box(p,w,h,d,c,k=0,A=X,B=UP,C=Z){
  let u=mul(A,w*.5),v=mul(B,h*.5),z=mul(C,d*.5)
  let a=sub(sub(sub(p,u),v),z),b=add(a,mul(u,2)),t=mul(v,2),s=mul(z,2)
  prism(a,b,add(b,t),add(a,t),add(a,s),add(b,s),add(add(b,s),t),add(add(a,s),t),c,k)
 }
 function rod(p,q,r,c,k=0,n=8,r2=r){
  let l=unit(sub(q,p)),x=unit(cross(l,abs(l[1])>.96?Z:UP)),z=cross(l,x)
  let a,b,d
  for(let i=0;i<=n;i++){
   const t=i*tau/n,v=add(mul(x,cos(t)),mul(z,sin(t))),e=add(p,mul(v,r)),f=add(q,mul(v,r2))
   if(i){
    tri(a,b,f,c,k,[d,d,v]);tri(a,f,e,c,k,[d,v,v])
    if(n>=6){tri(p,a,e,c,k);tri(q,b,f,c,k)}
   }
   a=e;b=f;d=v
  }
 }
 function arc(p,u,v,r,s,w,c,n=20,t0=0,t1=pi,k=0,gap=.003){
  let z=mul(cross(u,v),w*.5)
  const pt=(t,r)=>add(p,add(mul(u,r*cos(t)),mul(v,r*sin(t))))
  for(let i=0;i<n;i++){
   let t=t0+i*(t1-t0)/n,l=t+(t1-t0)/n-gap
   let a=pt(t,r),b=pt(l,r),d=pt(t,s),e=pt(l,s)
   prism(...[a,b,e,d].map(x=>sub(x,z)),...[a,b,e,d].map(x=>add(x,z)),shade(c,.85,1.08),k)
  }
 }
 // Jagged, tapered cross-sections for rubble and sea stacks.
 function crag([x,y,z],w,h,d,c,n=9,m=4,tilt=.11){
  if(id===1&&z> -49&&h>1){
   const seed=R(0,55),wiggle=R(.026,.18)
   // The rock strata break at different heights on adjacent columns.
   let B=[],N=13,M=9,skew=R(-.19,.19)*h,phase=R(0,6)
   for(let j=0;j<=M;j++){
    const layer=[],u=j/M,base=1-.25*u-.43*pow(u,8)+.077*sin(j*2.3+seed)
    for(let i=0;i<N;i++){
     const t=tau*i/N+phase,rad=base*(1+wiggle*cos(3*t+seed)+.069*sin(5*t+j*.41)+R(-.061,.061))
     layer.push([x+skew*u+w*rad*cos(t),y+h*(u*(.975+.077*sin(t+seed))+.034*R(-1,1)),z+d*rad*sin(t)+skew*u*.5])
    }
    for(let i=0;i<N;i++){
     let k=(i+1)%N,C=shade(c,.87,1.16)
     if(j)quad(B[i],B[k],layer[k],layer[i],C,2)
     if(j==M)tri(layer[i],layer[k],[x+skew,y+h*1.014,z+skew*.5],c,2)
    }
    B=layer
   }
   return
  }
  let A=[],B=[],dx=R(-1,1)*h*tilt,dz=R(-1,1)*h*tilt
  for(let i=0;i<n;i++){let t=(i+R(-.23,.23))*tau/n;A.push([cos(t)*w*R(.77,1.18),sin(t)*d*R(.78,1.1),R(.8,1.1)])}
  for(let j=0;j<=m;j++){
   let u=j/m,bro=.96-.26*u**3,layer=[]
   for(let [a,b,g] of A){
    let e=R(.92,1.06)*bro
    layer.push([x+a*e+dx*u,y+h*(u*g+R(-.045,.045)),z+b*e+dz*u])
   }
   for(let i=0;i<n;i++){
    let l=(i+1)%n,C=shade(c,.82,1.13)
    if(j)quad(B[i],B[l],layer[l],layer[i],C,2)
    if(j==m)tri(layer[i],layer[l],[x+dx,y+h*1.01,z+dz],C,2)
   }
   B=layer
  }
 }
 function sprig(p,L,hanging=false){
  let a=R(0,tau)
  for(let i=0;i<7;i++){
   a+=2.4
   const h=R(.45,1.2)*L,u=[cos(a),0,sin(a)],l=mul([-sin(a),0,cos(a)],.107*h)
   const v=mul(UP,h*(hanging?-.67:.66)),q=add(p,add(v,mul(u,h*.82))),m=add(lerp(p,q,.47),[0,.22*h,0])
   const c=shade(leaf,.44,1.46)
   quad(p,add(m,l),q,sub(m,l),c,1)
  }
 }
 function vine(p,L){
  const dx=R(-.22,.22)
  for(let j=0;j<L;j+=.165){
   let q=add(p,[.06*sin(4*j)+dx*j/L,-j,.071*cos(j*6)])
   rod(q,add(q,[dx*.07,-.21,0]),.012,metal,1,3)
   if(R()<.74)sprig(q,R(.083,.33)*(1-.41*j/L),true)
  }
 }
 function pillar(x,z,h){
  function band(y,l,r,C=stone,s=r){rod([x,y,z],[x,y+l,z],r,shade(C,.76,1.04),0,14,s)}
  box([x,.05,z],1.42,.55,1.42,stone)
  band(.32,.13,.85);band(.45,.1,.81,stone,.63);band(.55,.09,.65,cream);band(.64,.19,.59,stone,.48)
  for(let j=.83;j<h-.501;j+=.7)band(j,min(.694,h-.5-j),.45,stone)
  if(h<4)return
  for(let j=0;j<8;j++){let a=j*pi/4,U=[x+.434*cos(a),.7,z+.434*sin(a)]
   rod(U,[U[0],h-.5,U[2]],.089,stone,0,6)}
  for(let [s,l,r] of [[.64,.083,.58],[.548,.097,.54],[.45,.26,.54],[.19,.08,.75]])band(h-s,l,r,cream,s==.45?.73:r)
  box([x,h-.05,z],1.55,.157,1.55,shade(cream))
 }
 function abbey(){
  for(let i=-10;i<=10;i++)for(let j=-13;j<=14;j++){
   let x=i*1.15,z=j*1.05
   if(abs(i)<3&&R()<.84)continue
   let y=abs(i)<3?R(-.16,.05):R(.064,.134)
   box([x,y-.15,z],1.127,.30,1.036,shade(stone,.4,.79),0)
   if(R()<.19)sprig([x,y,z],R(.16,.46))
  }
  for(let s of [-1,1]){
   for(let j=0;j<=6;j++){
    const x=s*4.48,z=13-j*4.12,h=5.36
    pillar(x,z,h)
    let p=[x,h,z-2.06]
    if(j<6){
     for(let [r,w,d]of [[1.76,.47,1.04],[1.62,.12,.98],[1.87,.12,1.23],[2.18,.15,1.21]])arc(p,Z,UP,r,r+w,d,stone,15)
     box([x,7.99,z-2.06],1.19,.27,4.13,stone)
     for(let g of [-1,1])for(let b=0;b<4;b++){
      let D=1.01+b*.295,H=2.56-sqrt(max(0,2.26**2-D**2))
      box([x,h+2.56-H*.5,z-2.06+g*D],.98,H,.3,shade(stone))
     }
     for(let k=0;k<5;k++)vine([x-s*.61,7.94,z-R(0,4)],R(.2,3.22))
     // Outer aisle. Broken lancets open onto distant trees.
     let v=8.31*s
     box([v,3.21,z],1.3,6.77,1.34,shade(stone))
     box([v,.73,z-2.06],1,1.88,4.14,stone)
     for(let b=-1;b<=1;b++)box([v,3.98,z-2.06+b*.71],.26,4.84,.08,metal)
     arc([v,5.42,z-2.06],Z,UP,1.5,2.2,1,stone,13)
     box([v,4.64,z-2.06],.21,.089,3.27,metal)
    }
    // Clerestory and broken ribs of the roof.
    box([x,9.6,z],.92,3.5,1.06,stone)
    if(s==1){
     if(j!=2)arc([0,7.92,z],X,UP,4.13,4.57,.63,stone,26,0,j==4?1.18:pi)
     if(j==3||j==5)for(let a=0;a<9;a++)vine([R(-3.4,3.4),11.82,z+.35],R(1,3.4))
    }
    for(let b=0;b<12;b++)sprig([x+R(-.85,.85),.08,z+R(-1,1)],R(.31,.98))
   }
   for(let i=0;i<38;i++){
    let p=[s*R(15,29),-1,R(-27,21)],h=R(7,21)
    rod(p,add(p,[R(-2,2),h,0]),R(.15,.55),metal,1,6,.093)
    for(let j=0;j<5;j++)crag(add(p,[R(-2,2),h*R(.4,.9),R(-2,2)]),R(1,3),R(1,4),R(1,3),shade(leaf,.31,.89),6,1)
   }
  }
  // Deep apse, stone rose and radial tracery.
  const p=[0,7.29,-12.06],D=3.55
  for(let j=0;j<48;j++){
   let t=tau*j/48,l=tau*(j+1)/48
   function radial(a,f){return [f*cos(a),p[1]+f*sin(a),p[2]]}
   const pts=[radial(t,D),radial(l,D),radial(l,7.47/max(abs(cos(l)),abs(sin(l)))),radial(t,7.47/max(abs(cos(t)),abs(sin(t))))]
   let v=[0,0,.51];prism(...pts.map(q=>add(q,v)),...pts.map(q=>sub(q,v)),shade(stone,.57,.72))
  }
  for(let [r,w,d] of [[3.14,.46,1.37],[3.44,.21,1.57],[3,.14,1.21],[.52,.11,.43],[1.02,.11,.51],[2.67,.1,.6]])arc(p,X,UP,r,r+w,d,cream,36,0,tau)
  for(let i=0;i<16;i++){
   let a=i*pi/8,u=[cos(a),sin(a),0],q=add(p,mul(u,2.31))
   rod(add(p,mul(u,.57)),add(p,mul(u,3.16)),.051,stone,0,6)
   arc(q,X,UP,.397,.48,.29,cream,13,0,tau)
   if(i<8)vine(add(q,[0,0,.55]),R(.5,2.4))
  }
  // Distant buttresses close the reverse view.
  for(let j=0;j<34;j++){
   let q=[R(-25,25),-1,R(21,38)],h=R(4,17)
   crag(q,R(3,7),h,R(3,6),shade(rock),8,3)
  }
  // Narrow banners with tattered hems, an engraved border and cloth folds.
  for(let side of [-1,1])for(let [xx,zz,top,len] of [[3.6,-9.7,7.6,5.17],[3.79,-2.83,6.96,4.05],[4.21,5.5,7.56,3.88]]){
   let x=xx*side
   rod([x-.71,top,zz],[x+.71,top,zz],.043,gold)
   rod([x,top,zz],[side*4.48,top+.51,zz-.41],.061,metal)
   let last
   for(let i=0;i<=45;i++){
    let q=i/45,L=len*(1.-.153*abs(2*q-1.)-R(0,.039)-(i%9?.0:.089))
    let line=[]
    for(let j=0;j<=16;j++){
     let v=j/16
     line.push([x+q*1.09-.545+.088*v*v,top-L*v,zz+.06*sin(q*26+v)+.04*sin(q*41-v)+v*v*.21])
     if(i&&j){
      let c=i==4||i==42||j==2||j==14?gold:[.458,.018,.006]
      quad(last[j-1],line[j-1],line[j],last[j],c,5)
     }
    }
    last=line
   }
  }
  for(let j=0;j<6;j++)box([0,.117+j*.176,-10.62-j*.24],8.25,.25,4.5-j*.43,shade(stone))
  for(let j of [-1,1])pillar(j*3.59,-10.44,5.36)
  box([0,1.63,-10.31],2.51,1.23,1.35,stone);box([0,2.3,-10.31],3.14,.23,1.64,cream)
  for(let i=0;i<14;i++)rod([R(-1,1),2.36,-10],[R(-.98,.98),2.52,-10],.026,gold)
  for(let i=0;i<420;i++){
   let x=R(-7,7),z=R(-9,11),r=R(.035,.55)
   if(abs(x)<2&&R()<.94)continue
   crag([x,-.12,z],r,r*R(.71,1.54),r*R(.52,1.48),shade(stone,.36,.84),6,1)
   if(i%3==0)sprig([x,.11,z],r*1.45)
  }
  for(let j=0;j<31;j++){
   let x=R(-2.8,2.8),z=R(-7,10)
   for(let i=0;i<9;i++){
    let rad=R(.043,.153),p=[x+R(-.56,.56),R(.007,.019),z+R(-.58,.58)],a=R(0,6),col=shade(leaf,.42,1.36)
    let q=t=>add(p,[cos(t)*rad,.011*sin(5*t),sin(t)*rad])
    for(let b=0;b<11;b++)tri(p,q(a+b*.54),q(a+(b+1)*.54),col,1)
   }
  }
  for(let i=0;i<53;i++)vine([R(-4,4),R(10,14),-11.17],R(.2,4.1))
 }
 function cape(){
  // The tallest point is aligned with the lighthouse platform.
  for(let layer=0;layer<3;layer++)for(let i=0;i<46;i++){
   let x=R(-117,120),z=R(-84,-57)-layer*31
   let h=3+pow(.5+.5*cos(x*.107-layer*2),2)*R(6,21)
   crag([x,-4,z],R(6,26),h*.73+layer*3,R(6,26),shade(rock),16,7,.57)
  }
  for(let k=0;k<5;k++){
   const [x,z,w,h,d]=[[4,-14,8.4,6.45,8],[-18,-18,6,11,4],[-9,4,4.3,3.4,6],[13,7,5,6,9],[24,-10,7.6,9.1,10]][k]
   for(let i=0;i<88;i++){
    const a=i*2.4,t=sqrt(R()),r=R(.61,2.3)
    let height=h*(1-pow(t,2.7))*R(.63,1.1)
    crag([x+cos(a)*w*t,-1.4,z+sin(a)*d*t],r,height+1.24,r*R(.7,1.31),shade(rock,.41,1.05),7,5,.26)
   }
  }
  for(let i=0;i<124;i++){
   let x=R(-19,20),z=R(-17,9),r=R(.16,1.32)
   if(abs(x)<3&&z>0)continue
   crag([x,-.48,z],r,r*R(.44,.91),r*R(1,1.6),rock,8,2)
  }
  const x=4,z=-14
  const drum=(a,b,r,s,c,k=0)=>rod([x,a,z],[x,b,z],r,c,k,38,s)
  const red=[.52,.071,.029],white=[.86,.81,.69]
  drum(2,6.4,3.62,2.91,rock,2);drum(6.4,6.71,3.01,3.01,stone)
  drum(6.7,7.7,2.07,1.91,rock,2);drum(7.7,11.2,1.91,1.61,white,3)
  drum(11.2,13.36,1.61,1.43,red,3);drum(13.36,16.41,1.43,1.18,white,3)
  drum(16.39,16.87,1.22,1.72,stone);drum(16.85,17.08,1.8,1.8,metal)
  drum(17.08,17.5,1.1,1.1,red);drum(17.48,18.74,.94,.94,[1,.51,.13],4)
  drum(18.72,18.94,1.25,1.25,metal);drum(18.9,19.72,1.28,.24,red)
  drum(19.72,19.97,.16,.16,metal);drum(19.94,21,.048,.048,metal)
  for(let j=0;j<18;j++){
   let t=tau*j/18
   let p=(r,y,k=0)=>[x+r*cos(t+k),y,z+r*sin(t+k)]
   rod(p(1.73,17.08),p(1.73,17.97),.023,metal,0,5)
   rod(p(1,17.49),p(1,18.78),.042,metal,0,5)
   rod(p(2.86,6.71),p(2.86,7.55),.038,metal,0,5)
   for(let y of [7.5,17.55,17.95]){
    let r=y<9?2.86:1.73
    rod(p(r,y),p(r,y,tau/18),.026,metal,0,5)
   }
  }
  for(let j=0;j<5;j++){
   let y=8.13+j*1.69,d=1.89-j*.146
   let u=j%2?[-.84,0,.54]:[-.27,0,.96],A=cross(UP,u),q=add([x,y,z],mul(u,d))
   box(q,.47,.92,.23,metal,0,A,UP,u)
   box(add(q,mul(u,.13)),.295,.69,.035,j==1?gold:[.008,.009,.009],j==1?4:0,A,UP,u)
   box(add(q,[0,-.48,0]),.62,.086,.37,cream,0,A,UP,u)
  }
  // Light keeper's annex and wire run.
  box([7,6.6,-13],3,3.5,3.46,stone,3)
  for(let s of [-1,1]){
   box([7+s*.84,8.63,-13],2.02,.18,3.81,red,3,[.897,-s*.446,0],[s*.446,.897,0])
   box([7+s*.68,7.49,-11.22],.5,.73,.15,gold,4)
   box([7+s*.68,7.49,-11.13],.056,.77,.054,metal)
   box([7+s*.68,7.49,-11.13],.53,.052,.054,metal)
  }
  crag([7.1,-1.5,-12.96],3.43,7.96,3.41,rock,11,7,0)
  box([6.94,6.32,-12.78],3.91,.42,4.23,rock)
  for(let j=0;j<4;j++){
   crag([7.56+j*1.4,-1.5,-10+j*.91],1.95,7.3-j*1.18,1.85,rock)
   let u=[7.56+j*1.4,8.77-j*1.18,-10+j*.91]
   rod(add(u,[0,-6,0]),u,.082,metal)
   if(j<3)for(let k=0;k<10;k++){
    const q=v=>add(u,[1.4*v,-1.18*v-.54*sin(v*pi),.91*v])
    rod(q(k/10),q((k+1)/10),.022,metal,0,3)
   }
  }
 }
 if(id===0)abbey();else {
  cape()
  for(let j=0;j<7;j++)for(let side of [-1,1]){
   let h=3*j+.01,q=[-.065,h,.37*side]
   quad([.22,h,0],[-.15,h,0],[-.21,h,.31*side],q,metal,6)
   tri([-.21,h,.31*side],q,[-.27,h,.74*side],metal,6)
  }
 }
 return raw.slice(0,count)
}
const scenes=[
 {name:'沉水回廊',seed:771, sun:[-.84,.53,-.46], extent:24,center:[0,4,0],
  shots:[[[.38,1.35,8.7],[-1.11,1.72,4.61],[0,2.53,-9],61],[[1.12,.79,2.51],[1.93,1.05,-.51],[-4.23,3.12,-4.94],69],[[-2,3.13,-8.51],[-2.65,2.05,-5.43],[1.21,3.27,4],64]]},
 {name:'风暴之眼',seed:998, sun:[-.44,.14,-1],extent:54,center:[1,4,-14],
  shots:[[[.39,2.2,19.2],[-3.45,3.78,15],[-1.45,8.5,-14],48],[[-12,7.24,10.82],[-14,9,6],[3,10,-14],49],[[18,16,-3],[14,13,1],[2,12,-13],54]]}
]
