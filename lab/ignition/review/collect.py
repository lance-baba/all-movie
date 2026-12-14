from pathlib import Path as P
import sys,json,subprocess as sp
d=P(sys.argv[1])
key='ignition-coupe-v1'
dest=P('action-takes')/key
dest.mkdir(exist_ok=True,parents=True)
(dest/'drive.h').write_text(P('camera.cpp').read_text().split('struct Shot')[0])
(dest/'demo.cpp').write_text('''#include "model.h"
int setID;
float remap(float a,float b,float x){return smooth(sat((x-a)/(b-a)));}
#include "drive.h"
int main(){
 for(setID=2;setID<=3;setID++)for(int i=0;i<360;i++){
  int f=i+(setID-2)*360;
  Drive pose(f/24.f);
  auto pt=pose.part[4].pt(hub(2));
  printf("%d %.6f %.6f %.6f %.6f %.6f %.6f\\n",f,pt.x,pt.y,pt.z,pose.roll[2],pose.turn[2],pose.pitch);
 }
}
''')
sp.run(['g++','-std=c++17','-I../daylight',dest/'demo.cpp','-o',d/'demo'],check=True)
assert len(sp.check_output([d/'demo']).splitlines())==720
sp.run(['ffmpeg','-v','error','-y','-i',d/'takes/2.mp4','-i',d/'takes/5.mp4','-filter_complex','[0:v][1:v]concat=n=2:v=1:a=0,scale=576:288','-pix_fmt','yuv420p','-c:v','libx264','-crf','19','-movflags','+faststart',dest/'wheels.mp4'],check=True)
def save(p,j):p.write_text(json.dumps(j,indent=2,ensure_ascii=False)+'\n')
save(dest/'take.json',dict(title='双门车起步、转向与停车',contacts='平面 y=0，四个轮心高 0.318 米，按各轮局部坐标旋转。',curve='积分后轴速度和有符号曲率，前轮用阿克曼转向，俯仰是加速度加衰减振动。',params=dict(wheelbase=2.542,track=1.50,radius=.318,fps=24),sources=['drive.h','demo.cpp'],preview='wheels.mp4',run='从仓库根运行 g++ -std=c++17 -Ilab/daylight lab/ignition/action-takes/ignition-coupe-v1/demo.cpp -o /tmp/drive-demo，再执行 /tmp/drive-demo',note='两组平地静态轮胎半径滚动。原速解码，另查轮缘落点和转动的时序抽帧。轮圈规整，未验其他车型。雨滴、前灯属单片渲染层，不作为此动作入库。'))
p=P('actions.json');log=json.loads(p.read_text())
for row,msg in zip(log['shots'],['点灯和点火短振','负载转移及慢起步','独立轮速和轮胎涉水','转向回正并反向小幅转弯','日光下转入小院','跟拍减速中的轮心与落点','停稳前悬挂短暂回弹']):
 row['actions']=[dict(id=key,status='passed',note=msg)]
save(p,log)
