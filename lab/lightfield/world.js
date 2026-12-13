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
function geometry(id,seed,splitRocks=true){
 const R=rand(seed),shade=(c,a=.72,b=1.15)=>mul(c,R(a,b))
 let raw=new Float32Array(1<<21),count=0
 function tri(a,b,c,col,k=0,ns){
  if(splitRocks&&id===1&&k===2&&max(a[2],b[2],c[2])> -39&&min(a[2],b[2],c[2])> -44){
   // Shared edges generate the same displaced midpoint in either winding.
   function seam(a,b){
    const m=lerp(a,b,.5),d=sub(a,b),l=min(.135,.103*sqrt(dot(d,d)))
    let t=dot(m,[47.34,33.923,71.617])
    return add(m,[l*sin(t),.74*l*cos(3.12*t),l*sin(8.624*t)])
   }
   const x=seam(a,b),y=seam(b,c),z=seam(c,a)
   face(a,x,z,col,k);face(x,b,y,col,k);face(z,y,c,col,k);face(x,y,z,col,k)
  }else face(a,b,c,col,k,ns)
 }
 function face(a,b,c,col,k,ns){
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
   let B=[],N=10,M=6,skew=R(-.19,.19)*h,phase=R(0,6)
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
   const h=R(.28,.82)*L,u=[cos(a),0,sin(a)],l=mul([-sin(a),0,cos(a)],.107*h)
   const v=mul(UP,h*(hanging?-.67:.66)),q=add(p,add(v,mul(u,h*.82))),m=add(lerp(p,q,.47),[0,.22*h,0])
   const c=shade(leaf,.44,1.46)
   quad(p,add(m,l),q,sub(m,l),c,8)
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
   let y=abs(i)<3?R(-.21,.012):R(.064,.134)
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
   let q=[R(-46,46),-1,R(48,72)],h=R(4,17)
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
  for(let i=0;i<28;i++)R()
  for(let i=0;i<420;i++){
   let x=R(-7,7),z=R(-9,11),r=R(.035,.41)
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
 // Independent random stream keeps decorative changes out of the site layout.
 function cloister(){
  const r=rand(seed+3229),bronze=[.244,.111,.034],dark=[.092,.113,.079],fire=[.98,.32,.064]
  function wreath(x,y,z,rad){
   for(let j=0;j<12;j++){
    const u=[cos(j*pi/6),0,sin(j*pi/6)],v=cross(u,UP),a=[x,y,z]
    const root=add(a,mul(u,rad)),tip=add(add(a,mul(u,rad+.13)),[0,.194,0])
    let p=add(lerp(root,tip,.53),mul(u,.068))
    for(let s of [1,-1]){
     let b=add(p,mul(v,s*.119))
     tri(root,b,p,cream);tri(tip,p,b,stone)
    }
   }
  }
  // The reverse looks out into a flooded cypress garden.
  for(let j=0;j<52;j++){
   let x=r(-21,21),z=r(22,47),h=r(5,14)
   let p=[x,-.45,z],q=add(p,[r(-.45,.45),h,0])
   rod(p,q,.231,dark,0,7,.042)
   for(let k=0;k<23;k++){
    let t=r(.22,.97),b=lerp(p,q,t),rad=h*(1-t)*.23,a=r(0,tau)
    let e=add(b,[cos(a)*rad,rad*.21,sin(a)*rad])
    rod(b,e,.049,dark,0,4,.014)
    let c=mul(leaf,r(.118,.509))
    for(let f=0;f<7;f++){
     let u=lerp(b,e,r(.1,1.06)),w=[r(-.61,.61),r(.29,1.7),r(-.61,.61)]
     for(let side of [-1,1])tri(add(u,w),add(u,[-.58,0,.53*side]),add(u,[.46,0,-.48*side]),c,8)
    }
   }
  }
  // Arched drip edges, successive bands of worn moulding and the thin
  // capitals that catch skylight on the shaded side of each pier.
  for(let s of [-1,1]){
   let x=s*4.48
   for(let j=0;j<7;j++){
    let z=13-j*4.12
    for(let [y,r0,h,t] of [[.36,.86,.039,stone],[.814,.623,.04,cream],[4.46,.552,.049,cream],[4.55,.572,.062,bronze],[4.83,.628,.034,cream],[5.321,.819,.04,bronze]]){
     rod([x,y,z],[x,y+h,z],r0,t,0,22,r0+.017)
    }
    wreath(x,4.88,z,.563);wreath(x,.66,z,.58)
    if(j<6){
     for(let rad of [1.68,1.78,2.11]){
      arc([x-.624*s,5.36,z-2.06],Z,UP,rad,rad+.052,.136,rad<2?cream:stone,24)
     }
     for(let y of [1.73,1.81])box([8.31*s,y,z-2.06],1.39,.086,4.12,cream)
     for(let side of [-1,1]){
      for(let a=0;a<3;a++){
       let h=1.4+a*1.43
       box([8.31*s,3+h*.5,z-2.06+side*(.32+a*.39)],.19,h+.92,.051,metal)
      }
     }
    }
   }
  }
  // Broken panes and quatrefoils in the rose window.
  const p=[0,7.29,-12.06],glass=[[.031,.192,.172],[.037,.087,.112],[.31,.096,.028],[.064,.26,.28]]
  function polar(a,l,b=0){return add(p,[l*cos(a),l*sin(a),b])}
  for(let j=0;j<16;j++){
   let a=pi*j/8,l=a+pi/16
   for(let rr of [.81,1.9,2.89]){
    let q=polar(l,rr,.127)
    arc(q,X,UP,rr*.16,rr*.16+.038,.16,bronze,15,0,tau,7)
   }
   for(let side of [-1,1]){
    let m=polar(l,1.113,.22),q=polar(l+side*.132,1.73,.22),b=polar(l,2.11,.22)
    rod(m,q,.027,bronze,7,5);rod(q,b,.026,bronze,7,5)
   }
   for(let [u,v] of [[.62,1.04],[1.04,1.51],[1.51,2.17],[2.17,2.65],[2.69,3.13]]){
    let c=glass[(j+floor(v*1.7))%4],m=polar(l,(u+v)/2,-.09)
    let ring=[polar(a,u),polar(a,v),polar(a+pi/8,v),polar(a+pi/8,u)]
    for(let k=0;k<4;k++)if(r()>.25||u<.8)tri(ring[k],ring[(k+1)%4],m,mul(c,r(.66,1.46)),9)
   }
   for(let radius of [3.27,3.79])arc(p,X,UP,radius,radius+.078,1.62,stone,4,a,a+pi/8)
  }
  // Votive candles and brass detailing under the window.
  function candle(x,y,z,h){
   let q=y+h
   rod([x,y,z],[x,q,z],.044,cream,0,7)
   rod([x,q,z],[x,q+.087,z],.014,fire,4,9,.001)
  }
  for(let j=0;j<51;j++)candle(r(-1.38,1.38),2.423,r(-10.9,-9.65),r(.065,.42))
  for(let rad of [.53,.62]){
   arc([0,3.04,-10.53],X,UP,rad,rad+.033,.074,bronze,40,0,tau,7)
  }
  for(let j=0;j<29;j++){
   let a=tau*j/29,u=[cos(a),sin(a),0],q=[0,3.04,-10.53]
   rod(add(q,mul(u,.64)),add(q,mul(u,j%2?.92:.76)),.022,gold,7,4,.003)
  }
  for(let side of [-1,1]){
   for(let j=0;j<7;j++){
    let x=side*r(1.64,3.14),z=-9.31-r(.02,.78),y=1.11
    rod([x,y,z],[x,y+.26,z],.146,bronze,7,8,.067)
    candle(x,y+.26,z,r(.14,.67))
   }
   for(let j=0;j<3;j++){
    let z=-7.6+j*4.12,x=side*3.26
    box([x,.147,z],.53,.4,.58,stone)
    rod([x,.34,z],[x,.51,z],.25,bronze,7,8,.133)
    rod([x,.51,z],[x,1.28,z],.058,bronze,7,8)
    rod([x,1.26,z],[x,1.42,z],.073,bronze,7,8,.231)
    for(let [y,r] of [[.52,.148],[.67,.091],[1.1,.104],[1.21,.096],[1.42,.252]])rod([x,y,z],[x,y+.048,z],r,metal,0,12,.9*r)
    for(let k=0;k<3;k++)candle(x+side*(k-1)*.109,1.42,z,r(.055,.235))
   }
  }
  // Creeping vines, fern fronds and leaf litter at the damp edges.
  for(let s of [-1,1])for(let j=0;j<6;j++){
   let z=13-j*4.12
   for(let i=0;i<16;i++){
    let x=3.87*s,q=z-r(0,4.1),h=r(1,5.7),sag=r(.023,.21)
    if(j===1&&s===1)h*=.63
    let at=t=>[x+sag*sin(t*2.1)-s*.041*t,8.18-t,q+.17*cos(t*2.28)]
    for(let t=0;t<h;t+=.163){
     let a=at(t),b=at(t+.163)
     rod(a,b,.009,dark,1,3)
     let dir=[r(-1,1),-.74,r(-1,1)],w=r(.024,.091),v=mul(unit(cross(dir,UP)),w)
     let m=add(a,mul(dir,w)),col=mul(leaf,r(.34,1.44))
     quad(a,add(m,v),add(a,mul(dir,w*2.17)),sub(m,v),col,8)
    }
   }
   for(let c=0;c<22;c++){
    let x=r(2.38,4.47)*s,q=z-r(0,4.1),p=[x,.04,q]
    for(let k=0;k<3;k++){
     let a=r(0,tau),l=r(.23,1.17),u=[cos(a),0,sin(a)],v=cross(u,UP),col=mul(leaf,r(.37,1.51))
     function stem(t){return add(p,mul(add(mul(u,.73*t),mul(UP,t*(1.46-1.03*t))),l))}
     for(let i=0;i<9;i++){
      let t=i/9,m=stem(t),e=stem(t+.137)
      const w=l*(1.1-t)*.123
      for(let side of [-1,1]){
       let tip=add(stem(t+.185),mul(v,w*side))
       tri(m,e,tip,col,8)
      }
     }
    }
   }
  }
  for(let j=0;j<225;j++){
   let x=r(-4.8,4.8),z=r(-8,10),p=[x,abs(x)>2.94?.143:.021,z]
   let a=r(0,tau),u=mul([sin(a),0,cos(a)],r(.037,.143)),v=mul(cross(u,UP),.39)
   let mid=add(p,mul(u,.48));quad(p,add(mid,v),add(p,u),sub(mid,v),mul(gold,r(.27,1.14)),1)
  }
 }

 function cape(){
  // Distant continuous ridges, built from folded strata and erosive noise.
  function mountains(){
   for(let j=0;j<4;j++){
    let prev
    for(let i=0;i<=196;i++){
     let x=(i-98)*1.48+4*sin(i*.075+j),z=-51.-j*25.-6*cos(x*.107+j)
     let l=x+j*39.18
     let h=9.5+3.7*j+3.4*sin(l*.167)+5.12*cos(l*.081)+1.33*sin(l*.511)+R(-1.38,1.34)
     let gap=1-Math.exp(-(((x+(-z+15)*.433)/21)**2))
     h=(h*.77+2.6*sin(x*.068+j*2.))*(gap*.67+.18)
     h-=j===0?2:0
     let row=[]
     for(let b=0;b<13;b++){
      let u=b/12,v=1-abs(u*2-1),dx=R(-.6,.6)
      row.push([x+3.15*v+dx+.71*sin(12*v+i*.39), -1.61+h*pow(v,1.58)+R(-.71,.71)*v,z+33*(u-.5)+2.8*sin(x*.45+v)])
      if(i&&b)quad(prev[b-1],prev[b],row[b],row[b-1],shade(rock,.31,.91),2)
     }
     prev=row
    }
   }
  }
  mountains()
  // Slanted sediment shelves are continuous from summit to waterline. Each
  // ledge also carries its own smaller, angular blocks and eroded scree.
  function headland(x,z,w,h,d,phase){
   const n=67,m=32
   let a=[],skew=R(-.32,.32),freq=R(2.23,5.66)
   for(let j=0;j<=m;j++){
    let row=[],u=j/m
    for(let i=0;i<n;i++){
     let angle=i*tau/n
     let v=angle+.11*u+.036*sin(j*.62+angle*3)
     let g=cos(3*v+phase)*.114+sin(7*v+phase)*.097+cos(13*v-.56)*.05
     let shelf=sin(u*freq*6.28+2*sin(v*2.))-cos(u*62+v*3.2)
     let rad=(1.+g+.058*shelf+R(-.031,.045))*(1.-.43*u-.51*pow(u,7))
     let xx=x+cos(v)*w*rad+u*skew*w,zz=z+sin(v)*d*rad
     let yy=-1.7+(h+1.7)*u+(.28*sin(3*v+phase)+.14*cos(10*v)+R(-.1,.1))*(1.1-u*.58)+.26*(xx-x)*(1-u)
     row.push([xx,yy,zz])
    }
    for(let i=0;i<n;i++){
     let k=(i+1)%n,C=shade(rock,.63,1.23)
     if(j)quad(a[i],a[k],row[k],row[i],C,2)
     if(j==m)tri(row[i],row[k],[x+w*skew,h+.057,z],C,2)
     if(j>3&&j<30&&R()<.078){
      let [a,b,c]=row[i],s=R(.14,.76)
      crag([a,b-.65*s,c],s*R(1.12,1.83),s*R(.91,1.7),s*R(.72,1.62),C,7,3,.15)
     }
    }
    a=row
   }
  }
  for(let [x,z,w,h,d] of [[4,-14,9.16,6.51,9.43],[-18.74,-18,5.87,6.06,5.7],[-23,-19,4.1,9.4,4.3],[-10.15,4,5.42,2.59,6.27],[13,7,6.72,5.7,8.55],[24,-10,8.31,8.2,10.6]]){
   headland(x,z,w,h,d,R(0,6))
   for(let i=0;i<47;i++){
    const a=R(0,tau),t=R(.47,1.24),r=R(.34,2.06)
    let Y=h*(1.-pow(t,1.7))*R(.47,1.03)
    crag([x+cos(a)*w*t,-1.07,z+sin(a)*d*t],r,max(.85,Y+1.21),r*R(.63,1.55),shade(rock,.55,1.15),8,3,.12)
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
   box(add(q,[0,.47,0]),.69,.082,.364,cream,0,A,UP,u)
   for(let side of [-1,1])box(add(q,mul(A,side*.231)),.078,.89,.33,cream,0,A,UP,u)
   for(let y of [-.16,.16])box(add(add(q,[0,y,0]),mul(u,.156)),.39,.037,.051,metal,0,A,UP,u)
   box(q,.47,.92,.23,metal,0,A,UP,u)
   box(add(q,mul(u,.13)),.295,.69,.035,j%2?gold:[.008,.009,.009],j%2?4:0,A,UP,u)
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
  // Cornices, glazed lights, eaves, chimney, window casements and service rails.
  for(let [y,r,h] of [[7.7,2.03,.14],[11.18,1.64,.066],[13.38,1.49,.056],[16.15,1.28,.076],[16.47,1.53,.083],[16.68,1.69,.068],[17.04,1.94,.093],[17.36,1.17,.089],[18.71,1.29,.073]]){
   drum(y,y+h,r,r-.024,metal)
  }
  for(let j=0;j<14;j++){
   let u=[cos(tau*j/14),0,sin(tau*j/14)]
   rod(add([x,15.84,z],mul(u,1.2)),add([x,16.89,z],mul(u,1.74)),.064,metal,0,6)
   rod(add([x,18.94,z],mul(u,1.28)),add([x,19.75,z],mul(u,.23)),.025,metal,0,5)
  }
  for(let r of [-.7,.7]){
   box([7+r,7.49,-11.17],.75,.91,.12,metal)
   box([7+r,6.98,-11.13],.81,.125,.253,cream)
   box([7+r,8.01,-11.13],.81,.092,.21,cream)
   for(let s of [-1,1])box([7+r+s*.303,7.49,-11.104],.081,.94,.26,metal)
  }
  for(let j=0;j<13;j++)box([7,6.7+.137*j,-11.258],3.012,.024,.072,rock)
  box([7,8.26,-13],3.49,.096,3.91,metal)
  box([7,8.55,-13],1.94,.63,3.41,stone,3)
  box([7.87,9,-13.64],.45,1.77,.63,rock)
  box([7.87,9.85,-13.64],.61,.18,.74,metal)
  for(let j=0;j<3;j++){
   let q=[7.56+j*1.4,8.77-j*1.18,-10+j*.91]
   box(q,.91,.083,.107,metal)
   for(let s of [-1,1])rod(add(q,[s*.32,0,0]),add(q,[s*.32,.17,0]),.055,cream)
  }
  for(let j=0;j<28;j++){
   let y=7.73+.306*j,r=1.963-j*.025
   const v=[.762,0,.648],u=cross(v,UP)
   let q=add([x,y,z],mul(v,r))
   rod(add(q,mul(u,-.24)),add(q,mul(u,.24)),.023,metal,0,4)
   for(let s of [-1,1])rod(add(q,mul(u,.217*s)),add(add(q,mul(u,.217*s)),[-.02,.32,-.018]),.029,metal,0,5)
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
 if(id>=2)baths({id,seed,R,shade,tri,quad,prism,box,rod,arc,crag,vine,sprig});else if(id===0){abbey();cloister()
  for(let s of [-1,1])for(let j=0;j<9;j++){
   let z=R(-9,9),x=s*R(2.41,3.09)
   for(let k=0;k<27;k++){
    let r=R(.024,.199),q=[x+R(-.52,.52),-.068,z+R(-.68,.68)]
    crag(q,r,R(.087,.224),r*.72,shade(stone),5,1)
    if(k%3===0)sprig(add(q,[0,.13,0]),R(.21,.72))
   }
  }
  for(let s of [-1,1])for(let i=0;i<5;i++){
   let x=3.78*s,z=9.1-i*4.12
   for(let j=0;j<4;j++)vine([x+R(-.32,.32),6.54,z+R(-.16,.16)],R(.69,4.87))
  }
 }else {
  cape()
  for(let j=0;j<7;j++)for(let side of [-1,1]){
   let h=3*j+.01
   function wing(t,front){
    let u=t/9
    return [front?.134-.31*u*u:-.108-.147*u+.08*u*u,h+.14*sin(pi*u)-.042*u,side*u*.62]
   }
   for(let t=0;t<9;t++)quad(wing(t,true),wing(t,false),wing(t+1,false),wing(t+1,true),metal,6)
   tri([.34,h-.01,0],[-.26,h,.069*side],[-.19,h-.034,0],metal,6)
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
