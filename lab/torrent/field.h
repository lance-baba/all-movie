namespace aqua {
const FastNoiseLite simplex=[](){FastNoiseLite s(407);s.SetFrequency(1);s.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2S);return s;}();
inline float noise(float x,float y,float z){return simplex.GetNoise(x,y,z);}
inline float noise(V v){return noise(v.x,v.y,v.z);}
inline float fractal(V v,int n=4){
 float a=.62f,s=0;
 while(n--){s+=a*noise(v);a*=.54f;v=V(v.z+v.x*1.69,v.y*2.027+1.4,v.z*1.69-v.x);}
 return s;
}
struct Node {V p,attr,normal;};
vector<Node> nodes;
bool valley=false,baseline=false;
const float pool=64;
struct Boulder {float x,z,r;};
const Boulder rocks[]={{-2.3,2.1,1.13},{2.55,.3,1.4},{.33,4.92,.94},{-3.46,6.2,1.39},{2.8,8.45,1.04},{-1.36,10.25,.76},{.89,14.7,1.27},{-1.19,-1.23,.6},{-1,6.9,.32},{2.21,5.6,.41}};
float bed(float z){return pool-.092*max(z,0.f)-.27*ease(2,3,z)-.34*ease(6,7,z)-.19*ease(8,9,z);}
float spray(V p){
 float x=p.x,y=p.y-pool,z=p.z+4.3;
 float foot=expf(-.041*x*x-.092*z*z-.14*y*y);
 float trail=expf(-.045*(x-2)*(x-2)-.034*(z-1)*(z-1)-.036*y*y);
 float arch=expf(-.055*x*x-.41*(z+.18*y)*(z+.18*y));
 return (1.3*foot+.108*trail+.043*arch)*sat(.58+fractal(p*.42+V(.27,-.67,.3)*T,3));
}
}
