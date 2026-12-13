// Camera-independent diffuse irradiance probes. The grid stores RGB bounce and
// local open sky. Static geometry is voxelized only when the layout changes.
const volumeSize=[64,40,80]
function probeGrid(vertices,layout){
 // Convert any interleaved triangle stream to Lightfield 08 static records.
 const {stride,material,color,skip,emit}=layout
 if(vertices.length%(stride*3)||!(layout.step>0))throw Error("invalid volume or mesh")
 const mesh=new Float32Array(vertices.length/stride*10)
 let p=0
 for(let i=0;i<vertices.length;i+=3*stride){
  let m=vertices[i+material]
  if(skip.includes(m))continue
  for(let k=i;k<i+stride*3;k+=stride){
   for(let c=0;c<3;c++){mesh[p+c]=vertices[k+c];mesh[p+6+c]=vertices[k+color+c]}
   mesh[p+9]=emit.includes(m)?4:0
   p+=10
  }
 }
 return lightGrid(mesh.subarray(0,p),0,layout)
}
function lightGrid(mesh,id,config={}){
 const volumeSize=config.size||[64,40,80]
 const [nx,ny,nz]=volumeSize,plane=nx*ny,N=plane*nz
 const step=config.step??(id===1?.65:id===3?.27:.38)
 const [ox,oy,oz]=config.origin||[nx/2,3,nz/2+(id===1?11:0)]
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
  const blocked=solarOcclusion(mesh,sun,config.scale??2)
  for(let q=0;q<N;q++)if(occupied[q]){
   let x=(q%nx-ox+.5)*step,y=(floor(q/nx)%ny-oy+.5)*step,z=(floor(q/plane)-oz+.5)*step
   const lit=id===3?0:blocked(x,y,z,step*.78)?0:1
   const lamp=occupied[q]===2
   for(let c=0;c<3;c++){
    let irradiance=(lamp?(id===3?[1,2,3]:[8,5,2])[c]:lit*[2.03,1.27,.71][c])+open[q]*[.19,.28,.44][c]
    a[3*q+c]=pigment[3*q+c]*irradiance
   }
  }
  for(let pass=0;pass<3;pass++){
   for(let q=0;q<N;q++){
    let r=0,g=0,k=0
    for(let j=q*18;j<q*18+18;j++){
     let p=edges[j]*3
     if(p>=0){r+=a[p];g+=a[p+1];k+=a[p+2]}
    }
    let j=q*3
    total[j]+=r/18;total[j+1]+=g/18;total[j+2]+=k/18
    if(pass<2&&occupied[q]){
     b[j]=r*pigment[j]/18;b[j+1]=g*pigment[j+1]/18;b[j+2]=k*pigment[j+2]/18
    }
   }
   ;[a,b]=[b,a]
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
// Exact parallel ray vs static triangles, used only to seed diffuse light.
// In a sun-aligned frame each ray has fixed (x,y). The cells accelerate
// candidate lookup, they never quantize the hit or store a sampled depth.
function solarOcclusion(mesh,sun,scale=2){
 const b=basis(sun),n=160
 const bins=Array.from({length:n*n},()=>[])
 const data=new Float32Array(mesh.length/30*10)
 function project(i,k){return mesh[i]*b[k]+mesh[i+1]*b[k+1]+mesh[i+2]*b[k+2]}
 const cell=x=>floor(x*scale)+n/2
 for(let i=0;i<mesh.length;i+=30){
  if([1,5,6,8].includes(mesh[i+9]))continue
  const x=project(i,0),y=project(i,3),z=project(i,6)
  const u=project(i+10,0),v=project(i+10,3),w=project(i+10,6)
  const a=project(i+20,0),h=project(i+20,3),c=project(i+20,6)
  const D=(u-x)*(h-y)-(v-y)*(a-x)
  if(abs(D)<1e-9)continue
  const p=i/3
  data.set([x,y,z,(h-y)/D,(x-a)/D,(y-v)/D,(u-x)/D,w-z,c-z,max(z,w,c)],p)
  let right=min(n-1,cell(max(x,u,a))),top=min(n-1,cell(max(y,v,h)))
  for(let j=max(0,cell(min(x,u,a)));j<=right;j++)
   for(let k=max(0,cell(min(y,v,h)));k<=top;k++)bins[j+n*k].push(p)
 }
 return (X,Y,Z,bias)=>{
  let x=X*b[0]+Y*b[1]+Z*b[2],y=X*b[3]+Y*b[4]+Z*b[5],z=X*b[6]+Y*b[7]+Z*b[8]+bias
  let j=cell(x),k=cell(y)
  if(j<0||k<0||j>=n||k>=n)return false
  let bucket=bins[j+n*k]
  for(let i=0;i<bucket.length;i++){
   let p=bucket[i]
   if(data[p+9]<=z)continue
   let dx=x-data[p],dy=y-data[p+1]
   let u=dx*data[p+3]+dy*data[p+4],v=dx*data[p+5]+dy*data[p+6]
   if(u>=0&&v>=0&&u+v<=1&&data[p+2]+data[p+7]*u+data[p+8]*v>z)return true
  }
  return false
 }
}
