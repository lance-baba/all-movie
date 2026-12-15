// Three.js owns time, the camera, object transforms, mesh selection and culling.
// The existing native WebGPU shaders continue to consume the same buffer formats.
import * as T from './three.module.min.js';
const v=()=>new T.Vector3(),clamp=T.MathUtils.clamp;
export function address(time){
 if(!Number.isFinite(time))throw RangeError('invalid time');
 const t=clamp(time,0,15), index=Math.min(2,Math.floor(t/5));
 // Do not normalize an exact source camera because of roundoff at a cut.
 const x=clamp((t-5*index)*12-.5,0,59),k=Math.round(x);
 return {index,name:['alps','dunes','reef'][index],time:t,frame:Math.abs(x-k)<1e-9?k:x};
}
function sample(a,b,f){
 if(f===0)return a;
 const data=new Uint16Array(a.length),p=new Int16Array(a.buffer,a.byteOffset,a.length);
 const r=new Int16Array(b.buffer,b.byteOffset,b.length);
 for(let k=0;k<data.length;k+=4){
  for(let i=k;i<k+3;i++)data[i]=Math.round(p[i]+(r[i]-p[i])*f);
  const i=k+3,s=a[i],t=b[i];
  const mix=(mask,shift)=>Math.round(((s>>shift)&mask)*(1-f)+((t>>shift)&mask)*f)<<shift;
  data[i]=mix(31,0)|mix(63,5)|mix(31,11);
 }
 return data;
}
export function direct({poses,step,ai,av,ti,cells,actorIndex}){
 const scene=new T.Scene(),camera=new T.PerspectiveCamera(60,540/960,.25,40000);
 camera.coordinateSystem=T.WebGPUCoordinateSystem;
 camera.matrixAutoUpdate=false;
 const subject=new T.Group();subject.name='traveller';scene.add(camera,subject);
 const frustum=new T.Frustum(),vp=new T.Matrix4(),origin=v(),eye=v(),f=v(),a=v(),b=v();
 const frames=Array.from({length:60},(_,i)=>new Uint16Array(poses,step*i+96,av*4));
 const states=new Float32Array(60*24);
 frames.forEach((_,i)=>states.set(new Float32Array(poses,step*i,24),24*i));
 const times=Float32Array.from(frames,(_,i)=>i);
 const track=new T.LinearInterpolant(times,states,24);
 const mat=new T.MeshBasicMaterial(),names=[];
 function mesh(name,parent=scene){
  const m=new T.Mesh(new T.BufferGeometry(),mat);
  m.name=name;parent.add(m);names.push(m);return m;
 }
 const human=mesh('flier',subject);
 human.geometry.setIndex(new T.BufferAttribute(actorIndex,1));
 if(actorIndex.length!==ai)throw Error('bad topology');
 human.geometry.setAttribute('packed',new T.Uint16BufferAttribute(frames[0],4));
 mesh('land');if(ti){mesh('trees');mesh('water')}mesh('sky');
 for(const tile of cells){
  const o=new T.Vector3(tile.x,tile.y,tile.z),s=new T.Vector3(tile.dx,tile.dy,tile.dz);
  tile.bounds=new T.Box3(o.clone().sub(s),o.clone().add(s)).expandByScalar(.1);
 }
 function seek(frame,{shift=0,yaw=0,rise=0,neutral=false,hideActor=false}={}){
  if(![frame,shift,yaw,rise].every(Number.isFinite))throw Error('camera inputs');
  frame=clamp(frame,0,59);
  const lower=Math.floor(frame),amount=frame-lower;
  const c=new Float32Array(track.evaluate(frame));
  eye.fromArray(c,0);f.fromArray(c,4);a.fromArray(c,8);b.fromArray(c,12);
  subject.position.fromArray(c,16);subject.visible=!hideActor;
  if(amount){f.normalize();a.crossVectors(f,b).normalize();b.crossVectors(a,f)}
  if(yaw){
   const q=new T.Quaternion().setFromAxisAngle(b,T.MathUtils.degToRad(clamp(yaw,-4,4)));
   eye.sub(subject.position).applyQuaternion(q).add(subject.position);a.applyQuaternion(q);f.applyQuaternion(q);
  }
  eye.addScaledVector(a,clamp(shift,-.75,.75)).addScaledVector(b,clamp(rise,-.4,.4));
  camera.matrix.makeBasis(a,b,f.clone().negate()).setPosition(eye);
  camera.matrixWorldNeedsUpdate=true;
  camera.fov=T.MathUtils.radToDeg(2*Math.atan(c[3]*960/1088));camera.updateProjectionMatrix();
  scene.updateMatrixWorld(true);
  frustum.setFromProjectionMatrix(vp.multiplyMatrices(camera.projectionMatrix,camera.matrixWorldInverse),T.WebGPUCoordinateSystem);
  const m=camera.matrixWorld;
  origin.setFromMatrixPosition(m).toArray(c,0);
  f.setFromMatrixColumn(m,2).negate().toArray(c,4);
  a.setFromMatrixColumn(m,0).toArray(c,8);b.setFromMatrixColumn(m,1).toArray(c,12);
  origin.setFromMatrixPosition(subject.matrixWorld).toArray(c,16);
  if(neutral)c[23]*=-1;
  const packed=human.geometry.getAttribute('packed');
  packed.array=sample(frames[lower],frames[Math.min(59,lower+1)],amount);
  packed.needsUpdate=true;
  return {c,vertices:packed.array};
 }
 function terrain(pass){
  let start=-1,end=-1;
  for(const tile of cells){
   if(!frustum.intersectsBox(tile.bounds))continue;
   if(end!==tile.first){
    if(start>=0)pass.drawIndexed(end-start,1,start);
    start=tile.first;
   }
   end=tile.end;
  }
  if(start>=0)pass.drawIndexed(end-start,1,start);
 }
 return {seek,terrain,render(jobs){scene.traverseVisible(obj=>{if(obj.isMesh)jobs[obj.name](obj)})},
  dispose(){for(const m of names)m.geometry.dispose();scene.clear();mat.dispose()}};
}
