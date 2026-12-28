import pathlib, subprocess as sp, fitz
from pathlib import Path
doc=fitz.open();p=doc.new_page(width=935,height=590);i=0
for pre,film,ns in [('b','key-echo-720',[243,244,245,246,247,249,250,251,253,254,256,258])]:
 sp.run(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+film+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in ns)+"'",'-fps_mode','passthrough','-q:v','2',pre+'_%03d.jpg'],check=True)
 for j,n in enumerate(ns):
  f=pre+str(n)+'.jpg'
  Path(pre+'_%03d.jpg'%(j+1)).replace(f)
  x=i%6*156;y=i//6*294
  p.insert_image(fitz.Rect(x,y,x+154,y+273.7),filename=f)
  p.insert_text((x+65,y+287),f[:-4]);i+=1
p.get_pixmap().save('view4.png')
