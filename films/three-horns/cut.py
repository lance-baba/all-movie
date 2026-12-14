"""Assemble the five admitted renders and the two-and-a-half second end title."""
import json,subprocess as sp,sys,time,hashlib
from pathlib import Path
import sound
base=Path(__file__).parent
cues=[('00.08','02.39','爸走了七年，我又来接他了。'),
      ('02.60','04.92','小时候，我们有个暗号。'),
      ('05.04','07.81','我闪两下车灯，叫他回家。'),
      ('08.02','10.03','他就回我三声汽笛。')]
def write(d):
    header="""[Script Info]
ScriptType: v4.00+
PlayResX: 1280
PlayResY: 640
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.601
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Text,Noto Sans CJK SC,52,&H00F0F7FC,&H00FFFFFF,&H70080604,&H73000000,0,0,0,0,100,100,1,0,1,1.8,1.4,2,36,36,32,1
Style: Title,Noto Serif CJK SC,98,&H00DEECF4,&H00FFFFFF,&H00000000,&H00000000,0,0,0,0,100,100,0,0,1,0,0,5,10,10,0,1
Style: Small,Noto Sans CJK SC,22,&H00B49379,&H00FFFFFF,&H00000000,&H00000000,0,0,0,0,100,100,7,0,1,0,0,5,10,10,0,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
    lines=[f'Dialogue: 0,0:00:{a},0:00:{b},Text,,0,0,0,,{{\\fad(80,90)}}{v}' for a,b,v in cues]
    lines+=[r'Dialogue: 0,0:00:13.13,0:00:15.42,Title,,0,0,0,,{\pos(640,287)\fad(380,360)}三　声',
            r'Dialogue: 0,0:00:13.38,0:00:15.38,Small,,0,0,0,,{\pos(644,376)\fad(300,320)}THREE BLASTS']
    (d/'story.ass').write_text(header+'\n'.join(lines)+'\n')
def cut(d):
    start=time.monotonic()
    sound.build(d/'mix.wav')
    write(d)
    args=[]
    for k in range(5):
        doc=json.loads((d/f'{k}.json').read_text())
        movie=d/doc['movie']
        if doc['shot']!=k or doc['attempts'][-1]['errors'] or hashlib.sha256(movie.read_bytes()).hexdigest()!=doc['hash']:
            raise ValueError('changed take')
        args+=['-i',movie]
    vf=''.join(f'[{i}:v]setsar=1,setpts=PTS-STARTPTS[v{i}];' for i in range(5))
    vf+='[v0][v1][v2][v3][v4][5:v]concat=n=6:v=1:a=0,ass=story.ass[v]'
    sp.run(['ffmpeg','-v','error','-n',*args,'-f','lavfi','-i','color=c=0x06121b:s=1280x640:r=24:d=2.5',
            '-i','mix.wav','-filter_complex',vf,'-map','[v]','-map','6:a','-c:v','libx264','-crf','15','-pix_fmt','yuv420p',
            '-g','48','-c:a','aac','-b:a','192k','-movflags','+faststart','three.mp4'],cwd=d,check=True)
    print('cut seconds',time.monotonic()-start)
if __name__=='__main__':cut(Path(sys.argv[1]).resolve())
