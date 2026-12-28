// Sample the actor's route at each heel strike. The shoe stays in world
// coordinates through stance; only the passing foot travels with the pelvis.
struct Step {V pos;float yaw,pitch;};
Step plant(Actor a,int id,int side,float offset){
 float stride=cue("WideK")?(92.5f-88.61f)/6:.546f;
 if(shot.loc=='L'&&!dance())stride=t<150?(97.59f-93.24f)/8:(157.68f-155.06f)/5;
 if(shot.loc=='D'&&t>283)stride=(288.2f-284.6f+.04f*id)/6;
 float before=t;t+=offset*stride;
 // A reaction during dialogue moves the chest, never a planted sole.
 float edit=now;
 now=-30.f;
 block(id);Actor key=actors[id];t=before;now=edit;actors[id]=a;
 float yaw=key.turn+side*.085f;
 auto p=key.p+turn(key.turn+PI*.5)*(.112*side);
 p.y=.085;
 return {p,yaw,0};
}
Step shoe(Actor a,int id,int side){
 V right=turn(a.turn+PI*.5),front=turn(a.turn);
 V p=a.p+right*(side*.116)+front*.014;
 p.y=.085;
 Step ret{p,a.turn+.086f*side,0};
 if(a.gait>.001){
    float b=a.phase/PI+.5+(side<0?1:0),q=b-2*floorf(b/2);
    float v=sat(q-1),weight=smooth(v);
    Step l=plant(a,id,side,.5-q),r=plant(a,id,side,2.5-q);
    float lift=sin(PI*v);
    V arc=mix(l.pos,r.pos,weight)+Y*(.071*lift*lift)+right*(side*.016*lift);
    ret.pos=mix(p,arc,a.gait);ret.yaw=mix(ret.yaw,mix(l.yaw,r.yaw,weight),a.gait);
    ret.pitch=a.gait*lift*lift*(.26*cos(PI*v)+.054);
 }
 if(lounge&&!id&&shot.loc!='D'&&!dance()){
    float planted=night?1:hold(102.7,104,155,155.32);
    ret.pos=mix(ret.pos,V(-.488+side*.146,.085,-.712+.042*side),planted);
    ret.yaw=mix(ret.yaw,.114f*side,planted);
 }
 if(dance()){
    float b=musicBeat(id);
    float lift=sat(-side*sin(b)),k=lift*lift;
    ret.pos={.71*(id?1:-1)+side*(.117+.082*k),.085+.092*k,1.102+.164*k};
    ret.yaw=side*(.19+.28*k);ret.pitch=.36*k;
 }
 return ret;
}
void legPair(int id,Actor a,float h,M pants){
 V right=turn(a.turn+PI*.5),front=turn(a.turn);
 for(int j:{-1,1}){
   Step q=shoe(a,id,j);
   V hip=a.p+right*(.088*j)+Y*(.884*h),foot=q.pos;
   V n=(foot-hip).unit(),axis=turn(q.yaw)+right*(.043*j);
   V pole=(axis-n*axis.dot(n)).unit();
   float L=.404*h,d=(foot-hip).len();
   V knee=(hip+foot)*.5+pole*sqrtf(max(.00051f,L*L-.25f*d*d));
   form({hip+Y*.057,hip,mix(hip,knee,.51),mix(hip,knee,.89),knee,mix(knee,foot,.13),mix(knee,foot,.46),foot},
     {.101,.103,.088,.073,.075,.071,.067,.053},pants,right,.95,22,26,.003);
   auto save=pose(foot,q.yaw,q.pitch);
   oval(V(0,-.025,.038),V(.069,.054,.134),id?M(0xf3dcba):M(0x212a3a),28);
   oval(V(0,-.069,.044),V(.07,.017,.141),M(0xf3e5d5),28);
   form({V(-.062,-.042,.055),V(-.042,-.005,.062),V(0,.017,.064),V(.042,-.005,.062),V(.062,-.042,.055)},
    {.016,.015,.014,.015,.016},id?M(0xe69860):blue,Z,.61,12,18);
   F=save;
 }
}
void tutu(int id){
 float b=musicBeat(id);
 for(int k=0;k<3;k++){
  grid([&](float u,float v){
   float a=TAU*u,s=sin(a*17+1.6*k+.3*cos(b)),r=.184+v*(.196-.022*k+.022*s);
   float y=.977-.133*powf(v,.66f)-.034*k+v*(.019*s+.023*cos(3*a+b*2)+.018*sin(a+2*b));
   return V(r*cos(a),y,.825*r*sin(a));
  },M(k==0?0xfff9ec:k==1?0xe6efff:0xfdf2f1,SATIN),146,13);
 }
 oval({0,.976,0},{.177,.046,.132},id?cream:ivory,36);
 for(int i:{-1,1})oval({.035*i,.974,.132},{.038,.026,.018},id?cinnamon:blue,24);
}
