"""A pre-lighting pass, independent of the final image or its rendering controls."""
from pathlib import Path
import argparse
import shutil
import sys
import tempfile
from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from quality import guard as g
from quality.capture import capture

def prepare(study, cache):
    target = study/'forms'
    g.need(not target.exists(), 'do not overwrite a previous shape review')
    with tempfile.TemporaryDirectory(dir=study) as td:
        scratch = Path(td)
        shutil.copy(study/'profile.json', scratch)
        capture(scratch,cache)
        (scratch/'review/objects').rename(target)
    print('Inspect front, side and plan views in',target)
    print('Shape evidence:',g.sha(target/'measured.json'))

def unchanged(study, scene, spec, ref):
    """In-place repair of a layered shot: compare locked pixels, not global averages."""
    origin=g.ROOT/ref['study']/'review'
    for view,rect in spec['protect'].items():
        g.need(view in g.VIEWS, 'unrecognized comparison view')
        old=origin/(ref['scene']+'-'+view+'.webp')
        new=study/'review'/(scene+'-'+view+'.webp')
        with Image.open(old) as a, Image.open(new) as b:
            x,y,r,t=rect
            g.need(a.size==b.size and all(type(v) is int for v in rect)
                   and 0<=x<r<=a.width and 0<=y<t<=a.height,'invalid protected area')
            g.need(a.convert('RGB').crop(rect).tobytes()==b.convert('RGB').crop(rect).tobytes(),
                   'changed protected pixels '+scene+'/'+view)

def review(study, cfg, final=False):
    """The inventory, geometry and orthographic pixels must survive shading."""
    path = study/'forms'
    assets=g.read(g.HERE/'assets.json')
    plans=g.inventory(cfg,None,assets)
    measurement = path/'measured.json'
    report = g.read(measurement)
    decision = g.read(path/'review.json')
    g.need(report['inventory']==g.fingerprint(plans) and report['checker']==g.sha(g.HERE/'shapes.py'),
           'rebuild changed shape plan')
    g.need(decision['measured']==g.sha(measurement) and decision['reviewer'].strip(),
           'no independent shape inspection')
    if final:
        g.need(g.sha(measurement)==g.sha(study/'review/objects/measured.json'),
               'geometry changed after the form pass')
    g.need(set(decision['sets'])==set(plans)==set(report['sets']), 'missing form review')
    for name,items in plans.items():
        feedback=decision['sets'][name]
        objects=report['sets'][name]['objects']
        g.need(set(feedback)==set(items)==set(objects),'incomplete form review '+name)
        for key,spec in items.items():
            obj=objects[key]
            g.validate(obj,spec)
            for asset,ref in assets.items():
                if obj['geometry']==ref['observed']['geometry']:
                    g.need(ref['role']=='reference' and spec.get('reference')==asset,
                           'rejected or undeclared reuse '+asset)
            if spec['mode']!='new':
                ref=assets[spec['reference']]
                g.validate(obj,ref['spec'])
                if spec['mode']=='fixed':
                    g.need(obj==ref['observed'],'protected form changed')
                if 'protect' in spec:
                    g.need('hero' in spec['protect'],'missing master comparison')
                    if final:
                        unchanged(study,name,spec,ref)
            else:
                g.need('protect' not in spec,'region needs a reference')
            g.check_sheet(path/name/(key+'.png'),obj)
            note=feedback[key]
            g.need(note['decision']=='retain' and note['blockers']==[], 'rework shape '+key)
            observations=[note[k].strip() for k in ('outline','scale','use')]
            g.need(all(observations) and len(set(observations))==3, 'unreviewed form '+key)
    return [g.sha(path/'review.json'),g.sha(Path(__file__))]

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('study',type=Path)
    parser.add_argument('--mesh-cache',type=Path)
    args=parser.parse_args()
    try:
        if args.mesh_cache:
            prepare(args.study,args.mesh_cache)
        else:
            print('Form inspection:',review(args.study,g.read(args.study/'profile.json')))
    except (ValueError,TypeError,KeyError,OSError,AttributeError) as error:
        sys.exit('HOLD '+str(error))
