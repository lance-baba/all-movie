"""Fixed crops on the first frame only. No artistic score."""
import sys
import numpy as np
from PIL import Image

for path in sys.argv[1:]:
    with Image.open(path) as im:
        assert im.size == (800,1200)
        a = np.asarray(im.convert("L"),dtype=float)
    print(path)
    for name,x,y,w,h in [('cheek',464,198,35,23),('forehead',481,154,15,8),
                         ('background',50,40,260,210),('eye',457,172,40,21)]:
        b = a[y:y+h,x:x+w]
        print(name,'mean / std / mean abs horizontal delta',
              *[round(float(n),2) for n in (b.mean(), b.std(), abs(np.diff(b,axis=1)).mean())])
