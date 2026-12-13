from PIL import Image,ImageDraw
import numpy as np,sys
a=np.fromfile(sys.argv[1],dtype='uint8').reshape(-1,256,512,3)
w=332;h=w//2
out=Image.new("RGB",(w*4,11*h));d=ImageDraw.Draw(out)
for i,im in enumerate(a):
 x=i%4*w;y=i//4*h
 out.paste(Image.fromarray(im).resize((w,h)),(x,y));d.text((x+4,y+6),str(i+1),fill="white",stroke_width=2,stroke_fill="black")
out.save(sys.argv[2],quality=93)
