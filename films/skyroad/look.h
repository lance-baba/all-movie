#ifdef JADE_PROFILE
bool refineProfile=true;
#endif
// Single subject, head-local coordinates. Positive yaw looks toward +X.
struct Look {float yaw,pitch,aim,up,blink;};
bool screenTest=false;
Look focus(float t){
 float b=0;
 for(float c:{1.19f,4.97f,9.81f,15.42f,20.6f,24.8f})
 b=max(b,ease(c-.079,c,t)*ease(c+.156,c+.015,t));
 auto shift=[&](float delay,float width) ->float {
 if(screenTest)return .62*ease(.43+delay,.43+delay+width,t)-.86*ease(1.62+delay,1.62+delay+width,t);
 if(scene==0)return .27*ease(16.9+delay,16.9+delay+width,t)*ease(19.75+delay+width,19.75+delay,t);
 if(scene==3)return -.24*ease(5.12+delay,5.12+delay+width,t)*ease(7.3+delay+width,7.3+delay,t);
 return 0.f;};
 float h=shift(.108,.42),a=shift(0,.09);
 float up=screenTest?.11*ease(.42,.54,t)-.18*ease(1.61,1.71,t):scene==0?-.31*pulse(18.65,1.06,t):scene==3?-.28*pulse(6.61,1.05,t):0.f;
 return {h*.82f,up*.47f,a,up,b};}
Frame cranial;
V localHead(V p){V u=p-cranial.o;return V(u.dot(cranial.x),u.dot(cranial.y),u.dot(cranial.z));}
V aimPoint(Look g){return V(sin(g.aim-g.yaw),sin(g.up-g.pitch),-cos(g.aim-g.yaw))*1.85;}
V irisDir(Look g,float sign){return (aimPoint(g)-V(.03*sign,0,-.078)).unit();}
