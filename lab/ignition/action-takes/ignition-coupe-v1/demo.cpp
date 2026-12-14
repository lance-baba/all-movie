#include "model.h"
int setID;
float remap(float a,float b,float x){return smooth(sat((x-a)/(b-a)));}
#include "drive.h"
int main(){
 for(setID=2;setID<=3;setID++)for(int i=0;i<360;i++){
  int f=i+(setID-2)*360;
  Drive pose(f/24.f);
  auto pt=pose.part[4].pt(hub(2));
  printf("%d %.6f %.6f %.6f %.6f %.6f %.6f\n",f,pt.x,pt.y,pt.z,pose.roll[2],pose.turn[2],pose.pitch);
 }
}
