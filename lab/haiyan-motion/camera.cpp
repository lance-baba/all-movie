// One continuous rig, 24 fps. World Y is up. Motion starts on the approved pose.
float seconds, theta;
Frame shipPose;
size_t endHull, rampStart,rampEnd;
V pivot(0,-.06,.573);
float opening(float t){
 float u=sat((t-.116f)/2.205f);
 float settle=max(0.f,t-2.321f);
 return .47f-.448f*smooth(u)-.009f*sinf(34*settle)*expf(-10*settle);
}
void clockPose(float t){
 seconds=t;theta=opening(t);
 float pitch=.0041f*sinf(2.86*t)+.0017f*sinf(4.7*t);
 float roll=.0082f*sinf(2.19*t)-.002f*sinf(4.822*t);
 float lift=.073f*sinf(2.52*t)+.024f*sinf(4.07*t);
 V u(cosf(roll),sinf(roll),0),h(-sinf(roll),cosf(roll),0);
 V v=h*cosf(pitch)+Z*sinf(pitch),w=Z*cosf(pitch)-h*sinf(pitch);
 shipPose={Y*lift+(w-Z)*14.2f,u,v,w};
}
V unship(V p){
 V a=p-shipPose.o;
 return V(a.dot(shipPose.x),a.dot(shipPose.y),a.dot(shipPose.z));
}
V paintSpace(V p,unsigned face){
 if(face>=endHull)return p;
 V v=unship(p);
 if(face>=rampStart&&face<rampEnd){
  V r=v-pivot;float a=.47f-theta;
  return pivot+V(r.x,r.y*cosf(a)+r.z*sinf(a),r.z*cosf(a)-r.y*sinf(a));
 }
 return v;
}
void tracking(){
 Pose a=rig[0];
 float u=seconds*24/71;
 float move=.63f*u+.37f*smooth(u);
 eye=a.centre+V(-3.14,.176,-.882)*move;
 target=a.focus+V(-.14,.108,.296)*move;
 fov=a.angle;aperture=a.iris;exposure=a.ev;
}
void sway(){
 // Rotate rigid meshes together with their emitting surfaces, decals and normals.
 if(!seconds)return;
 for(int i=0;i<3;i++)for(auto &f:sets[i].tri)
  f={shipPose.pt(f.a),shipPose.pt(f.b),shipPose.pt(f.c)};
 for(auto &r:smoothFaces)for(auto &n:r)n=shipPose.vec(n);
 for(auto &l:lamps){l.p=shipPose.pt(l.p);l.axis=shipPose.vec(l.axis);}
}
M signalGlass(int upper){
 if(seconds<2.40f)return upper?alarmRed:seal;
 if(seconds<2.49f||upper)return seal;
 return M(V(.07,12,4.2),LIGHT);
}
