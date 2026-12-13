"""Decode the entire delivered film and save 30 contact frames at their real timestamps."""
from PIL import Image
import sys,subprocess as sp
from pathlib import Path
path=Path(sys.argv[1])/'site/lanchuan.mp4'
result=Image.new('RGB',(1206,2020))
proc=sp.Popen(['ffmpeg','-loglevel','error','-xerror','-i',path,'-an','-vf','scale=400:200','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE)
for j in range(720):
 data=proc.stdout.read(400*200*3)
 assert len(data)==400*200*3
 im=Image.frombytes('RGB',(400,200),data)
 assert im.convert('L').getextrema()[1]>55
 if j%72 in (0,36,71):
  result.paste(im,((0,36,71).index(j%72)*402,j//72*202))
assert not proc.stdout.read(1) and proc.wait()==0
result.save('review/frames.webp',quality=91)
