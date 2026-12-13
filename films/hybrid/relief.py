"""Reuse the locked regional DEM. Suppress the old expanding ring behind the new key."""
from pathlib import Path
from types import ModuleType
import os,sys
dest=Path(sys.argv[1]).resolve()
os.chdir('../gongga');sys.path.insert(0,str(Path.cwd()))
sys.argv=[sys.argv[0],str(dest),'960']
r=ModuleType('relief')
code=Path('render.py').read_text().replace("Path('world.frag').read_text()",'''Path('world.frag').read_text().replace('base*.54+vec3(.84,.4,.105)*arc','base*.27+vec3(.028,.07,.077)*a.r')''')
exec(compile(code,'relief-engine','exec'),r.__dict__)
import subprocess
for shot,i,d in [(1,6,108),(2,7,96),(3,18,96),(4,23,72)]:
 process=subprocess.Popen(['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','960x480','-r','24','-i','-','-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13','-pix_fmt','yuv420p','-vf','scale=out_color_matrix=bt709','-colorspace','bt709',str(dest/f'M{shot}.mp4')],stdin=subprocess.PIPE)
 for j in range(d):
  t=r.shots[i]['start']+(j+.5)/24
  if i==18:t+=.45
  process.stdin.write(r.frame(i,t))
 process.stdin.close();assert process.wait()==0
 print('relief',shot,flush=True)
