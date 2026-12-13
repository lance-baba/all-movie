"""Stage Pages locally only. Does not push."""
from pathlib import Path
import json, shutil, zipfile
from PIL import Image
from lighting import out, labels, evaluate
site=out/'site'
site.mkdir(exist_ok=True)
stats={s:evaluate(s) for s in ['garage','tunnel','bridge']}
for name in ['index.html','light.html']:
    shutil.copyfile(out/'index.html',site/name)
shutil.copyfile(out/'motion.webp',site/'motion.webp')
template=Path(__file__).with_name('compare.html').read_text()
(site/'compare.html').write_text(template.replace('@stats',json.dumps(stats)))
with zipfile.ZipFile(site/'evidence.zip','w',compression=zipfile.ZIP_DEFLATED) as z:
    for s in stats:
        for k in labels.values():
            p=out/f'{s}-{k}.png'
            z.write(p,p.name)
            if k!='repeat':
                with Image.open(p) as im:
                    im.convert('RGB').crop((240,140,720,300)).save(site/p.name)
        for suffix in ['.json','-evidence.json']:
            z.write(out/(s+suffix),s+suffix)
        for tag in ['normal','normalOff','close','wide','rear','first','firstOff','moved','movedOff']:
            with Image.open(out/f'{s}-{tag}.png') as im:
                im.convert('RGB').save(site/f'{s}-{tag}.webp',lossless=tag not in ['wide','close','rear'],quality=90,method=2)
