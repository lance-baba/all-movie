"""Assemble the stereo master, two title treatments and the 24 fps screening copy."""
import sys,subprocess as sp
from pathlib import Path
root=Path(sys.argv[1]).resolve()
site=root/'site';site.mkdir(exist_ok=True,parents=True)
def run(*args):
 sp.run(['ffmpeg','-v','error','-y','-threads','3',*args],cwd=root,check=True)
ass=r'''[Script Info]
ScriptType: v4.00+
PlayResX: 1280
PlayResY: 640
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.709
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Name,Noto Serif CJK SC,91,&H00F4FCFF,&H780E0B09,&H88170C05,&H6F160804,0,0,0,0,100,100,14,0,1,1,2,7,0,0,0,1
Style: NameEn,DejaVu Sans,24,&H00F4FCFF,&H780E0B09,&H88170C05,&H6F160804,0,0,0,0,100,100,6,0,1,1,1,7,0,0,0,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
Dialogue: 0,0:00:00.39,0:00:02.88,Name,,0,0,0,,{\pos(70,441)\blur1\fad(360,260)}澜川
Dialogue: 0,0:00:00.39,0:00:02.88,NameEn,,0,0,0,,{\pos(75,537)\fad(360,260)}LANCHUAN
Dialogue: 0,0:00:27.31,0:00:30.00,Name,,0,0,0,,{\an5\pos(640,498)\fs69\fsp9\blur1\fad(460,380)}澜川　江畔的一天
Dialogue: 0,0:00:27.31,0:00:30.00,NameEn,,0,0,0,,{\an5\pos(640,561)\fsp12\fad(460,380)}LANCHUAN
'''
(root/'text.ass').write_text(ass)
proc=sp.Popen(['node','mix.mjs'],stdout=sp.PIPE)
sp.run(['ffmpeg','-v','error','-y','-f','s16le','-ar','44100','-ac','2','-i','-',root/'score.wav'],stdin=proc.stdout,check=True)
assert proc.wait()==0
run('-i','film/101.png','-vf','scale=1280:640:flags=lanczos','-quality','91','site/poster.webp')
vf='scale=1280:640:flags=lanczos:out_color_matrix=bt709,format=yuv420p,ass=text.ass'
if 'draft' in sys.argv:
 run('-framerate','24','-i','film/%03d.png','-vf',vf,'-frames:v','72','-threads','2','draft.mp4')
 sys.exit()
assert all((root/'film'/f'{j:03d}.png').is_file() for j in range(720))
run('-framerate','24','-i','film/%03d.png','-i','score.wav','-vf',vf,
    '-c:v','libx264','-crf','22','-maxrate','4800k','-bufsize','7600k','-preset','medium','-threads','3','-g','48','-colorspace','bt709',
    '-color_primaries','bt709','-color_trc','bt709','-c:a','aac','-b:a','160k',
    '-metadata','title=澜川 · 江畔的一天','-movflags','+faststart','site/lanchuan.mp4')
