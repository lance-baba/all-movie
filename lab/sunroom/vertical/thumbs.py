from pathlib import Path
from PIL import Image,ImageOps
Path("thumb").mkdir(exist_ok=True)
for p in Path("views").glob('*.jpg'):
 if p.stem=='sphere':continue
 im=Image.open(p)
 ImageOps.fit(im,(336,188),method=Image.Resampling.LANCZOS).save(Path('thumb')/p.name,quality=90)
