"""Pack CC0 Poly Haven inputs as diffuse and tangent normal XY/roughness maps."""
from pathlib import Path
import hashlib,json,sys
from PIL import Image
from PIL.Image import Resampling
root=Path(__file__).parent/'maps'
source=Path(sys.argv[1])
records={}
for alias,name in [('lime','damaged_plaster'),('floor','concrete_floor_damaged_01'),('blue','blue_plaster_weathered'),('iron','rusty_painted_metal')]:
    images={}
    for layer in ('diff','rough','nor_gl'):
        f=source/f'{name}_{layer}_1k.jpg'
        records[f.name]=dict(url=f'https://dl.polyhaven.org/file/ph-assets/Textures/jpg/1k/{name}/{f.name}',sha256=hashlib.sha256(f.read_bytes()).hexdigest())
        images[layer]=Image.open(f).convert('RGB')
    images['diff'].resize((768,768),Resampling.LANCZOS).save(root/f'{alias}.webp',quality=85)
    n=images['nor_gl']
    Image.merge('RGB',(*n.split()[:2],images['rough'].convert('L'))).resize((512,512),Resampling.LANCZOS).save(root/f'{alias}-nr.webp',quality=88)
(root/'sources.json').write_text(json.dumps(records,indent=2)+'\n')
