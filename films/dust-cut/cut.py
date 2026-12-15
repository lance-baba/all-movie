"""Re-cut the first 90 frames and use only the new handoff render afterwards."""
import json,os,subprocess as sp
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageEnhance
d=Path(os.environ['D'])
lines=json.load(open('lines.json'))
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',18,index=2)
source=sp.check_output(['ffmpeg','-v','error','-i','../dust-line/film.mp4','-frames:v','210','-vf','scale=270:480','-pix_fmt','rgb24','-f','rawvideo','-'])
step=270*480*3
with sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-r','12','-i','-','-i',d/'mix.wav','-c:v','libx264','-crf','23','-preset','veryfast','-threads','3','-pix_fmt','yuv420p','-g','24','-c:a','aac','-b:a','80k','-movflags','+faststart','draft.mp4'],stdin=sp.PIPE) as enc:
 for i in range(156):
  t=i/12
  if i<90:
   j=round(2*i if i<18 else 36+(i-18)*172/72)
   im=Image.frombytes('RGB',(270,480),source[j*step:(j+1)*step])
  else:
   im=Image.open(d/'frames'/f'{i:03}.ppm').convert('RGB').filter(ImageFilter.GaussianBlur(.65))
   mask=Image.open(d/'frames'/f'{i:03}.pgm').filter(ImageFilter.MinFilter(5)).filter(ImageFilter.GaussianBlur(3))
   im=Image.composite(im.filter(ImageFilter.GaussianBlur(3)),im,mask)
   im=ImageEnhance.Color(im).enhance(.77)
  if i==72:im.save('poster.jpg',quality=87)
  for a,b,sid,line in lines:
   if a<=t<b:
    ImageDraw.Draw(im).text((135,394),line,font=font,anchor='mm',stroke_width=2,stroke_fill='#1c120f',fill='#fff6da' if sid==95 else '#ffffff')
  enc.stdin.write(im.tobytes())
 enc.stdin.close()
 if enc.wait():raise RuntimeError('encoding failed')
