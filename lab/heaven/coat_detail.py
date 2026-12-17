"""Fixed display-space crops to accompany visual judgement. No release gate."""
from pathlib import Path
from PIL import Image
import numpy as np
import json,sys,hashlib,subprocess
from changes import root,BASE
def measure(folder,manifest):
    output={}
    for frame,region,box in [(220,'cheek',(765,116,922,242)),(235,'armpit',(565,164,707,223)),
                             (242,'light',(26,255,191,329)),(244,'flank',(320,95,455,170))]:
        with Image.open(folder/f'{frame}.png') as im:
            if im.size!=(1600,900) or im.mode!='RGB' or hashlib.sha256(im.tobytes()).hexdigest()!=manifest[str(frame)]:
                raise ValueError('unverified crop')
            y=np.array(im.crop(box))@np.array([.2126,.7152,.0722])
        output[f'{frame}-{region}']=np.percentile(y,[5,50,95,99]).round(2).tolist()
    return output
if __name__=='__main__':
    old=json.loads(subprocess.check_output(['git','show',BASE+':lab/heaven/pose-check.json'],cwd=root))
    new=json.loads(Path(__file__).with_name('pose-check.json').read_text())
    print(json.dumps(dict(percentiles=[5,50,95,99],before=measure(Path(sys.argv[1]),old),
                          after=measure(Path(sys.argv[2]),new)),indent=2))
