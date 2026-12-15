import json,os,subprocess as sp
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageEnhance
d=Path(os.environ['D'])
lines=json.load(open('lines.json'))
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',18,index=2)
display=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc',42,index=2)
with sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-r','12','-i','-','-i',d/'mix.wav','-c:v','libx264','-crf','21','-preset','veryfast','-threads','3','-pix_fmt','yuv420p','-g','24','-c:a','aac','-b:a','96k','-movflags','+faststart','draft.mp4'],stdin=sp.PIPE) as enc:
 for i in range(252):
  t=i/12
  im=Image.open(d/'frames'/f'{i:03}.ppm').convert('RGB').filter(ImageFilter.GaussianBlur(.65))
  mask=Image.open(d/'frames'/f'{i:03}.pgm').filter(ImageFilter.MinFilter(5)).filter(ImageFilter.GaussianBlur(3))
  im=Image.composite(im.filter(ImageFilter.GaussianBlur(3)),im,mask)
  im=ImageEnhance.Color(im).enhance(.77)
  if i<18:
   im=ImageEnhance.Brightness(im).enhance(.79)
   draw=ImageDraw.Draw(im)
   for j,word in enumerate(["妈，","真拿不下了"]):
    draw.text((135,291+j*55),word,font=display,anchor='mm',stroke_width=2,stroke_fill='#422018',fill='#ffedb5' if j else '#fffbf3')
   if i==3:im.save('poster.jpg',quality=91)
  for a,b,sid,line in lines:
   if a<=t<max(b,a+.59):
    ImageDraw.Draw(im).text((135,394),line,font=font,anchor='mm',stroke_width=2,stroke_fill='#1c120f',fill='#fff6da' if sid==95 else '#ffffff')
  enc.stdin.write(im.tobytes())
 enc.stdin.close()
 if enc.wait():raise RuntimeError('encoding failed')
