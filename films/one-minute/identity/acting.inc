const {env}=await json('timing.json')
const blinks=[.5,2.74,4.16,5.53]
function act(g,local){
 const sign=g?-1:1,P=people[g],b=P.b
 for(let other of people){other.rig.visible=other===P;other.bodySh.visible=false;other.sh.forEach(s=>s.visible=false)}
 const t=local+(g?7.5:2),v=Math.round(t*24)
 const voice=window.inspection?0:.24*env[g][v-1]+.52*env[g][v]+.24*env[g][v+1]
 const shift=Math.sin(1.46*local+g),breath=Math.cos(local*2.27+g)
 const look=(ahead=0)=>window.inspection?
   k(local+ahead,[[0,12],[.45,11],[1.29,-22],[1.66,-24],[2.51,-52],[2.96,-51],[3.91,-1],[4,-1]]):
   k(local+ahead,[[0,-10],[1.05,-4],[1.85,-11],[2.58,-8],[3.36,-1],[4.3,-4],[5.48,-7],[6,-5]])
 const pitch=window.inspection?k(local,[[0,1],[.57,3],[1.24,-2],[1.96,2],[2.68,-1],[3.19,3],[3.9,1]]):k(local,[[0,13],[.72,2],[1.34,1],[2.34,8],[3.24,0],[3.69,4],[4.4,1],[5.58,4],[6,3]])
 const lean=1.25+1.3*breath+2*s(2,4,t)
 const headY=sign*look(),yaw=sign*(-5+look(window.inspection?-.115:0)*(window.inspection?.42:.32))
 const smile=window.inspection?.22:g?s(2,4,local):.12
 standing(P,g);support(P,g,t,shift,.18,7)
 turn(b.Spine1,Y,yaw*.41);turn(b.Spine2,Y,yaw*.59)
 turn(b.Spine1,X,lean*.55);turn(b.Spine2,X,lean*.45)
 turn(b.Spine2,Z,sign*(shift*1.87+1))
 turn(b.Neck,Y,(headY-yaw)*.37);turn(b.Neck,X,pitch*.34)
 setRot(b.Head,euler(headY,pitch+voice*.8+breath*.68,sign*(2.7+shift*1.68)).multiply(P.faceRest))
 for(const eye of [b.REye,b.LEye])setRot(eye,euler(sign*(look(window.inspection?.125:.19)+2),pitch*.62+1.4).multiply(P.eyeRest))
 const blink=Math.max(...blinks.map(a=>pulse(local,a-.078,a,a+.04,a+.144)))
 for(const [key,i] of Object.entries(P.morph)){
   const v=key.startsWith('EyeBlink')?blink:key.startsWith('MouthSmile')?smile*.55:key.startsWith('EyeSquint')?(g?.18:.41)+smile*.17:key==='JawOpen'?voice*.44:key==='MouthPucker'?voice*.18*(1+Math.cos(local*15)):key.startsWith('BrowDown')?.19:key==='BrowInnerUp'?.09:0
   P.skin.morphTargetInfluences[i]=v
 }
 arms(P,g,22,t,local/6,0,breath)
 // The support hand in the dialogue test hangs at the side. The other hand grips a radio.
 const S=lookBook.characters[g].hand,B=S==='L'?'R':'L'
 const A=pos(b[B+'_UpperArm']),span=b[B+'_Forearm'].position.length()+b[B+'_Hand'].position.length()
 const rest=A.add(V(-sign*(6+.77*shift),-span+2.5,6.5+breath))
 placeArm(P,B,rest,V(-sign*.55,-.11,-1),wristFrame(V(sign*.06,-.96,.26),V(sign,.05,-.05)))
 for(let i=1;i<5;i++)for(let j=0;j<3;j++)b[B+'_Finger'+i+(j||'')].rotation.z=[.30,.46,.33][j]+.02*i
 const lift=s(.17,1.33,local)*.66+.34*s(1.9,2.96,local)-.47*s(4.1,5.9,local)
 const wrist=V(sign*(18.5-5.4*lift+.44*shift), (g?126:132)+14.4*lift+breath*.45, (g?24:29)+3*lift)
 const palm=wristFrame(V(-sign*.17,.17+.28*lift,1),V(-sign,-.08,.02))
 placeArm(P,S,wrist,V(sign*.53,-1,-.61),palm)
 const grip=radios[g],hand=b[S+'_Hand']
 for(let f=0;f<5;f++)for(let j=0;j<3;j++)b[S+'_Finger'+f+(j||'')].rotation.z=grip[2+3*f+j]
 b[S+'_Finger0'].rotation.y=grip[17];b[S+'_Finger0'].rotation.x=grip[18]
 handset.position.copy(hand.localToWorld(V(grip[0],grip[1],sign*.12)))
 const up=V(0,0,-sign),out=V(1,0,0)
 handset.quaternion.copy(rot(hand)).multiply(wristFrame(up.clone().cross(out),up))
 for(let i=0;i<2;i++) {let a=pos(b[i?'L_Foot':'R_Foot']);soles[i].position.set(a.x,.19,a.z+4)}
 return P
}
window.frame=(t,u,loc,name,j)=>{
 const g=+(loc==='tower'),local=g?t-(window.inspection?4:6):t
 const P=act(g,local),az=room(g),sign=g?-1:1
 const size=+name
 const dist=[127,202,426][size],height=[g?154.7:160,g?134:141,93][size]
 const span=window.inspection?30:[39,96,213][size]
 const eye=pos(P.b.LEye).lerp(pos(P.b.REye),.5)
 const center=V(0,height,0).add(V(sign*[8,8,3][size],0,0).applyAxisAngle(Y,az))
 if(window.inspection)center.set(-1.8*sign,g?158.7:165.2,g?2:7)
 const a=window.inspection?az:az+[-.045,.042,0][size]*sign+(u-.5)*.052
 const focus=V(Math.sin(a)*dist,height+[3,12,27][size],Math.cos(a)*dist)
 if(window.inspection)focus.set(Math.sin(a)*dist+center.x,center.y+2,Math.cos(a)*dist+center.z)
 point(...focus.toArray(),...center.toArray(),2*Math.atan(span/(2*dist))/d*(1-(window.inspection?0:.025*u)))
 fx.uniforms.focus.value=focus.distanceTo(eye)
 fx.uniforms.t.value=t
 r.setRenderTarget(buffer);r.render(world,cam);r.setRenderTarget(null);r.render(screen,quad)
 const inv=cam.quaternion.clone().invert()
 const lightState=[rim,key,darkFill].map(o=>[...o.position.toArray(),o.color.getHexString(),o.intensity])

 window.lastCheck={
   yaw:(window.inspection?new T.Euler().setFromQuaternion(rot(P.b.Head).multiply(P.faceRest.clone().invert()),"YXZ").y/d-a/d:null),role:g,uniform:lookBook.characters[g].shell,near:name,
   lamps:lightState,fill:[sky.color.getHexString(),sky.intensity],mount:lantern.getWorldPosition(V()).toArray(),lumens:practical.intensity,
   amber:rim.position.clone().sub(key.target.position).normalize().applyQuaternion(inv).toArray(),
   cool:darkFill.position.clone().sub(key.target.position).normalize().applyQuaternion(inv).toArray(),
   materials:[P.skin.material[0].uuid,P.skin.material[1].uuid,P.rig.uuid],
   model:pos(P.b.Head).toArray(),perspective:cam.fov
 }
 return r.domElement.toDataURL('image/jpeg',.966)
}
