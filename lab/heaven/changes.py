"""Locate drift outside edited regions. No image export or approval."""
from pathlib import Path
import json
import subprocess
import sys
import numpy as np
from PIL import Image
from review import FRAMES, root, check
from screen import audit
from check_research import verify_source

BASE = '88c4b069b578a6d276aebef732f4533d5e238e93'
# Original 1600x900 sensor coordinates. The first two frames protect the falls.
REGIONS = {
    15: ('water', (860, 540, 1200, 900)),
    96: ('water', (380, 570, 740, 900)),
    124: ('gate', (676, 0, 1150, 400)),
    156: ('ceiling', (140, 0, 1390, 174)),
    214: ('jaw', (642, 242, 879, 423)),
    281: ('bridge', (5, 468, 1203, 758)),
    312: ('wall', (1010, 90, 1600, 615)),
    350: ('wall', (930, 320, 1600, 850)),
    429: ('instrument', (480, 160, 1070, 695)),
    489: ('tree', (836, 0, 1510, 386)),
    556: ('peak', (1120, 200, 1600, 680)),
}

def wall_stats(image):
    # Display-space only. Include foliage/sky in both crops to avoid hand-picked pixels.
    y = image @ np.array([.2126,.7152,.0722])
    edges = np.abs(y[:,4:]-y[:,:-4])
    return ' '.join(f'{x:.1f}' for x in (*np.percentile(y,[10,50,90]), np.percentile(edges,95)))

def compare(old, new):
    proof = json.loads(subprocess.check_output(
        ['git','show', BASE+':lab/heaven/research-check.json'], cwd=root))
    check(audit(old)[0] == proof, 'wrong prior capture')
    batch = audit(new)[0]
    verify_source(batch)
    check(batch['camera'] == proof['camera'], 'changed camera')
    check(set(REGIONS) == set(FRAMES), 'missing inspection region')
    for frame, (name, rect) in REGIONS.items():
        def pixels(folder):
            with Image.open(folder/f'{frame:03}-hero.png') as im:
                return np.asarray(im, dtype=np.int16)
        before, after = pixels(old), pixels(new)
        delta = np.abs(after-before).max(axis=2)
        l,t,r,b = rect
        patch = delta[t:b,l:r]
        # Magnitude is for triage only. A change does not imply improvement.
        print(f'{frame:03} {name:12} region >8: {(patch>8).mean():7.2%}  '
              f'full frame >8: {(delta>8).mean():7.2%}')
        if name == 'wall':
            print('    Y10 Y50 Y90 horizontal_4px_p95:',
                  wall_stats(before[t:b,l:r]), '->', wall_stats(after[t:b,l:r]))
    print('HOLD: inspect the original frames. No automatic visual verdict.')

if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
    sys.exit(3)
