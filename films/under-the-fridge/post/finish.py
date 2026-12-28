"""Render independent Chinese captions from the timed script and mux the stereo track."""
from pathlib import Path
import os,sys,subprocess as sp
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from dialogue import lines,b
from PIL import Image,ImageDraw,ImageFont
def stamp(t):
 n=round(t*1000)
 return f'00:00:{n//1000:02},{n%1000:03}'
def cue(i,s,e,line):
 if i==8:return [(s,28.62,'张开……'),(29.01,29.84,'夹！')]
 if i==6:return [(s,23.46,'嚯！'),(23.47,e,'你在这儿开了个玩具店啊？')]
 if i==5:return [(s,16.64,'工具箱里'),(16.65,e,'那个带镜头的夹子呢？')]
 if i==9:return [(s,37.72,'嘿！'),(38.08,39.03,'出来了！')]
 return [(s,e,line)]
cues=[part for x in lines for part in cue(*x)]
Path('zh.srt').write_text(''.join(f'{j}\n{stamp(s)} --> {stamp(e)}\n{text}\n\n' for j,(s,e,text) in enumerate(cues,1)).rstrip()+'\n',encoding='utf8')
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',28,index=2)
def subtitle(im,t):
 for start,stop,line in cues:
  if start<=t<stop:
   w,h=im.size
   draw=ImageDraw.Draw(im)
   draw.text((w//2,h-35),line,anchor='mm',font=font,fill='#fffdf3',stroke_fill='#1b1e22',stroke_width=2)
 return im
if __name__=='__main__':
 frame=960*540*3
 src=b/'negative.mp4'
 def read(*extra):return ['ffmpeg','-loglevel','error','-threads','2','-i',src,*extra,'-vf','scale=in_color_matrix=bt709:out_range=full,format=rgb24','-f','rawvideo','-']
 with sp.Popen(read(),stdout=sp.PIPE) as raw,sp.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo','-pix_fmt','rgb24','-s','960x540','-framerate','24','-i','pipe:0','-i',b/'mix.wav','-map','0:v','-map','1:a','-vf','scale=out_color_matrix=bt709,format=yuv420p','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-c:v','libx264','-threads','4','-preset','medium','-crf','15.5','-g','48','-af','volume=2.2dB,aresample=48000','-c:a','aac','-b:a','160k','-metadata','title=先别费劲 · 我就掉了一颗','-metadata:s:a:0','language=zho','-movflags','+faststart','film.mp4'],stdin=sp.PIPE) as enc:
  for i in range(1080):
   data=raw.stdout.read(frame)
   if len(data)!=frame: raise ValueError(('short input',i))
   if i==43:Image.frombytes('RGB',(960,540),data).save('cover.jpg',quality=96,subsampling=0)
   if any(s<=i/24<e for s,e,_ in cues):
    data=subtitle(Image.frombytes('RGB',(960,540),data),i/24).tobytes()
   enc.stdin.write(data)
  assert not raw.stdout.read(1) and raw.wait()==0
  enc.stdin.close()
  assert enc.wait()==0
