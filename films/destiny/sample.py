from pathlib import Path
import os,sys
s=Path(__file__).with_name('overlay.py').read_text()
exec(s[:s.index('for n in range(192*fps)')])
import subprocess as sp
vid=sp.Popen(['ffmpeg','-v','error','-i',str(B/'hd.mp4'),'-vf','select='+ '+'.join('eq(n\\,'+str(round((a+b)*12))+')' for a,b in zip(marks,marks[1:])),'-fps_mode','passthrough','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE)
out=Image.new('RGB',(9*162,6*288))
for i,(a,b) in enumerate(zip(marks,marks[1:])):
 im=Image.frombytes('RGB',(W,H),vid.stdout.read(W*H*3));draw(round((a+b)*fps*.5))
 out.paste(im.resize((162,288)),(i%9*162,i//9*288))
out.save(B/'proof.jpg',quality=91)
