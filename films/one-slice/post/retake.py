"""Render independent Chinese captions from the timed script and mux the stereo track."""
from pathlib import Path
import os,sys,subprocess as sp
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from dialogue import lines,b
from PIL import Image,ImageFilter,ImageDraw,ImageFont
def stamp(t):
 n=round(t*1000)
 return f'00:{n//60000:02}:{n//1000%60:02},{n%1000:03}'
cues=[]
for i,s,e,who,line,_ in lines:
 cap=lines[i+1][1]-.048 if i+1<len(lines) else 179.96
 cues.append((s,min(cap,max(s+1.15,e+.11)),line.rstrip("。")))
assert all(0<=s<e<=180 for s,e,line in cues)
Path('zh.srt').write_text(''.join(f'{j}\n{stamp(s)} --> {stamp(e)}\n{text}\n\n' for j,(s,e,text) in enumerate(cues,1)).rstrip()+'\n',encoding='utf8')
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',21,index=2)
def subtitle(im,t):
 for start,stop,line in cues:
  if start<=t<stop:
   w,h=im.size
   draw=ImageDraw.Draw(im)
   draw.text((w//2,h-27),line,anchor='mm',font=font,fill='#fffdf3',stroke_fill='#1b1e22',stroke_width=2)
 return im
if __name__=='__main__':
 frame=640*360*3
 # Feed linear-time PPMs directly to the final encoder. No intermediate speed changes.
 sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
 env=dict(os.environ,MOVIE_PIPE="1",WIDTH="640",SPP="2",PUPIL="1",OMP_NUM_THREADS="4")
 assert not env.get('ONLY_HANDS') and not env.get('CHECK')
 ref=Path(os.environ.get('AUDIO_REFERENCE','film.mp4')).resolve()
 out=b/'output.mp4'
 with sp.Popen([b/'film',*map(str,range(4320))],env=env,cwd=b,stdout=sp.PIPE) as raw,sp.Popen(['ffmpeg','-y','-loglevel','error','-filter_threads','2','-f','rawvideo','-pix_fmt','rgb24','-s','640x360','-framerate','24','-i','pipe:0','-i',ref,'-map','0:v','-map','1:a','-vf','scale=out_color_matrix=bt709,format=yuv420p','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-c:v','libx264','-threads','2','-preset','veryfast','-crf','18.3','-g','48','-c:a','copy','-metadata','title=先别费劲 · 第一集 我就吃一片 · 手部复拍','-metadata:s:a:0','language=zho','-movflags','+faststart',out],stdin=sp.PIPE) as enc:
  for i in range(4320):
   if raw.stdout.readline()!=b'P6\n' or raw.stdout.readline()!=b'640 360\n' or raw.stdout.readline()!=b'255\n':
    raise ValueError(('unexpected header',i))
   data=raw.stdout.read(frame)
   if len(data)!=frame:raise ValueError(('short frame',i))
   im=Image.frombytes('RGB',(640,360),data).filter(ImageFilter.GaussianBlur(.46))
   if i==95:im.save(b/'cover.jpg',quality=96,subsampling=0)
   enc.stdin.write(subtitle(im,i/24).tobytes())
  assert not raw.stdout.read(1) and raw.wait()==0
  enc.stdin.close()
  assert enc.wait()==0
 out.replace("film.mp4")
 (b/"cover.jpg").replace("cover.jpg")
