"""Recompile the three controls in temporary directories. Never edit a frozen scene."""
from pathlib import Path
import os, sys, json, shutil, hashlib, subprocess as sp, tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]

def sha(p):
    with p.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()

def replace(path, old, new):
    text = path.read_text()
    if text.count(old) != 1:
        raise ValueError("unexpected adapter source " + old)
    path.write_text(text.replace(old, new))

def adapt(src, case):
    # Face offsets in the *exported* stream, with the same skip as engine.h.
    main = src/'main.cpp'
    replace(main, '#include "scene.h"', '''
void mark(const char *key){
    size_t n=0;
    for(auto m:sets[0].mat) if(m.k!=LEAF && m.k!=WATER) ++n;
    fprintf(stderr,"SPAN %s %zu\\n",key,n);
}
#include "scene.h"''')
    if case=='haiyan':
        replace(src/'scene.h','shell();gantries();house();bay();',
                'shell();mark("shell");gantries();house();mark("ship");bay();')
        return
    replace(src/'vessel.h','hull();sea(-1.412);','hull();mark("ship");sea(-1.412);')
    jetty = src/'jetty.h'
    if case=='split':
        for h in ('crew.h','fabric.h'):
            shutil.copy(HERE/h,src/h)
        jetty.write_text('#include "crew.h"\nvoid hawser('+jetty.read_text().split('void hawser(',1)[1])
        replace(src/'maritime.h','#include "spray.h"','#include "spray.h"\n#include "fabric.h"')
        replace(src/'maritime.h','if(k==IRONPLATE||', 'if(k==RAINWEAR && !(flags&2)) rainwear(p,c,n);\n if(k==IRONPLATE||')
        replace(src/'maritime.h','k==IRONPLATE?.67f','(k==IRONPLATE||k==RAINWEAR)?.67f')
    replace(jetty,' watchman({.588',' mark("start");watchman({.588')
    replace(jetty,' watchman({2.694',' mark("signal");watchman({2.694')
    replace(jetty,' life({-3.741',' mark("radio");life({-3.741')
    # Fault injection is only compiled in the scratch copy, never in the reference.
    replace(src/'maritime.h','if(k==IRONPLATE){','if(k==IRONPLATE){if(flags&256)c=c*.65f;')

def build(case, dest):
    lab = ROOT/'lab'
    original = lab/('haiyan' if case=='haiyan' else 'ferry')
    lib = ROOT/'lib/cinema'
    dest.mkdir()
    with tempfile.TemporaryDirectory(dir=lab, prefix='.control-') as td:
        src=Path(td)
        for p in [*original.glob('*.h'),original/'letters.py',original/'main.cpp']:
            shutil.copy(p,src/p.name)
        adapt(src,case)
        ref=(lab/'understory/light.h').read_text()
        (dest/'diffuse.inc').write_text(ref[ref.index('float lum('):ref.index('void expose(')])
        sp.run([sys.executable,lib/'build.py'],cwd=src,env=dict(os.environ,D=str(dest)),check=True)
    records=json.loads((original/'review/render.json').read_text())
    for key in ('tracer','letters'):
        if sha(dest/('tracer.h' if key=='tracer' else key)) != records[key]:
            raise ValueError('changed '+key)
    for sid, name in ([(5,'haiyan')] if case=='haiyan' else [(4,'quay')]+([(5,'ferry')] if case=='original' else [])):
        d=dest/str(sid)
        d.mkdir()
        def run(*args,**kw):
            return sp.run([dest/'lens',str(sid),*map(str,args)],cwd=d,check=True,**kw)
        result=run(capture_output=True,text=True)
        spans={line.split()[1]:int(line.split()[2]) for line in result.stderr.splitlines() if line.startswith('SPAN ')}
        (d/'offsets.json').write_text(json.dumps(spans))
        print(case,name,spans,flush=True)
        sp.run(['node',lib/'bake.mjs'],cwd=d,check=True)
        ref=records['sets'][name]
        for key in ('mesh.bin','volume.cfg','volume.bin'):
            if sha(d/key)!=ref[key]:
                raise ValueError('changed '+case+'/'+key)
        width=640 if case=='haiyan' else 512
        for key,mask in [('on',0),('side',0)]+([('fault',256)] if sid==4 else []):
            run(width,3,key+'.ppm',mask,int(key=='side'))
            print(case,name,key,sha(d/(key+'.ppm'))[:12],flush=True)

sys.path.insert(0,str(HERE.parent))
from quality import guard as g
from quality.shapes import measure,validate
import numpy as np
from PIL import Image

def render_all(root):
    for case in ('original','split','haiyan'):
        build(case,root/case)
        if case=='original':
            continue
        sid=5 if case=='haiyan' else 4
        wd=root/case/str(sid)
        for tag,flag in [('hero',0),('reflection',1),('surface',2),('occlusion',4),
                         ('bounce',8),('air',16),('lamps',32),('rain',128)]:
            w,n=(1600,7) if tag=='hero' else (640 if sid==5 else 512,3)
            sp.run([wd.parent/'lens',str(sid),str(w),str(n),tag+'.ppm',str(flag),'0'],cwd=wd,check=True)

def pixels(path):
    with Image.open(path) as im:
        return np.asarray(im.convert('RGB'),dtype=np.int16)

def effect(path,rect):
    x,y,r,b=rect
    diff=np.abs(pixels(path/'on.ppm')-pixels(path/'fault.ppm'))
    return round(float(diff[y:b,x:r].mean()),5)

def report(root):
    """Read the actual bake outputs and rendered buffers, not the release manifest alone."""
    assets=g.read(HERE/'assets.json')
    doc={'inputs':g.inputs(),'objects':{}}
    for key,item in assets.items():
        pos=item['role']=='reference'
        scene=item['scene']
        case='split' if scene=='quay' else 'haiyan' if scene=='haiyan' else 'original'
        wd=root/case/('4' if scene=='quay' else '5')
        src=ROOT/item['study']/'review'
        rec=g.read(src/'render.json')['sets'][scene]
        for k in ('mesh.bin','volume.bin','volume.cfg'):
            g.need(sha(wd/k)==rec[k],'bake drift '+key)
        mesh=np.memmap(wd/'mesh.bin',mode='r',dtype='<f4').reshape(-1,3,10)
        offsets=g.read(wd/'offsets.json')
        interval={'signal-v1':('start','signal'),'radio-v1':('signal','radio')}.get(key)
        faces=[offsets[k] for k in interval] if interval else [0,offsets['ship']]
        g.need(faces==item['spec']['faces'],'different exported interval')
        observed,_=measure(mesh,item['spec'])
        g.need(observed==item['observed'],'object drift '+key)
        if pos:
            validate(observed,item['spec'])
        else:
            try:
                validate(observed,item['spec'])
            except ValueError as err:
                if 'box-like' not in str(err):
                    raise
            else:
                raise ValueError('negative shape accepted')
        row=doc['objects'][key]=dict(result='retained' if pos else 'rejected',
            geometry=observed['geometry'],mesh=sha(wd/'mesh.bin'))
        views=g.VIEWS if pos else ('on','side')
        for view in views:
            if view=='phone':
                continue
            row[view]=sha(wd/(view+'.ppm'))
            expected=item.get('isolated',{}).get(view,rec[view])
            g.need(row[view]==expected,'render drift '+key+'/'+view)
            if view in item.get('isolated',{}):
                delta=np.abs(pixels(wd/(view+'.ppm'))-pixels(src/('quay-'+view+'.webp')))
                g.need(delta.max()<=1 and (delta>0).sum()<=1,'reference drift '+view)
        if scene=='quay':
            before=root/'original/4'
            for tag in ('on','side'):
                g.need(sha(before/(tag+'.ppm'))==rec[tag],'invalid comparison '+tag)
            mask=item['coat_rect']
            row['shared_mae']=effect(before,mask)
            row['split_mae']=effect(wd,mask)
            g.need(row['shared_mae']>2 and row['split_mae']<.5,'raincoat regression')
            # An unchanged background could otherwise pass a disabled fault.
            for run in (before,wd):
                g.need(effect(run,[96,107,160,143])>2,'fault not active')
            delta=np.abs(pixels(wd/'hero.ppm')-pixels(src/'quay-hero.webp'))
            row['delta']=dict(max=int(delta.max()),changed_channels=int((delta>0).sum()))
            g.need(row['hero']==item['isolated']['hero'] and delta.max()<=1 and
                   (delta>0).sum()<=1,'crew outside reviewed bounds')
    return doc

if __name__=='__main__':
    import argparse
    parser=argparse.ArgumentParser()
    parser.add_argument('--study',type=Path)
    args=parser.parse_args()
    try:
        import studio
        if args.study:
            batch=studio.check_source(args.study)[2]
            target=args.study/'review/objects'
            measurements=sha(target/'measured.json')
        with tempfile.TemporaryDirectory() as td:
            render_all(Path(td))
            result=report(Path(td))
            g.need(result==g.read(HERE/'checked.json'),'different regression report')
            _,receipt=g.library()
        if args.study:
            g.need(studio.check_source(args.study)[2]==batch and
                   sha(target/'measured.json')==measurements,'study changed during replay')
            with (target/'recheck.json').open('x') as f:
                json.dump(dict(proof=batch,controls=receipt,measurements=measurements),f,indent=2)
                f.write('\n')
            print('Inspection controls:',[receipt,measurements,sha(target/'recheck.json')])
        print('PASS rejected hull, new ferry, two poses, isolated steel fault')
    except (OSError,ValueError,KeyError,sp.CalledProcessError) as exc:
        sys.exit('HOLD '+str(exc))
