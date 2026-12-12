from pathlib import Path
base=Path(__file__).resolve().parent
src=base.parent/'identity';hair=base.parent/'groom'
code='\n'.join((src/(x+'.inc')).read_text() for x in 'core identity materials portrait lens motion acting'.split())
code=code.split('window.frame=')[0].replace('1280,h=640','960,h=480').replace('w*1.5,h*1.5','w,h').replace('1536,1536','896,896').replace('i<16;i++','i<7;i++').replace('k/16.', 'k/7.').replace('sum/17.', 'sum/8.')
code=code.replace('const t=local+(g?7.5:2)','const t=window.now').replace('const look=(ahead=0)=>','const oldLook=(ahead=0)=>').replace(' const pitch=',""" const look=(a=0)=>window.yaw+3.6*Math.sin(t*1.36+a*1.36)+window.drift*s(.4,2.9,local+a)
 const pitch=window.nod+2*Math.cos(t*1.57)+2.1*Math.sin(local*1.9)+window.drop*s(2.1,4,local)
 const ignored=""").replace('const smile=g?s(2,4,local):.12','const smile=window.mood').replace('const lift=s(.17,1.33,local)*.66+.34*s(1.9,2.96,local)-.47*s(4.1,5.9,local)','const lift=.79+.08*Math.sin(.88*t)+.09*voice').replace('pulse(local,a-.078,a,a+.04,a+.144)','pulse(local+(t%2<0?0:window.offset),a-.105,a,a+.044,a+.18)')
code+= (hair/'inspect.inc').read_text().split('window.inspection=true')[0].replace('mount,xiaoman,','mount,{...xiaoman,density:.22},')
code+="""
oldTuft.visible=false;baseGeo.groups=trimmed
window.draw=(t,local,g,span,yaw,nod,j,u)=>{
 Object.assign(window,{now:t,yaw,nod,offset:(j%5)*.25,drift:[4,-6,3,-2][j%4],drop:t>177?-5:j%3===0?4:-2,mood:t>167?.96:t>130&&t<146?.63:t<8?.56:.12})
 const P=act(g,local),az=room(g),sign=g?-1:1
 groom.sync()
 const a=az+sign*((j%4-1.7)*.088+.047*u)
 const dist=127+span*.29, h0=(g?160:167)-span*.135
 const center=V(0,h0,0).add(V(sign*(span*.18),0,0).applyAxisAngle(Y,az))
 const cameraPos=V(Math.sin(a)*dist,h0+3+3*Math.sin(j),Math.cos(a)*dist)
 point(...cameraPos.toArray(),...center.toArray(),2*Math.atan(span*(1-.064*u)/(2*dist))/d)
 fx.uniforms.focus.value=cameraPos.distanceTo(pos(P.b.LEye).lerp(pos(P.b.REye),.5))
 fx.uniforms.t.value=t
 r.setRenderTarget(buffer);r.render(world,cam);r.setRenderTarget(null);r.render(screen,quad)
 return r.domElement.toDataURL('image/jpeg',.958).split(',')[1]
}
"""
