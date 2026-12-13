"""Render indexed shots independently. Output precision prior to titles is H.264 CRF 14."""
from render import *
for i in list(map(int,sys.argv[3:])) or list(range(len(shots))):
 dest=out/('take%02d.mp4'%i)
 first=round(shots[i]['start']*24);last=round(shots[i+1]['start']*24) if i+1<len(shots)else 4320
 process=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{h}','-r','24','-i','-','-an','-c:v','libx264','-preset','ultrafast','-crf','14','-pix_fmt','yuv420p','-threads','2','-vf','scale=out_color_matrix=bt709','-colorspace','bt709',str(dest)],stdin=subprocess.PIPE)
 start=time.time()
 for j in range(first,last):
  img=frame(i,(j+.5)/24)
  if j in (first,(first+last)//2,last-1):
   Image.frombytes('RGB',size,img).save(out/f'f{j:04d}.jpg',quality=94)
  process.stdin.write(img)
 process.stdin.close()
 assert process.wait()==0
 print(i,first,last,round(time.time()-start,1),flush=True)
