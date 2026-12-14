// Rain traverses the lens in world units. Independent particle seeds prevent
// one drop exiting the frame from resetting every later trajectory.
void showers(vector<V>& frame,const vector<float>& depths,int w,int h,V f,V a,V b,float scale){
 if(flags&128)return;
 for(int i=0;i<135000;i++){
  seed=384492u^(i+1)*7621187u;R();R();
  float x=R(-17,10), y=R(0,13), z=R(-16,5);
  float speed=R(.88,1.14),wind=R(1.67,2.22);
  V v(wind,-7.7*speed,.36);
  V p=rig[0].centre+V(x,y-2.3,z)+v*seconds;
  p.y-=13*floorf((p.y+1.9f)/13);
  V q=p-eye;float range=q.dot(f);
  if(range<1.14||range>17)continue;
  auto coord=[&](V r){float k=h/(scale*f.dot(r));return V(h+r.dot(a)*k,.5*h-r.dot(b)*k,0);};
  V u=coord(q);
  if(u.x<0||u.x>=w||u.y<0||u.y>=h||blocked(p,Y,12))continue;
  V tip=coord(q+v*R(.009,.021));int n=1+int((tip-u).len());
  float strength=R(.002,.0142)*min(1.f,8/range)*remap(1.14,2.52,range);
  for(int j=0;j<n;j++){
   V at=mix(u,tip,(j+.5f)/n);
   int xx=floorf(at.x),yy=floorf(at.y);
   if(xx<0||yy<0||xx+1>=w||yy+1>=h)continue;
   int k=yy*w+xx;if(depths[k]<q.len())continue;
   float dx=at.x-xx,dy=at.y-yy;
   V c=V(.54,.76,1)*(strength*sinf(PI*(j+.5f)/n));
   frame[k]=frame[k]+c*(1-dx)*(1-dy);frame[k+1]=frame[k+1]+c*dx*(1-dy);
   frame[k+w]=frame[k+w]+c*(1-dx)*dy;frame[k+w+1]=frame[k+w+1]+c*dx*dy;
  }
 }
}
