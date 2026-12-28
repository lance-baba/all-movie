from frames import *
import numpy as np
c={'s':[0,32,62,132,172,228,306,364,412,480],'d':[0,28,52,100,140,176,206,240,282,310,338,374,410,480],'c':[0,68,98,140,200,238,302,354,436,484,528],'o':[0,30,60,88,112,160,182,280,324,352,380,446,480],'k':[0,60,126,182,218,260,316,360]}
for pre,file in films.items():
 b=sp.check_output(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+file+'/film.mp4','-vf','scale=108:192','-pix_fmt','rgb24','-f','rawvideo','-'])
 a=np.frombuffer(b,dtype=np.uint8).reshape(-1,192,108,3)[:,:147].astype(np.float32)
 d=np.r_[0,np.abs(a[1:]-a[:-1]).mean(axis=(1,2,3))]
 print(pre,len(a),len(c[pre])-1,'expected',[(i,round(float(d[i])))for i in c[pre][1:-1]],'other',[(int(i),round(float(d[i])))for i in np.argsort(-d) if i not in c[pre]][:4])
