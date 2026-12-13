// Camera-independent diffuse irradiance probes. The grid stores RGB bounce and
// local open sky. Static geometry is voxelized only when the layout changes.
const volumeSize=[64,40,80]
function lightGrid(mesh,id){
 const [nx,ny,nz]=volumeSize,plane=nx*ny,N=plane*nz
 const step=id?.65:.38,ox=nx/2,oy=3,oz=nz/2+(id?11:0)
 const pigment=new Float32Array(3*N),occupied=new Uint8Array(N)
 for(let i=0;i<mesh.length;i+=30){
  const mat=mesh[i+9]
  if(mat===6||mat===1||mat===5||mat===8)continue
  let x=mesh[i]/step+ox,y=mesh[i+1]/step+oy,z=mesh[i+2]/step+oz
  const ax=(mesh[i+10]-mesh[i])/step,ay=(mesh[i+11]-mesh[i+1])/step,az=(mesh[i+12]-mesh[i+2])/step
  const bx=(mesh[i+20]-mesh[i])/step,by=(mesh[i+21]-mesh[i+1])/step,bz=(mesh[i+22]-mesh[i+2])/step
  if(z+max(az,bz,0)<0||z+min(az,bz,0)>=nz)continue
  let n=min(96,1+floor(1.65*max(abs(ax),abs(ay),abs(az),abs(bx),abs(by),abs(bz))))
  for(let a=0;a<=n;a++)for(let b=0;b<=n-a;b++){
   let u=floor(x+(ax*a+bx*b)/n),v=floor(y+(ay*a+by*b)/n),w=floor(z+(az*a+bz*b)/n)
   if(u<0||v<0||w<0||u>=nx||v>=ny||w>=nz)continue
   let q=u+nx*v+plane*w
   if(occupied[q]===2)continue
   occupied[q]=mat===4?2:1
   for(let c=0;c<3;c++)pigment[q*3+c]=min(.84,mesh[i+6+c])
  }
 }
 // Trace 18 fixed directions to the first occupied cell. Reuse this transport
 // graph at each diffuse bounce and each change in sun direction.
 let rays=[]
 for(let x=-1;x<=1;x++)for(let y=-1;y<=1;y++)for(let z=-1;z<=1;z++){
  let len=x*x+y*y+z*z
  if(len>0&&len<3)rays.push([x,y,z])
 }
 let edges=new Int32Array(N*rays.length),open=new Float32Array(N)
 for(let q=0;q<N;q++){
  let x=q%nx,y=floor(q/nx)%ny,z=floor(q/plane),sky=0
  for(let r=0;r<rays.length;r++){
   const [a,b,c]=rays[r],d=a+nx*b+plane*c
   let m=min(a<0?x:a>0?nx-1-x:32,b<0?y:b>0?ny-1-y:32,c<0?z:c>0?nz-1-z:32)
   let hit=-1
   for(let j=1;j<=m;j++)if(occupied[q+j*d]){hit=q+j*d;break}
   if(hit<0)sky+=b>0?1:b==0?.24:0
   edges[q*rays.length+r]=hit
  }
  open[q]=sky/6.92
 }
 return function solve(sun){
  let a=new Float32Array(N*3),b=new Float32Array(N*3),total=new Float32Array(N*3)
  const d=mul(sun,1/max(...sun.map(abs)))
  const points=Array.from({length:78},(_,i)=>mul(d,i+1).map(Math.round))
  for(let q=0;q<N;q++)if(occupied[q]){
   let x=q%nx,y=floor(q/nx)%ny,z=floor(q/plane),lit=1
   for(let j=0;j<points.length;j++){
    let p=points[j],u=x+p[0],v=y+p[1],w=z+p[2]
    if(u<0||u>=nx||v>=ny||w<0||w>=nz)break
    if(occupied[u+nx*v+plane*w]){lit=0;break}
   }
   const lamp=occupied[q]===2
   for(let c=0;c<3;c++){
    let irradiance=(lamp?[8,5,2][c]:lit*[1.6,.87,.38][c])+open[q]*[.19,.28,.44][c]
    a[3*q+c]=pigment[3*q+c]*irradiance
   }
  }
  for(let pass=0;pass<2;pass++){
   for(let q=0;q<N;q++){
    let r=0,g=0,k=0
    for(let j=q*18;j<q*18+18;j++){
     let p=edges[j]*3
     if(p>=0){r+=a[p];g+=a[p+1];k+=a[p+2]}
    }
    let j=q*3
    total[j]+=r/18;total[j+1]+=g/18;total[j+2]+=k/18
    if(!pass&&occupied[q]){
     b[j]=r*pigment[j]/18;b[j+1]=g*pigment[j+1]/18;b[j+2]=k*pigment[j+2]/18
    }
   }
   a=b
  }
  // Low-pass filter the sparse directional samples before trilinear lookup.
  const data=new Uint8Array(N*4)
  for(let q=0;q<N;q++){
   const inner=q>plane&&q<N-plane&&q%nx>0&&q%nx<nx-1&&floor(q/nx)%ny>0&&floor(q/nx)%ny<ny-1
   for(let c=0;c<4;c++){
    const A=c===3?open:total,L=c===3?1:3,k=c===3?q:3*q+c
    let v=A[k]
    if(inner)v=.31*v+.115*(A[k-L]+A[k+L]+A[k-nx*L]+A[k+nx*L]+A[k-plane*L]+A[k+plane*L])
    data[4*q+c]=min(255,Math.round(255*(c===3?v:sqrt(v))))
   }
  }
  return data
 }
}
