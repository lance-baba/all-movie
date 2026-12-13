from cut import *
def board(name,ids,n):
 out=Image.new('RGB',(n*180,320*((len(ids)+n-1)//n)))
 for j,i in enumerate(ids):
  out.paste(frame(i).resize((180,320),Image.Resampling.LANCZOS),(j%n*180,j//n*320))
 out.save(name,quality=93)
board('acts.jpg',[119,120,132,154,189,197,201,204,210,216,249,254,259,265,313,329,344,352,362,383],5)
board('sleep.jpg',[408,427,445,467,476,480,481,482,490,501,505,510,522,542,551],5)
