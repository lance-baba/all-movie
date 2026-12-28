import fitz,sys
from frames import *
def proof(fs,name,n=8,w=118):
 h=w*16/9;D=fitz.open();p=D.new_page(width=n*w,height=((len(fs)+n-1)//n)*(h+14))
 for i,f in enumerate(fs):
  x=i%n*w;y=i//n*(h+14);p.insert_image((x,y,x+w-1,y+h),filename=f+'.jpg')
  p.insert_text((x+38,y+h+11),f,fontsize=11)
 p.get_pixmap().save(name+'.png')
if __name__=='__main__':
 for p in 'sdcok':proof([p+str(x) for x in shots[p]],'g'+p,7 if p in 'sc' else (6 if p in 'ok' else 8),109)
