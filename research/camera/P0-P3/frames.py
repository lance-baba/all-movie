import subprocess as sp
from pathlib import Path
import fitz
films={'s':'fair-share-720','d':'no-need-720','c':'tile-motion-720','o':'shake-shake-720','k':'key-echo-720'}
shots={
's':[1,14,22,29,179,193,195,203,216,221,327,350,373,391],
'd':[8,18,40,46,65,76,84,90,94,99,116,144,152,166,180,185,192,199,202,211,221,234,253,295,402,411,422,447,466],
'c':[0,19,44,66,75,93,119,161,186,220,242,259,272,281,296,302,316,341,353,354,369,398,418,452,477,499,524],
'o':[135,168,189,210,222,245,269,304,335,398,414,432],
'k':[42,81,125,159,168,192,225,242,288,320,336]}
if __name__=='__main__':
 for pre,file in films.items():
  ns=[i for i in shots[pre] if not Path(pre+str(i)+'.jpg').exists()]
  if not ns:continue
  sp.run(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+file+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in ns)+"'",'-fps_mode','passthrough','-q:v','3',pre+'_%03d.jpg'],check=True)
  for j,n in enumerate(ns):
   Path(pre+'_%03d.jpg'%(j+1)).replace(pre+str(n)+'.jpg')
