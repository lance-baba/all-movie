struct Rig{
 V o,f,a,b;float h;
 Rig(V location,V aim,float fov):o(location),f((aim-o).unit()),a(f.cross(Y).unit()),b(a.cross(f)),h(tanf(fov*PI/360)){}
};
Rig camera(int t){
 float u=(t-60)/120.f;
 V delta=scene==0?V(3.65f,.33f,1.5f):scene==1?V(.45f,-.28f,-3.3f):V(2.36f,.08f,-.77f);
 float track=scene==0?.38f:scene==1?.2f:.27f;
 return Rig(eye+delta*u,target+delta*(u*track),fov);
}
struct Pixel{unsigned char r,g,b,k;float depth;};
