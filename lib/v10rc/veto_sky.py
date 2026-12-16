"""Content-based rejection for the four previously rejected views, independent of filenames."""
from sky import LAB,read,need

def rejected(images):
    archive=read(LAB/'qa/proof.json')['images']
    veto={data[2]:name for name,data in archive.items() if name.endswith('-hero.png')}
    need(len(veto)==4,'missing negative controls')
    return sorted({veto[item[2]] for item in images.values() if item[2] in veto})

def enforce(folder,command):
    held=rejected(read(folder/'proof.json')['images'])
    if held:
        reason='previously rejected RGB: '+', '.join(held)+' (lab/sky-gate/qa/review.json)'
        if command=='submit':raise ValueError(reason)
        print('VISUAL HOLD',reason)
