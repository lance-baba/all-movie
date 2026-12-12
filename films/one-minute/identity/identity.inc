// Geometry fitting occurs before expressions, skinning, illumination and camera projection.
const castSheet=await new T.TextureLoader().loadAsync('assets/frontal.png')
castSheet.colorSpace=T.SRGBColorSpace; castSheet.anisotropy=8
for(const [g,P] of people.entries()){
 const geo=P.skin.geometry, a=geo.attributes.position
 const fit=new Float32Array(await (await fetch('assets/fit'+g+'.bin')).arrayBuffer())
 if(fit.length!==a.count*6 || !geo.morphTargetsRelative)throw Error('Character topology mismatch')
 const dn=new Float32Array(await (await fetch('assets/dn'+g+'.bin')).arrayBuffer())
 const normals=geo.attributes.normal
 if(dn.length!==a.count*3)throw Error('Missing normal corrections')
 const surface=new Float32Array(a.count*3)
 for(let i=0;i<a.count;i++){
  const p=6*i,j=3*i
  const n=V().fromBufferAttribute(normals,i).add(V(dn[j],-dn[j+2],dn[j+1])).normalize()
  normals.setXYZ(i,...n.toArray())
  a.setXYZ(i,a.getX(i)+fit[p],a.getY(i)-fit[p+2],a.getZ(i)+fit[p+1])
  surface.set(fit.subarray(p+3,p+6),3*i)
 }
 a.needsUpdate=true
 geo.setAttribute('faceUV',new T.BufferAttribute(surface,3))
}
