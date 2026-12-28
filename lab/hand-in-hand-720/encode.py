import os,json,subprocess as sp
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
d=Path(os.environ['D'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',96,index=2)
subs=json.loads(Path('sub.json').read_text())
layers={}
for a,b,text in subs:
 m=Image.new('RGBA',(1440,190),(0,0,0,0))
 ImageDraw.Draw(m).text((720,92),text,font=font,anchor='mm',fill='#fffdf4',stroke_width=10,stroke_fill='#241923')
 overlay=m.resize((720,95),Image.Resampling.LANCZOS)
 for i in range(2*a,2*b):
  assert i not in layers
  layers[i]=overlay
def make(i):
 im=Image.open(d/'2'/f'{i:03}.ppm')
 assert im.size==(720,1280)
 if i==34:im.save('cover.jpg',quality=97,subsampling=0)
 if i in layers:im.paste(layers[i],(0,968),layers[i])
 return im
if __name__=='__main__':
 cmd=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','720x1280','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=7','-ar','48000','-ac','2','-c:a','aac','-b:a','160k','-c:v','libx264','-threads','4','-preset','veryfast','-crf','16','-maxrate','8M','-bufsize','9M','-g','24','-movflags','+faststart','film.mp4']
 with sp.Popen(cmd,stdin=sp.PIPE) as proc:
  for i in range(528):proc.stdin.write(make(i).tobytes())
 if proc.returncode:raise SystemExit(proc.returncode)
