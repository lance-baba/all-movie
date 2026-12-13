import * as T from './three.js'
export function ink({txt,sub,bg,fg,backlit}){
 const cv=document.createElement('canvas');cv.width=1024;cv.height=txt[0]==='@'?1024:448
 const g=cv.getContext('2d')
 g.fillStyle=bg;g.fillRect(0,0,1024,cv.height)
 g.textAlign='center';g.lineWidth=9;g.strokeStyle=g.fillStyle=fg
 if(txt==='@clock'||txt==='@gauge'){
  const clock=txt==='@clock'
  g.translate(512,512);g.fillStyle=clock?'#dccca7':'#cebda0';g.fillRect(-512,-512,1024,1024)
  g.strokeStyle=g.fillStyle='#282318'
  g.beginPath();g.arc(0,0,467,0,Math.PI*2);g.stroke()
  for(let i=0;i<(clock?60:51);i++){
   g.save();g.rotate(clock?i*Math.PI/30:-2.39+i*.0956)
   g.fillRect(-5,-458,i%5?7:18,i%5?26:61);g.translate(0,-337)
   if(i%5===0){
    g.rotate(clock?-i*Math.PI/30:2.39-i*.0956)
    g.font='bold '+(clock?96:60)+'px serif';g.fillText(clock?(i/5||12):i/5,0,29)
   }
   g.restore()
  }
  g.font='bold 33px serif';g.fillText(sub,0,168)
  if(clock){g.rotate(-1.63);g.fillRect(-19,-236,38,288);g.rotate(4.38);g.fillRect(-13,-392,26,451)}
  else g.rotate(.91)
  g.fillStyle='#8e2311';g.fillRect(-8,-386,16,467);g.beginPath();g.arc(0,0,34,0,Math.PI*2);g.fill()
 }else if(txt==='@stripe'){
  g.fillStyle='#db8f30';g.fillRect(0,0,1024,1024)
  g.fillStyle='#222320';g.transform(1,0,-.14,1,0,0)
  for(let i=0;i<1400;i+=128)g.fillRect(i,0,61,1024)
 }else{
  g.strokeRect(16,16,992,416);g.font='bold 211px sans-serif';g.fillText(txt,512,261,920)
  g.font='bold 64px monospace';g.fillText(sub,512,375,880)
  for(let x of [37,987])for(let y of [37,411]){
   g.fillStyle='#201917';g.beginPath();g.arc(x,y,10,0,Math.PI*2);g.fill()
  }
 }
 let seed=7382,rand=()=>((seed=seed*16807%2147483647)/2147483647)
 if(!backlit)for(let i=0;i<8200;i++){
  g.fillStyle='rgba(35,17,8,'+rand()*.8+')';g.fillRect(rand()*1024,rand()*cv.height,rand()*8,rand()*5)
 }
 let tex=new T.CanvasTexture(cv);if(txt==='@clock'||txt==='@gauge')tex.flipY=false;tex.anisotropy=4
 return tex
}
