"""Two seconds for the end title. Burn text after scaling the viewing copy."""
from pathlib import Path
import sys,json,subprocess as sp
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'lib/c17'))
from gate import need,sha
from dual import check
d=Path(sys.argv[1]).resolve()
root=d/sys.argv[2]
report=json.loads((root/'report.json').read_text())
fps=report['plan']['fps']
check(here/'profile.json',sys.argv[3],int(sys.argv[4]),root)
need(report['profile']==sha(here/'profile.json') and len(report['shots'])==7,'wrong project')
header="""[Script Info]
ScriptType: v4.00+
PlayResX: 960
PlayResY: 480
ScaledBorderAndShadow: yes
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Voice,Noto Sans CJK SC,42,&H00F9F9F6,&H00FFFFFF,&H40130E09,&H74000000,0,0,0,0,100,100,1,0,1,1.6,1.1,2,24,24,29,1
Style: Title,Noto Serif CJK SC,88,&H00D0E6F0,&H00FFFFFF,&H00000000,&H00000000,0,0,0,0,100,100,0,0,1,0,0,5,10,10,0,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
lines=[]
for i,(start,stop,_,text) in enumerate(json.loads((d/'lines.json').read_text())):
    end=[2.52,5.94,8.76,10.15,13.12,15.13,17.92][i]
    if i in [1,2]:text='「'+text+'」'
    lines.append(f'Dialogue: 0,0:00:{start:05.2f},0:00:{end:05.2f},Voice,,0,0,0,,{{\\fad(50,80)}}{text}')
lines.append(r'Dialogue: 0,0:00:18.11,0:00:19.97,Title,,0,0,0,,{\fad(220,300)}六　岁')
(d/'six.ass').write_text(header+'\n'.join(lines)+'\n')
args=[]
for shot in report['shots']:
    path=root/shot['file']
    need(sha(path)==shot['sha256'] and not shot['attempts'][-1]['errors'],'unverified shot')
    args+=['-i',path]
vf=''.join(f'[{k}:v]scale=960:480:flags=lanczos,setsar=1,setpts=PTS-STARTPTS[v{k}];' for k in range(7))
vf+='[v0][v1][v2][v3][v4][v5][v6][7:v]concat=n=8:v=1:a=0,ass=six.ass[v]'
sp.run(['ffmpeg','-v','error','-n',*args,'-f','lavfi','-i',f'color=c=0x061111:s=960x480:r={fps}:d=2','-i','mix.wav',
        '-filter_complex',vf,'-map','[v]','-map','8:a','-r',str(fps),'-pix_fmt','yuv420p','-c:v','libx264',
        *(['-threads:v','1'] if '--stable' in sys.argv else []),'-profile:v','baseline','-crf','22','-maxrate','1850k','-bufsize','2300k','-g',str(fps),'-video_track_timescale','24000','-movflags','+faststart',
        '-c:a','aac','-b:a','160k','six.mp4'],cwd=d,check=True)
