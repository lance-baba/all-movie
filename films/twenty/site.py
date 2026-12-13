from pathlib import Path
from render import title,cut
import sys,shutil,subprocess,json
src=Path(sys.argv[1])
site=Path(sys.argv[2])
(site/'assets').mkdir(exist_ok=True,parents=True)
(site/'type').mkdir(exist_ok=True)
for file in ['assets/gongga.bin','assets/vapor.png','index.html','play.js','land.vert','land.frag','lens.vert','lens.frag']:shutil.copy(file,site/file)
for i in {s[1] for s in cut['shots'] if s[1]>=10}:shutil.copy(f'assets/{i}.webp',site/'assets')
for i,line in enumerate(cut['lines']):
 img=title(line[2],8,line[3]if len(line)>3 else 'text')
 box=img.getbbox()
 img.crop(box).save(site/f'type/{i}.webp',lossless=True)
 line.append(box)
(site/'movie.json').write_text(json.dumps(cut,ensure_ascii=False))
shutil.copy(src/'twenty.mp4',site/'twenty.mp4')
subprocess.run(['ffmpeg','-y','-v','error','-i',str(src/'twenty.mp4'),'-vn','-c:a','copy','-movflags','+faststart',str(site/'sound.m4a')],check=True)
subprocess.run(['ffmpeg','-y','-v','error','-ss','10.3','-i',str(src/'twenty.mp4'),'-frames:v','1','-quality','95',str(site/'cover.webp')],check=True)
