"""Make an 11-second stacked, 1x comparison from two finished episodes."""
from pathlib import Path
import subprocess as sp
import sys
from PIL import Image,ImageDraw
from compare import font

def compare_clip(before, after, out):
    def read(video):
        return sp.Popen(['ffmpeg','-nostdin','-v','error','-threads','2','-filter_threads','1',
                         '-ss','7.5','-i',video,'-frames:v','264','-f','rawvideo',
                         '-pix_fmt','rgb24','-'],stdout=sp.PIPE)
    command = ['ffmpeg','-nostdin','-y','-v','error','-filter_threads','1','-f','rawvideo',
               '-s','640x720','-framerate','24','-pix_fmt','rgb24','-i','pipe:0','-ss','7.5',
               '-i',after,'-t','11','-map','0:v','-map','1:a:0','-c:v','libx264','-pix_fmt',
               'yuv420p','-profile:v','main','-level','3.1','-threads','2','-preset','veryfast',
               '-crf','18','-g','48','-c:a','aac','-b:a','144k','-metadata',
               'title=我就吃一片 · 同步对比','-movflags','+faststart',out]
    label_font=font(17)
    with read(before) as old, read(after) as new, sp.Popen(command,stdin=sp.PIPE) as enc:
        for _ in range(264):
            for stream,label,color,w in ((old,'原版','#fff3da',61),(new,'修订版','#ffcc73',80)):
                image=Image.frombytes('RGB',(640,360),stream.stdout.read(640*360*3))
                draw=ImageDraw.Draw(image)
                draw.rounded_rectangle((10,10,w,41),6,fill='#0d1d20')
                draw.text((19,24),label,font=label_font,fill=color,anchor='lm')
                enc.stdin.write(image.tobytes())
        enc.stdin.close()
        assert old.wait()==new.wait()==enc.wait()==0

if __name__=='__main__':
    before,output = map(Path,sys.argv[1:])
    if output.resolve() in (before.resolve(),Path('film.mp4').resolve()):
        raise ValueError('Choose a separate output for the comparison')
    compare_clip(before,Path('film.mp4'),output)
