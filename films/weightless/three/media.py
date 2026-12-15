"""Make a silent, fast-seek offline reference and device-independent material/camera stills."""
from pathlib import Path
import subprocess,sys
from PIL import Image
film,out,site=map(Path,sys.argv[1:4])
subprocess.run(['ffmpeg','-v','error','-y','-ss','6','-i',str(film),'-an','-vf','scale=360:640:flags=lanczos','-frames:v','180','-c:v','libx264','-profile:v','main','-level','3.1','-pix_fmt','yuv420p','-preset','fast','-crf','21','-g','6','-keyint_min','6','-sc_threshold','0','-movflags','+faststart','-f','mp4',str(site/'track.dat')],check=True)
for sc in ('alps','dunes','reef'):
    for mode in ('orbit','base','30'):
        im=Image.open(out/f'{sc}-{mode}.png').convert('RGB')
        im.save(site/f'{sc}-{mode}.webp',quality=94,method=5)
