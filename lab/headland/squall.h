// Secondary particles are projected from world positions at shutter time.
// They share the depth buffer with the stonework and moving water.
void seaSpray(vector<V>& frame,vector<float>& depth,int W,Rig c,float time){
 if(flags&8192||squall<.001f)return;
 int H=W/2;unsigned old=seed;seed=517016;
 auto drop=[&](V p,float physicalWidth,float weight,V tint){
  V u=p-c.origin;
  float z=u.dot(c.f);if(z<.5)return;
  float f=H/(c.h*z),x=W*.5f+u.dot(c.r)*f,y=H*.5f-u.dot(c.b)*f;
  float width=max(.71f,physicalWidth*f);
  if(x< -width||x>W+width||y< -width||y>H+width)return;
  for(int j=max(0,int(y-width));j<min(H,int(y+width+1));j++)
  for(int i=max(0,int(x-width));i<min(W,int(x+width+1));i++){
   int k=j*W+i;if(depth[k]+.012f<z)continue;
   float f=sat(1-(sq(i+.5f-x)+sq(j+.5f-y))/sq(width));
   frame[k]=mix(frame[k],tint,sat(weight*sq(f)));
  }
 };
 V tint=V(.321,.508,.617)*(.88f+.57f*solarShare+flash);
 // Bursts where the swell breaks against the island and the outer pier.
 for(int j=0;j<66;j++){
  float a=R(-.61,1.351);
  V base=j<38?V(10.62*cosf(a),0,11.14*sinf(a)):V(4.751,0,R(4,41));
  float strength=R(.4,1.44);
  float start=R(0,2.78);
  float age=fmodf(((flags&128)?0:time)+start,2.78f);
  float h=swell(base);
  for(int k=0;k<598;k++){
   float t=age-R(0,.247);
   float v=R(2.08,7.55)*strength;
   V launch=base+V(R(-.41,.78),.174+.35*h,R(-1.46,1.46));
   V velocity(R(-2.8,1.4),v,R(-2.93,2.54));
   V p=launch+velocity*t-V(2.8,4.905,0)*(t*t);
   bool foam=k%11==0;
   float size=foam?R(.129,.53):R(.006,.029);
   float w=(foam?.051f:.204f)*R(.47,1);
   if(t<0||p.y<.12||t>1.26f)continue;
   drop(p,size,w*squall*remap(.08,.57,p.y)*remap(1.264,.237,t),tint);
  }
 }
 // Wind tears a thin mist off crests. Keep phase tied to swell(), even for
 // controls which hold the sea still.
 float tSea=(flags&128)?0:time;
 for(int i=0;i<29412;i++){
  float x=R(4,45),z=R(-21,42),phase=R();
  float age=fmodf(phase+tSea*1.29f,1.f);
  // Seed spray according to the slope and height at the instant the wave
  // broke. Drifting particles leave the crest instead of tracking it.
  float born=tSea-age/1.29f;
  float h=swellAt(V(x,0,z),born);
  if(h<.29f)continue;
  float energy=squall*remap(.29f,.71f,h)*remap(1,.08,age);
  V plume=V(x-1.74*age*age,h+.53*age*(1-age),z+.116*age);
  // Per-source hash keeps the rest of the surface stable at birth and death.
  for(int j=0;j<9;j++){
   float lift=hash2(i,j+12),w=hash2(i,j);
   V q=plume+V(-age*w*.72,lift*age*.32+.024,(w-.5f)*.38f);
   float radius=.026f+.098f*age+.061f*lift;
   drop(q,radius,energy*(.037f+.04f*w)*remap(0,.18f,age),tint);
  }
 }
 seed=old;
}
// A discharge at sea. Two strokes reuse the conducting channel. The shutter
// integrates only the short, bright part, diffuse sky illumination lasts longer.
void discharge(vector<V>& frame,vector<float>& depth,int W,Rig c,float time){
 float peak=pulse(time,4.477,.164f)+.36f*pulse(time,4.77,.13f);
 if(flags&16384||peak<.001f)return;
 unsigned old=seed;seed=41995;
 int H=W/2;
 auto knot=[&](V p){
  V v=p-c.origin;float z=v.dot(c.f);
  return V(W*.5f+v.dot(c.r)*H/(c.h*z),H*.5f-v.dot(c.b)*H/(c.h*z),z);
 };
 auto line=[&](V a,V b,float strength){
  V A=knot(a),B=knot(b);
  if(min(A.z,B.z)<1)return;
  int n=max(1,int(1.1f*sqrtf(sq(B.x-A.x)+sq(B.y-A.y))));
  for(int i=0;i<n;i++){
   float u=i/float(n);V p=mix(A,B,u);
   float e=peak*strength*remap(131,72,mix(a.y,b.y,u))*remap(1,37,mix(a.y,b.y,u));
   for(int j=-4;j<=4;j++)for(int k=-4;k<=4;k++){
    int x=int(p.x)+k,y=int(p.y)+j;if(x<0||y<0||x>=W||y>=H)continue;
    int h=y*W+x;if(depth[h]<p.z)continue;
    float l=sq(x+.5f-p.x)+sq(y+.5f-p.y);
    float light=1.58f*expf(-1.916f*l)+.084f*expf(-.17f*l);
    frame[h]=frame[h]+V(.676,.826,1.11)*(light*e);
   }
  }
 };
 auto arc=[&](auto &rec,V a,V b,int n,float gain)->void{
  if(n==0){line(a,b,gain);return;}
  float len=(a-b).len();
  V mid=(a+b)*.5f+V(R(-.24,.24),R(-.095,.095),R(-.16,.16))*len;
  rec(rec,a,mid,n-1,gain);
  if(n>=4&&n<8&&gain>.36f&&R()<.38f)
   rec(rec,mid,mid+V(R(-.72,.72),R(-.61,-.28),R(-.67,.33))*len,n-1,.077f);
  rec(rec,mid,b,n-1,gain);
 };
 arc(arc,V(127,158,-178),V(126,0,-182),8,.81f);
 seed=old;
}
