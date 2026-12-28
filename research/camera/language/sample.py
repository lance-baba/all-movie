import subprocess as sp, pathlib,fitz
from pathlib import Path
doc=fitz.open();p=doc.new_page(width=895,height=656);i=0
for prefix,film,ns in [('a','shake-shake-720',[210,214,222,247,255,335,343]),('b','key-echo-720',[213,222,229])]:
 sp.run(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+film+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in ns)+"'",'-fps_mode','passthrough','-q:v','2',prefix+'_%03d.jpg'],check=True)
 for j,n in enumerate(ns):
  f=prefix+str(n)+'.jpg'
  Path(prefix+'_%03d.jpg'%(j+1)).replace(f)
  x=i%5*179;y=i//5*328
  p.insert_image(fitz.Rect(x,y,x+175,y+311.1),filename=f)
  p.insert_text((x+76,y+323),f[:-4]);i+=1
p.get_pixmap().save("view2.png")
