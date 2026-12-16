// Garment in local body space. Shoulders lead the folds, free edges follow later.
namespace chiffon {
float reach(float t,int j){
 return ease(19.42,20.56,t)*(1-ease(22.08+.058*j,23.74+.058*j,t));}
float gust(float t){return sin(6.2*t)+.48*sin(10.1*t+.7)+.23*sin(15.7*t);}
void arm(V p,V e,V h,int j,M dye){
 V a=(e-p).unit(),b=(h-e).unit();
 float air=ease(16.7,17.56,T),lift=reach(T,j);
#ifdef LOOM
 auto& m=loom::sleeves[j>0];if(m.x.empty())m.init(32,24,true);
 for(int row=0;row<=m.rows;row++)for(int i=0;i<m.cols;i++){
 float v=float(row)/m.rows,u=TAU*i/m.cols;
 float bend=ease(.31,.69,v);
 V axis=mix(a,b,bend).unit();
 V back=(Z-axis*axis.z).unit(),up=back.cross(axis)*j;
 V c=mix(p+(e-p)*(2*v),e+(h-e)*(1.94*(v-.5)),bend);
 float hang=.5-.5*sin(u),bell=ease(.025,1,v);
 float fall=.54*bell*hang*hang;
 float flute=bell*(.028*sin(6*u+1.1*v)+.013*sin(11*u-2*v));
 float r=.072+.032*bell+.006*sin(6*u+3*v);
 int k=m.id(i,row);
 m.rest[k]=V(v*.576+flute+.034*bell*sin(4*u),r*sin(u)-fall,r*cos(u)+.027*bell*sin(8*u));
 m.goal[k]=c+(back*cos(u)+up*sin(u))*r+V(.02*j,-.91,.414)*fall+axis*flute;
#ifdef RIDGE
 // Spread the wrist attachment over a band instead of a rigid pin line.
 m.inv[k]=row<2?0:1;
#else
 m.inv[k]=(row<2||(sin(u)>.925f&&row>17))?0:1;
#endif
 }
 m.evolve(j,p,e,h);
 silkGrid(96,80,true,[&](float x,float s){
 if(s>=.1)return m.surface(x,(s-.1f)/.9f);
 float f=1-10*s;
 return p+V(-.093*j,-.006,-.013*j)*f+(m.surface(x,0)-p)*sqrtf(sat(1-f*f));},
 [&](float x,float s){return loom::dye(x,s,1-s,dye);});

#else
 // A continuous cap to cuff surface. Soft bend around the elbow.
 silkGrid(80,90,true,[&](float x,float s){
 float u=x*TAU,v=(s-.17f)/.83f,cap=sat(-v/.205f);
 float bend=ease(.305,.695,v);
 V axis=mix(a,b,bend).unit();
 V back=(Z-axis*axis.z).unit(),up=back.cross(axis)*j;
 V c=mix(p+(e-p)*(2*v),e+(h-e)*(1.92*(v-.5)),bend);
 if(v<0)c=p+V(-j*.098,.012,-.015*j)*cap;
 float loose=ease(.08,.9,v),t=T-.33*loose;
 float wave=gust(t+.07*j),hang=sat(.5-.5*sin(u));
 float load=.5+.5*reach(t,j);
 float fall=(.052+air*(.09+load*.12)+.033*wave)*loose;
 float pleat=sin(7*u+2.3*v+.9*wave)+.52*sin(13*u-4*v+.55*wave);
 float radius=.069-.011*ease(.04,.42,v)+loose*(.024+.012*air)
 +(.0028+.006*loose)*pleat+.009*sin(38*v+3*cos(u))*pulse(.5,.16,v);
 radius*=sqrtf(sat(1-cap*cap*cap));
 V ring=back*cos(u)+up*sin(u);
 float scallop=.009*sin(4*u+wave)+.005*sin(8*u-2*wave);
 float lag=fall*hang*hang;
 return c+ring*radius+V(.035*j,-1,.35+.37*air+.21*wave)*lag+
 back*(lag*.13*pleat)+axis*(scallop*loose*loose-.022*hang*loose)
 +Y*(lift*.004*pulse(.02,.27,v));},
 [&](float,float s){return s>.985?M(0xd5af75,33):s>.94?M(0x243344,33):
 s>.928?M(0xa48354,33):s>.90?dye.scale(1.48):dye;});
#endif
}
struct Wrap {
 V waist,sh;float sway;
 V operator()(float a,float v)const{
 float x=cos(a),z=sin(a),side=x<0?-1:1;
 float t=T-.18*(1-v),lift=reach(t,side),breathe=sin(2.36*t-.7);
 float bias=x*side,front=ease(.07,-.68,z);
 float shoulder=ease(.54,.96,v)*bias;
 float r=.145+.049*ease(.01,.74,v)-.085*ease(.85,1.035,v);
 float air=gust(t)*.0038;
 // Diagonal tension from the raised arm toward the opposite hip.
 float q=v-.34*bias-.058*sin(a*3+v*4)-.092*lift+.018*gust(t);
 float pull=(.007*sin(32*q)+.003*sin(58*q+.6))*pulse(.41,.205,q)*bias;
 float gather=(.009*sin(16*a+v*5)+.005*sin(27*a-6*v))*pulse(.30,.22,v);
 float folds=pull+gather+(.004+air*.5)*sin(10*a+5*v+air*120)*(1-v);
 float lap=v+.43*x-.063*x*x+.022*lift;
 float fold=.013*pulse(.5,.042,lap)-.009*pulse(.445,.033,lap)
 +.009*pulse(.39,.052,lap)+.006*pulse(.29,.028,lap);
 float inner=v+.32*x+.021*gust(t)+.036*x*x;
 fold+=.016*pulse(.78,.043,inner)-.005*pulse(.72,.028,inner)+.011*pulse(.88,.045,inner);
 float depth=.11+.035*sin(v*PI)+.008*breathe*v+front*(fold+.01*lift*bias+air);
 return mix(waist,sh,v)+V((r+folds)*x,.04*v-.05*powf(bias,4)*v*v+
 shoulder*(.022*lift+.006*gust(t)),(depth+folds)*z-sway*v*x);
 }
};
void jacket(Wrap coat,M cloth){
 weave(144,96,coat,[&](float,float){return cloth;});
 // Wide double lapels with a pale inner facing and a narrow woven edge.
 for(int j:{1,-1}){
 silkGrid(22,88,false,[&](float k,float v){
 float t=v*(j==1?.445:1.);
 float a=1.5*PI+j*(.59-1.39*t+.025*sin(PI*t)+.24*(k-.5));
 float y=.994-.893*t+.046*(.5-k);
 float crown=.007+.003*cos(PI*(k-.48))+.002*sin(4*PI*k)+.003*sin(13*t)*sin(PI*k);
 return coat(a,y)+disk(a)*(crown+(j<0?.010:0));},
 [&](float k,float){return k<.14?M(0xb1aa96,33):k<.23?M(0xb28a57,33):
 k>.955?M(0x917049,33):M(0x253749,33);});
 }
}
}
