"""Internal 1:1 pairs. Inputs have to match both recorded RGB manifests."""
from pathlib import Path
from changes import BASE,root
from PIL import Image
import json, sys, hashlib, subprocess

def compare(old,new,out):
    previous=json.loads(subprocess.check_output(
        ['git','show',BASE+':lab/heaven/pose-check.json'],cwd=root))
    current=json.loads(Path(__file__).with_name('pose-check.json').read_text())
    boxes={'214':(650,0,1600,430),'220':(492,0,1092,275),
           '235':(342,0,1047,425),'242':(0,0,855,475),'244':(0,0,735,390)}
    out.mkdir(exist_ok=False,parents=True)
    for key,box in boxes.items():
        w,h=box[2]-box[0],box[3]-box[1]
        pair=Image.new('RGB',(w,2*h))
        for y,folder,record in [(0,old,previous),(h,new,current)]:
            with Image.open(folder/(key+'.png')) as im:
                if im.size!=(1600,900) or im.mode!='RGB' or hashlib.sha256(im.tobytes()).hexdigest()!=record[key]:
                    raise ValueError('unverified input '+str(folder)+' '+key)
                pair.paste(im.crop(box),(0,y))
        pair.save(out/(key+'.png'))
    print('HOLD: internal, prior above, current below. No submission.')
if __name__=='__main__':
    compare(*map(Path,sys.argv[1:]))
    sys.exit(3)
