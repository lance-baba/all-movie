from pathlib import Path
import json,subprocess as sp
cuts=json.loads(Path('profile.json').read_text())['cuts']
expr='+'.join('eq(n,%d)'%((s+e)//2) for s,e in cuts)
sp.run(['ffmpeg','-v','error','-y','-threads','3','-i','film.mp4','-vf',f"select='{expr}',scale=288:162,tile=5x18:padding=3:margin=3:color=0x121518",'-frames:v','1','-q:v','2','review/cuts.jpg'],check=True)
