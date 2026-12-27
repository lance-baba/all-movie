from pathlib import Path
import json,argparse
from . import pose,FPS,DURATION,ROOT
from lib.hand_motion.__main__ import encode

def export():
    def frame(i):
        p=pose(i/FPS)
        for side in ['left','right']:
            p[side]['arm']=vars(p[side]['arm'])
        return p
    return dict(action='BP-001',fps=FPS,duration=DURATION,position='mm',angle='deg',
                credits=(ROOT/'CREDITS.md').read_text(),frames=[frame(i) for i in range(int(FPS*DURATION))])

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--out',required=True,type=Path)
    args=parser.parse_args()
    args.out.write_text(json.dumps(export(),default=encode,allow_nan=False,separators=(',',':'))+'\n')
