// Each performer keeps its bind translations. A captured stop supplies a
// relaxed base and the orientations of the boots in their own stance.
function standing(P,g){
 pose(P,[[g?'stand':'stop',g?0:2]])
 P.b[''].position.set(0,g?91.94:89.52,0)
}
for(const [g,p] of people.entries()){
 standing(p,g)
 p.feet=['R','L'].map((side,i)=>{
  const foot=p.b[side+'_Foot'],c=pos(foot)
  return {side,rotation:rot(foot),anchor:c.setY(c.y+(g?[-.292,.181]:[-.532,-.199])[i]).setX((i?1:-1)*(g?10.6:12))}
 })
}
function support(P,g,t,shift,surge,shot){
 const b=P.b,root=b[''],sign=g?1:-1
 const shiftToDesk=pulse(t,102,106,130,136)+pulse(t,176,181,192,198)
 root.position.x+=shift*1.15+sign*(.66+shiftToDesk)
 root.position.y-=1.45+.25*surge+.42*shiftToDesk
 root.position.z+=1.8+surge*.47
 if(shot===7)root.position.y+=1.54-.24*s(27.6,29.7,t)
 const pivot=sign*4+1.27*shift
 turn(b.Pelvis,Y,pivot)
 for(let {side,anchor,rotation} of P.feet){
  ik(P,side,true,anchor,V((side==='R'?-.18:.18)+pivot*d,0,1),1,rotation)
 }
}
// Construct a wrist basis from the metacarpal and palm normal, then unwind
// most of its axial rotation through the forearm, preserving reach.
function wristFrame(forward,palm){
 const i=forward.normalize(),k=i.clone().cross(palm).normalize(),j=k.clone().cross(i)
 return Q().setFromRotationMatrix(new T.Matrix4().makeBasis(i,j,k))
}
function placeArm(P,side,target,pole,hand){
 const b=P.b,f=b[side+'_Forearm'],h=b[side+'_Hand']
 ik(P,side,false,target,pole,1,hand)
 const axis=pos(h).sub(pos(f)).normalize()
 const frame=Q().setFromUnitVectors(X.clone().applyQuaternion(hand),axis).multiply(hand)
 setRot(f,rot(f).slerp(frame,.83))
 setRot(h,hand)
}
function arms(P,g,j,t,u,stress,breath){
 const b=P.b,near=g?'L':'R',reaching=j===37
 const easy=pulse(t,90,92,97,99)+pulse(t,144,149,153,157)
 const settle=pulse(t,177,181,204,205)
 for(const side of ['R','L']){
   const sign=side==='R'?-1:1,anchor=side===near
   const n=name=>b[side+'_'+name]
   const clav=n('Clavicle')
   // Protract the loaded shoulder. The free shoulder descends independently.
   turn(clav,Y,-sign*((anchor?22:5)+2.3*stress+breath+(reaching&&anchor?11:0)))
   turn(clav,Z,sign*((anchor?1:-4)+1.7*breath+(reaching&&anchor?12:0)))
   let hand,target,pole
   if(anchor&&!reaching){
     target=V(sign*(g?26:30),109.62+(g?1.47:2.15),26.8)
     pole=V(sign*.65,-1,-.34)
     hand=wristFrame(V(-sign*.22,-.041,1),V(.09*sign,-1,0))
   }else if(anchor){
     const aim=s(0,.67,u)
     target=V(29-2*aim,129+15*aim+breath*.54,33+aim*2)
     pole=V(.78,-1,-.32)
     const axis=V(1,-.22+.35*aim,.18).normalize()
     const across=V(-.14,.38+aim*.31,.86)
     across.addScaledVector(axis,-axis.dot(across)).normalize()
     hand=wristFrame(across,across.clone().cross(axis))
   }else{
     const a=pos(n('UpperArm')),length=n('Forearm').position.length()+n('Hand').position.length()
     const z=Math.min(4.5+2*breath+2.82*easy,14-a.z)
     const x=sign*(7+1.7*breath+1.6*settle)
     const down=Math.sqrt((length-1.35-1.65*easy-1.3*stress)**2-x*x-z*z)
     target=a.add(V(x,-down,z))
     pole=V(.64*sign,-.1,-1)
     hand=wristFrame(V(-sign*.06,-.96,.25+.11*easy),V(-sign,.05,-.05))
   }
   placeArm(P,side,target,pole,hand)
   for(let i=1;i<=4;i++)for(let q=0;q<=2;q++){
     const joint=n('Finger'+i+(q||''))
     const curve=anchor?(reaching?[.74,1.05,.82]:[.04,.082,.092]):[.31,.47,.39]
     joint.rotation.z=curve[q]+(i-2)*.018+(anchor?0:.06*stress)
   }
 }
}
