#define main filmMain
#include "main.cpp"
#undef main
int main(){
 scene=0;screenTest=true;
 float error=0,step=0,anchor=0,miss=0,maxBlink=0,totalTip=0;int eyes=-1,head=-1;
 for(int f=0;f<72;f++){
 float t=f/24.f;Look g=focus(t);
 if(eyes<0&&g.aim>.01)eyes=f;
 if(head<0&&g.yaw>.01)head=f;
 maxBlink=max(maxBlink,g.blink);
 for(int sign:{-1,1}){
 V origin(.03*sign,0,-.078),axis=irisDir(g,sign);
 miss=max(miss,(aimPoint(g)-origin).cross(axis).len());}
 }
 for(int test=0;test<3;test++){
 screenTest=test==0;
 for(int j=0;j<12;j++){
 Guide old;
 for(int f=0;f<72;f++){
 float t=f/24.f+(test==2?16.9f:0.f);
 auto p=simulate(t,test==1,test==2?.8:.12,0,j);
 float len=.034+.007*hash2(j,3);
 anchor=max(anchor,(p[0]-disk(2.4*j)*.017-Y*.023).len());
 for(int i=1;i<=16;i++){
 float e=abs((p[i]-p[i-1]).len()/len-1);
 if(!isfinite(e))return 1;
 error=max(error,e);}
 if(f){
 float change=(old[16]-p[16]).len();step=max(step,change);totalTip+=change;}
 old=p;}}}
 printf("gaze frame %d, head frame %d, blink %.4f, target error %.6f mm\n",eyes,head,maxBlink,miss*1000);
 printf("root drift %.6f mm, maximum segment strain %.3f%%, largest tip step %.3f mm, mean %.3f mm\n",anchor*1000,error*100,step*1000,totalTip*1000/(36*71));
 return eyes>=0&&head>eyes&&maxBlink>.97&&miss<.0001&&anchor<.00001&&error<.001&&step<.12&&totalTip>.1?0:1;}
