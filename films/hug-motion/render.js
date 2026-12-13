const {createCanvas}=require('./engine'),{paint}=require('./film'),S=require('./story.json'),fs=require('fs')
const w=720,h=1280
const canvas=createCanvas(w,h),c=canvas.getContext('2d')
function snap(t,lock){
 c.save();paint(c,t,lock);c.restore()
}
if(process.argv[2]==='movie'){
 for(let f=0;f<S.duration*S.fps;f++){
  snap(f/S.fps-S.intro)
  let b=canvas.data(),p=0;while(p<b.length)p+=fs.writeSync(1,b,p,b.length-p)
 }
}else{
 const O=createCanvas(1100,4*391),ctx=O.getContext('2d')
 const tests=[-.65,.71,1.25,3.75,5.93,6.6,7.57,8.44,10.42,12.7,13.92,16.64,17.72,18.23,18.62,19.6,21.21,21.7,22.41,24.05]
 tests.forEach((t,j)=>{snap(t);ctx.drawImage(canvas,j%5*220,391*Math.floor(j/5),220,391)})
 fs.writeFileSync('sheet.jpg',O.toBuffer('image/jpeg',92))
}
