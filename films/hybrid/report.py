"""Index start, middle and last frame of every encoded shot, audit every cut."""
import json,sys,subprocess
from pathlib import Path
from PIL import Image
import numpy as np
out=Path(sys.argv[1])
shots=json.load(open('timeline.json'))['plan']['shots']
dest=Path('review');dest.mkdir(exist_ok=True)
intro='''# 二十天后见 · 逐镜记录

AM-05.1-Gongga.Edit.1，film/gongga-hybrid。H 为镜头编号，P 为静态合成，G 为沿用的三维镜头编号（其中 G17、G18、G22 已重拍），W 为新拍行走镜头，M 为区域地形与示意图。

每个镜头的三格分别来自编码后的第一帧、中帧、末帧。切黑处是预设淡出。技术检查逐帧解码，并计算每个切点前后各六帧的亮度和相邻变化。它们只用于定位画面异常。逐镜观感记录见 README。
'''
p=subprocess.Popen(['ffmpeg','-xerror','-v','error','-i',str(out/'hybrid.mp4'),'-an','-vf','scale=344:172','-f','rawvideo','-pix_fmt','rgb24','-'],stdout=subprocess.PIPE)
j=0;frames=[];details=[];rows=[];begins=[];sig=[];prev=None
for i,s in enumerate(shots):
 a=j;b=j+s['frames'];begins.append(a)
 strip=Image.new('RGB',(1032,172))
 for k in range(a,b):
  frame=p.stdout.read(344*172*3)
  ar=np.frombuffer(frame,'u1').reshape(172,344,3)
  l=ar[::4,::4,1].astype('f')
  sig.append([round(float(l.mean()),2),round(float(abs(l-prev).mean()),2)if prev is not None else 0])
  prev=l
  where=[a,(a+b)//2,b-1]
  if k in where:strip.paste(Image.fromarray(ar),(344*where.index(k),0))
 j=b;frames.append(strip)
 details.append(f"| {s['id']} | {s['scene']} | {a}–{b-1} | {s['beat']} | {s['continuity']} |")
 if len(frames)==6 or i+1==len(shots):
  tile=Image.new('RGB',(1032,172*len(frames)))
  for r,strip in enumerate(frames):tile.paste(strip,(0,r*172))
  name=f'cut{i//6+1}.webp';tile.save(dest/name,quality=84)
  rows.append('| 镜头 | 来源 | 帧号 | 事件 | 方向和道具 |\n|---|---|---|---|---|\n'+'\n'.join(details)+f'\n\n![起中末三帧]({name})')
  frames=[];details=[]
assert j==4320 and not p.stdout.read() and p.wait()==0
(dest/'REVIEW.md').write_text(intro+'\n\n'+'\n\n'.join(rows)+'\n')
(dest/'cuts.json').write_text(json.dumps({i:sig[i-6:i+6]for i in begins[1:]},indent=1))
print('Checked',j,'frames',len(begins)-1,'cuts')
