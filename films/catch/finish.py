"""Compile timed text, stereo soundtrack and 720-frame screening copy."""
import json,sys,subprocess as sp
from pathlib import Path
import os
base=Path(__file__).resolve().parent
root=Path(sys.argv[1]).resolve()
site=root/'site';site.mkdir(exist_ok=True,parents=True)
def run(*args):
 sp.run(['ffmpeg','-v','error','-y','-threads','3',*args],cwd=root,check=True)
def stamp(t):
 cs=round(t*100)
 return f'0:00:{cs//100:02}.{cs%100:02}'
cues=json.loads((base/'captions.json').read_text())
ass='''[Script Info]
ScriptType: v4.00+
PlayResX: 1152
PlayResY: 576
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.709
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Line,Noto Serif CJK SC,48,&H00E9F4FD,&H00FFFFFF,&H62040404,&H77030303,-1,0,0,0,100,100,1,0,1,1.7,1.5,2,15,15,25,1
Style: End,Noto Serif CJK SC,53,&H00C1E5F9,&H00FFFFFF,&H44000000,&H99000000,0,0,0,0,100,100,5,0,1,0,0,5,15,15,0,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
'''
for a,b,line in cues:
 style,fade=('End','460,288') if a>27 else ('Line','132,151')
 ass+=f'Dialogue: 0,{stamp(a)},{stamp(b)},{style},,0,0,0,,{{\\fad({fade})}}{line}\n'
(root/'text.ass').write_text(ass)
if not (root/'foley.wav').exists():
 proc=sp.Popen(['node','mix.mjs'],cwd=base,stdout=sp.PIPE)
 sp.run(['ffmpeg','-v','error','-y','-f','s16le','-ar','44100','-ac','2','-i','-',root/'foley.wav'],stdin=proc.stdout,check=True)
 assert proc.wait()==0
run('-i','frames/f103.png','-quality','92','site/poster.webp')
if 'draft' in sys.argv:
 run('-framerate','24','-i','frames/f%03d.png','-vf','ass=text.ass','-frames:v','165','-threads','2','-pix_fmt','yuv420p','draft.mp4')
 sys.exit()
assert all((root/'frames'/f'f{j:03d}.png').is_file() for j in range(648))
run('-framerate','24','-i','frames/f%03d.png','-i','foley.wav','-vf',
    'tpad=stop_mode=add:stop=72:color=0x090a0c,scale=out_color_matrix=bt709,format=yuv420p,ass=text.ass',
    '-c:v','libx264','-crf','20','-preset','fast','-threads','3','-g','48','-colorspace','bt709',
    '-color_primaries','bt709','-color_trc','bt709','-c:a','aac','-b:a','160k','-af','volume=-1dB',
    '-movflags','+faststart','site/catch.mp4')
