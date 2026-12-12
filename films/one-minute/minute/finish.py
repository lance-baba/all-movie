import os,json,subprocess,sys
from pathlib import Path
base=Path(__file__).resolve().parent;os.chdir(base)
out=base.parent/'dist/video';out.mkdir(exist_ok=True,parents=True)
lines=json.loads(Path('timing.json').read_text())['lines']
def stamp(t,srt=False):
 m,s=divmod(round(1000*t),60000)
 return f'00:{m:02}:{s//1000:02},{s%1000:03}' if srt else f'0:{m:02}:{s//1000:02}.{s%1000//10:02}'
script=(base.parent/'cinema/film.ass').read_text().split('Dialogue: 0')[0].replace('PlayResY: 1080','PlayResY: 960').replace('SC,87,','SC,81,').replace('55,55,64','55,55,41')
def cue(a,b,style,text):
 global script
 script+='Dialogue: 0,'+stamp(a)+','+stamp(b)+','+style+',,0,0,0,,'+text+'\n'
cue(7.75,12.24,'Type',r'{\fad(710,600)\pos(995,363)\fs172\fsp16\blur0.45}等一分钟')
cue(8.35,12.12,'Fine',r'{\fad(540,580)\pos(992,508)\fs34\fsp8}ONE MORE MINUTE')
cue(184.06,187.85,'Type',r'{\fad(520,810)\pos(947,375)\fs80\fsp9}等一分钟')
cue(184.4,187.8,'Fine',r'{\fad(440,720)\pos(954,503)\fs36}原创三维短片    /    等一分钟')
subs=[]
for j,(a,who,line,b) in enumerate(lines):
 end=min(b+.34,lines[j+1][0]-.14 if j+1<len(lines) else 183.58)
 parts=[line]
 if len(line)>17:
  cut=min((k+1 for k,c in enumerate(line) if c in '，。' and k<len(line)-3),key=lambda i:abs(i-len(line)/2))
  if j==15:cut=line.index("。")+1
  parts=[line[:cut],line[cut:]]
 left=a
 for part in parts:
  right=left+(end-a)*len(part)/len(line)
  label=part.rstrip('，。')
  cue(left,right,'Dialogue',r'{\fad(55,80)}'+label)
  subs.append(f'{len(subs)+1}\n{stamp(left,True)} --> {stamp(right,True)}\n{label}\n\n')
  left=right
Path('film.ass').write_text(script)
(out/'minute.srt').write_text(''.join(subs))
if 'text' in sys.argv:quit()
shots=(base.parent/'dist/frames')
for idx,row in enumerate((shots/'join.txt').read_text().splitlines()):
 file=row.split("'")[1];frames=int(subprocess.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','stream=nb_frames','-of','csv=p=0',file]).strip().split(b',')[0])
 cues=[float(l.split()[0]) for l in Path('edit').read_text().splitlines()]
 assert frames==round(24*(cues[idx+1]-cues[idx])),(idx,frames)
subprocess.run(['ffmpeg','-y','-v','error','-filter_threads','2','-threads','2','-f','concat','-safe','0','-i',str(shots/'join.txt'),'-i','mix.wav','-vf','eq=contrast=1.025:saturation=0.98,ass=film.ass,fade=t=in:d=.28,fade=t=out:st=186.5:d=1.5'.replace('d=.28','d=0.28'),'-c:v','libx264','-threads','3','-crf','17','-preset','veryfast','-g','48','-pix_fmt','yuv420p','-c:a','aac','-ar','48000','-b:a','160k','-movflags','+faststart','-metadata','title=等一分钟',str(out/'minute.mp4')],check=True)
