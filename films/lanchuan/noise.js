// Seeded, tileable fractal field and its two derivatives, built once per context.
function noiseMap(N){
 const rnd=rand(1024), data=new Float32Array(N*N),rgb=new Uint8Array(4*N*N)
 for(let n=4;n<=N;n*=2){
  let t=Float32Array.from({length:n*n},()=>rnd(-1,1))
  let at=(i,j)=>t[(i%n)+(j%n)*n], fade=t=>t*t*(3-2*t),mix=(a,b,k)=>a+(b-a)*k
  let k=pow(n/4,-.57)
  for(let y=0;y<N;y++)for(let x=0;x<N;x++){
   let u=n*x/N,v=n*y/N,a=floor(u),b=floor(v),r=fade(u-a),s=fade(v-b)
   data[x+y*N]+=mix(mix(at(a,b),at(a+1,b),r),mix(at(a,b+1),at(a+1,b+1),r),s)*k
  }
 }
 const at=(i,j)=>data[(N+i)%N+((N+j)%N)*N],byte=x=>floor(max(0,min(x+128,255)))
 for(let y=0;y<N;y++)for(let x=0;x<N;x++)rgb.set([byte(at(x,y)*57),byte((at(x+1,y)-at(x-1,y))*389),byte((at(x,y+1)-at(x,y-1))*389),255],4*(x+N*y))
 return rgb
}
