int colors[]={0xff3942,0xffae16,0x2ccfc4,0xffddd2,0xef6091};
void balloon(V p,float r,int k){
 oval(p,{r,1.07*r,r},M(colors[k%5],SATIN),36);
 for(int j=0;j<2;j++){
 auto f=pose(p,-.52+.19*j,-.48,0);
 oval(Z*(1.011*r),{r*(j?.038:.078),r*(j?.085:.165),.019*r},M(0xffede2,LIGHT),14);F=f;
 }
}
void party(){
 for(int s:{-1,1}){
 pipe({s*.69,.01,0},{s*.69,1.24,0},.02,brass);
 }
 for(int j=0;j<22;j++){
 float a=PI*j/22,b=PI*(j+1)/22;
 pipe({.69*cos(a),1.24+.69*sin(a),0},{.69*cos(b),1.24+.69*sin(b),0},.021,brass);
 }
 for(int i=0;i<28;i++){
 float a=(i-6)*PI/15;
 V p=i<6?V(.69,.16+.18*i,0):i>21?V(-.69,1.24-.18*(i-21),0):V(.69*cos(a),1.24+.69*sin(a),0);
 for(int j:{-1,1})balloon(p+V(.107*cos(a)*j,.107*sin(a)*j,.05*j*(i%2?1:-1)),.116,(i*3+j+5)%5);
 balloon(p+Z*.157,.079,i+2);
 }
 for(int i=-5;i<=4;i++){
 V p={.135*i,1.29+.008*i*i,.015},b={.135*(i+1),1.29+.008*(i+1)*(i+1),.015};
 pipe(p,b,.006,brass);tri(p,b,(p+b)*.5-Y*.154,colors[i+5<5?i+5:i]);
 }
 box({0,.44,0},{.83,.085,.57},oak);
 for(int s:{-1,1})box({s*.34,.22,0},{.08,.44,.38},walnut);
 for(int i=0;i<2;i++){
 pipe(Y*(.48+i*.159),Y*(.64+i*.159),.235-i*.075,ivory,48);
 pipe(Y*(.5+i*.159),Y*(.54+i*.159),.236-i*.075,colors[4],48);
 for(int j=0;j<13;j++)oval(turn(j*TAU/13)*(.217-i*.075)+Y*(.64+i*.159),{.026,.03,.026},ruby);
 }
 for(int i=-2;i<=2;i++){
 pipe({i*.05,.8,0},{i*.05,.96,0},.012,colors[i+2]);
 oval({i*.05,.99,0},{.013,.031,.013},M(0xffac21,LIGHT));
 }
}
