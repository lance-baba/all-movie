// Exposure of short falling paths, projected from metres using the live rig.
// Reject samples behind the nearest surface or under shelter.
void showers(vector<V>& frame,const vector<float>& depths,int w,int h,V f,V a,V b,float scale){
 if(flags&128)return;
 seed=384492;
 for(int i=0;i<128000;i++){
  float t=shutterTime;
  V p(eye.x+R(-9,9),R(.12,11),eye.z+R(-15,6));
  p=p+V(.81,-7.2,.26)*t;
  if(p.y<0)p.y+=8;
  float z=(p-eye).dot(f);if(z<1.14)continue;
  auto coord=[&](V p){V q=p-eye;float k=h/(scale*f.dot(q));return V(h+q.dot(a)*k,.5*h-q.dot(b)*k,q.dot(f));};
  V u=coord(p);
  if(u.x<0||u.x>=w||u.y<0||u.y>=h||blocked(p,Y,12))continue;
  V v=coord(p+V(2.1,-7,.27)*R(.006,.021));
  int n=1+int((v-u).len());
  float brightness=R(.002,.0127)*min(1.f,8/z);
  V tint(.54,.76,1);
  for(auto &l:lamps){
   V d=l.p-p;
   if(d.len()<3.6)tint=tint+l.color*(.44/(1+d.dot(d)));
  }
  for(int j=0;j<n;j++){
   V q=mix(u,v,(j+.5f)/n);
   int x=q.x,y=q.y;
   if(x<0||y<0||x>=w-1||y>=h-1)continue;
   int k=y*w+x;
   if(depths[k]+.001<(p-eye).len())continue;
   V amount=tint*(brightness*sin(PI*(j+.5f)/n));
   frame[k]=frame[k]+amount*(x+1-q.x);
   frame[k+1]=frame[k+1]+amount*(q.x-x);
  }
 }
}
