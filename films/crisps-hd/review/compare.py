"""Side by side in time, stacked for a phone. Keep the new dialogue only."""
from pathlib import Path
import json, os, sys
import subprocess as sp
from scipy.io import wavfile
import numpy as np

b=Path(os.environ['B'])
source=sys.argv[1] if len(sys.argv)>1 else 'film.mp4'
segments=[
    (627,728,'颈肩与转头','看下巴与衣领之间的距离'),
    (1389,1471,'走向沙发','脚踩实，肩膀随步子轻摆'),
    (1547,1695,'转身落座','先屈膝，再坐实，双手落到腿上'),
    (1740,1832,'沿坐垫摸索','掌心贴着布面，手指探进靠枕旁'),
    (1832,1935,'拿起气泵','拇指与四指合拢后再抬手'),
    (2400,2520,'扣上罐盖','手跟着盖子落到罐口'),
    (2520,2640,'对孔按压','手掌让开，指尖下按'),
]
select='+'.join(f'between(n,{a},{e-1})' for a,e,_,_ in segments)
r,audio=wavfile.read(b/'mix.wav',mmap=True)
assert r==24000
tracks=[]
font='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
paper='0xf6f1e7'
gold='0xffc164'
mint='0x83dbbd'
def title(s,x,y,size,c=paper,enable='1'):
    return (f"drawtext=fontfile={font}:text='{s}':x={x}:y={y}-text_h/2:"
        f"fontsize={size}:fontcolor={c}:enable='{enable}'")
def select_video(i,end):
    return (f"[{i}:v]select='{select}',setpts=N/(15*TB),"
            f"scale=960:540:flags=lanczos,setsar=1{end},"
            f"pad=iw:ih+86:0:86:0x15191c[{i}x]")
# Omit the old captions and leave the full new frame in view.
filters=[select_video(0,',crop=960:474:0:0,pad=960:480:0:0:0x15191c'),select_video(1,'')]
layers=['[0x][1x]vstack=shortest=1,settb=1/15,setpts=N',title('上一版',37,42,32,'0xc7c6c3'),
        title('新版',37,609,32,mint),title('720P',121,610,25,mint),
        'drawbox=0:565:iw:3:0x292e31:fill']
count=0
for idx,(s,e,label,desc) in enumerate(segments,1):
    t=audio[s*1600:e*1600].astype('float32')
    win=np.linspace(0,1,1440)[:,None]
    t[:len(win)]*=win
    t[-len(win):]*=win[::-1]
    tracks.append(t*.92)
    mask=f'between(n,{count},{count+e-s-1})'
    layers +=[title(f'{idx:02} / {len(segments):02}      {label}','w-text_w-37',42,32,gold,mask),
              title(desc,'w-text_w-37',609,30,paper,mask)]
    count+=e-s
layers+=['drawbox=0:0:7:86:0xffc164:fill','drawbox=0:568:7:84:0x83dbbd:fill','format=yuv420p[out]']
filters.append(','.join(layers))
wavfile.write(b/'pair.wav',r,np.concatenate(tracks).astype('int16'))
args=['ffmpeg','-v','error','-y','-filter_complex_threads','2']
for file in ('../crisps-five/film.mp4',source):args+=['-threads','2','-t','176.1','-i',file]
sp.run(args+['-i',b/'pair.wav','-filter_complex',';'.join(filters),'-map','[out]','-map','2:a','-map_chapters','-1','-map_metadata','-1','-r','15',
             '-threads','2','-c:v','libx264','-preset','veryfast','-crf','20','-maxrate','2900k','-bufsize','5000k','-g','30','-c:a','aac',
             '-ar','48000','-b:a','128k','-movflags','+faststart','motion.mp4'],check=True)
info=json.loads(sp.check_output('ffprobe -v error -show_streams -of json motion.mp4'.split()))
v,a=info['streams'][:2]
assert v['avg_frame_rate']=='15/1' and int(v['nb_frames'])==count and abs(float(a['duration'])-count/15)<.01
print('comparison',count,'frames',v['duration'],'s')
