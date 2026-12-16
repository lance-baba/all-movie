"""Internal diagnostic only. No approval or submission is generated."""
import os, sys
from pathlib import Path
from PIL import Image
sys.path.insert(0, 'lib/v10rc')
import screen

root = Path(os.environ['D'])
for n in range(3):
    with Image.open(root/f'still{n}.jpg') as views:
        assert views.size == (990,400)
        front, side, phone = [root/f'{n}-{name}.png' for name in ('front','side','phone')]
        views.crop((0,0,330,400)).save(front)
        views.crop((660,0,990,400)).save(side)
        views.crop((0,0,330,400)).resize((165,200), Image.Resampling.LANCZOS).save(phone)
        errors = screen.screen_images(front,side,phone,[])
        if errors:
            raise ValueError(errors)
        print('distinct view and phone check', n)
frames = [row.split(',')[-1].strip() for row in (root/'frames.txt').read_text().splitlines() if row.startswith('0,')]
print('decoded',len(frames),'unique',len(set(frames)))
assert len(frames)==72 and len(set(frames))>=65
