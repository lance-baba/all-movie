import {makeGroom} from './hair.js'
import {xiaoman} from './xiaoman.js'
const actorTest=people[1],headBone=actorTest.b.Head
const oldTuft=headBone.children.flatMap(o=>o.children).find(o=>o.material?.vertexColors)
const baseGeo=actorTest.skin.geometry,prior=baseGeo.groups,trimmed=[]
if(!oldTuft)throw Error('Missing temple strips')
// Mask the stock ponytail's isolated UV island and the old alpha cards.
// Keep the FBX data intact for the exact comparison view.
let dropped=0
for(const {start,count,materialIndex:m} of prior){
 if(m===2)continue
 const a=baseGeo.attributes
 for(let j=start;j<start+count;j+=3){
   if(m===1 && a.uv.getX(j)*690>300 && (1-a.uv.getY(j))*690>400 && a.restCm.getZ(j)<-12.61){dropped++;continue}
   const last=trimmed.at(-1)
   if(last&&last.materialIndex===m&&last.start+last.count===j)last.count+=3
   else trimmed.push({materialIndex:m,start:j,count:3})
 }
}
if(dropped!==214)throw Error('Incompatible source tail '+dropped)
pose(actorTest,[])
const mount=group(headBone)
setRot(mount,Q())
const groom=makeGroom(mount,xiaoman,{lights:[key,rim,darkFill],targetHeight:buffer.height})
window.inspection=true
const poses={
 left:[4,0,32.7,0],front:[33,0,32,0],right:[57,0,32.7,0],
 profile:[4,-48,42,0],back:[4,-104,40,1.8],crown:[33,0,31,27]
}
window.shoot=(name,before)=>{
 const [i,angle,span,high]=poses[name],P=act(1,i/24),az=room(1)
 handset.visible=false
 P.rig.rotation.y=angle*d;P.rig.updateMatrixWorld(true)
 const hd=pos(P.b.Head)
 const center=hd.clone().add(V(0,name==='profile'||name==='back'?6.3:name==='crown'?10.2:7.8,0))
 if(name==='profile'||name==='back')center.add(V(name==='profile'?2.66:3.65,-1.72,0).applyAxisAngle(Y,az))
 const distance=126
 const focus=center.clone().add(V(Math.sin(az)*distance,high+2,Math.cos(az)*distance))
 point(...focus.toArray(),...center.toArray(),2*Math.atan(span/(2*distance))/d)
 const target=pos(P.b.LEye).lerp(pos(P.b.REye),.5)
 fx.uniforms.focus.value=focus.distanceTo(target)
 fx.uniforms.t.value=4+i/24
 oldTuft.visible=before;groom.root.visible=!before
 baseGeo.groups=before?prior:trimmed
 groom.sync()
 capturePass(before)
 const proof={head:P.b.Head.matrixWorld.toArray(),camera:cam.matrixWorld.toArray(),fov:cam.fov,
   lamps:[key,rim,darkFill].map(o=>[...o.position.toArray(),o.color.getHexString(),o.intensity]),
   morph:P.skin.morphTargetInfluences.slice(),groom:groom.stats}
 return {proof,url:r.domElement.toDataURL('image/jpeg',.98)}
}
// Defocus the opaque scene before compositing thin, translucent fibres. Keep
// the depth attachment from that pass, so the face and ears occlude the hair.
const preblur=new T.WebGLRenderTarget(buffer.width,buffer.height,{type:T.HalfFloatType,depthBuffer:false})
const blurPass=new T.Scene(),copyPass=new T.Scene()
const focusFx=fx.clone()
focusFx.uniforms=fx.uniforms
focusFx.fragmentShader=fx.fragmentShader.split('vec2 dist=v-.5;')[0]+'gl_FragColor=vec4(c,1.);}'
focusFx.depthTest=false;focusFx.depthWrite=false
mesh(blurPass,new T.PlaneGeometry(2,2),focusFx)
mesh(copyPass,new T.PlaneGeometry(2,2),new T.MeshBasicMaterial({map:preblur.texture,depthWrite:false,depthTest:false}))
fx.fragmentShader=fx.fragmentShader.replace('if(rad>.29)','if(false)')
const groomView=new T.Scene()
const visibleGroom=groom.root
const overlay=new T.Group()
overlay.matrixAutoUpdate=false
groomView.add(overlay)
function capturePass(before){
 visibleGroom.visible=false
 r.setRenderTarget(buffer);r.render(world,cam)
 r.setRenderTarget(preblur);r.render(blurPass,quad)
 r.autoClear=false;r.setRenderTarget(buffer);r.render(copyPass,quad)
 if(!before){
  visibleGroom.visible=true
  overlay.matrix.copy(mount.matrixWorld);overlay.matrixWorldNeedsUpdate=true
  overlay.add(visibleGroom);r.render(groomView,cam);mount.add(visibleGroom)
 }
 r.autoClear=true
 r.setRenderTarget(null);r.render(screen,quad)
}
