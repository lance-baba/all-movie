"""Diagnostic only. Compare fixed interiors without altering the lighting."""
from pathlib import Path
import hashlib,json,sys
import numpy as np
from PIL import Image

# Chosen on R9 and the initial R10 variant before looking at the correction.
regions=[
    (235,'axilla',(565,164,707,223)),
    (235,'side',(729,31,852,82)),
    (242,'side',(315,61,464,125)),
    (244,'side',(320,95,455,170)),
]
def measure(folder):
    receipt=json.loads((folder/'fingerprints.json').read_text())
    scores={}
    for f,name,box in regions:
        with Image.open(folder/f'{f}.png') as im:
            if im.mode!='RGB' or im.size!=(1600,900) or hashlib.sha256(im.tobytes()).hexdigest()!=receipt[str(f)]:
                raise ValueError(f'bad frame {f}')
            y=np.array(im.crop(box))@np.array([.2126,.7152,.0722])
        edges=np.concatenate([np.abs(y[4:]-y[:-4]).ravel(),np.abs(y[:,4:]-y[:,:-4]).ravel()])
        vals=[*np.percentile(y,[5,50,95]),*np.percentile(edges,[50,95])]
        scores[f'{f}-{name}']=[round(float(x),2) for x in vals]
    return scores

if __name__=='__main__':
    if len(sys.argv)!=4:raise SystemExit('scale_detail.py previous trial correction')
    print(json.dumps({label:measure(Path(folder)) for label,folder in
        zip(('previous','trial','correction'),sys.argv[1:])},indent=2))
