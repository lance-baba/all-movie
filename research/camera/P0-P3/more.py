from frames import *
from gallery import proof
shots={'k':[129,134,147,149,152,167,168,169,176,180,210,228],'s':[16,31,32,198,227,228],'o':[204,206,208,213,215,217,221,223,225,226,227,228,231,233,235],'c':[71,152,249,261,277,280,301,303,348,384,394,410,416]}
for pre,ns in shots.items():
 sp.run(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+films[pre]+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in ns)+"'",'-fps_mode','passthrough','-q:v','3',pre+'__%03d.jpg'],check=True)
 for j,n in enumerate(ns):
  Path(pre+'__%03d.jpg'%(j+1)).replace(pre+str(n)+'.jpg')
proof(['k'+str(i)for i in shots['k']]+['s'+str(i)for i in shots['s']],'gg',6,105)
proof(['o'+str(i) for i in shots['o']]+['c'+str(i)for i in shots['c']],'ga',7,110)
