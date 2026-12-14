"""Local, bounded repair experiment. No publishing, approval or edits to the master."""
from pathlib import Path
import os,sys,subprocess as sp,json,shutil,tempfile,argparse
HERE=Path(__file__).resolve().parent
LIB=HERE.parent
ROOT=LIB.parents[1]
MASTER=ROOT/'lab/triad'
sys.path.insert(0,str(LIB))
from studio import sha,read,need

def patch(src,old,new):
    need(src.count(old)==1,'unexpected source '+old[:40])
    return src.replace(old,new)

def generate(p,fix):
    for name in ['letters.py','shoot.py','pack.py','WORKSHEET.md','REVIEW.md','index.html']:
        shutil.copyfile(MASTER/name,p/name)
    (p/'WORKSHEET.md').write_text((p/'WORKSHEET.md').read_text()+'\n雨街内部诊断。保持原机位、灯光曝光、采样与尺度。检查轮胎接地、顶棚拱度、重复灯箱和积水范围。禁止外发。\n')
    (p/'REVIEW.md').write_text('内部试验，未获送审或艺术批准。\n')
    cfg=read(MASTER/'profile.json')
    cfg['sets']={'rain':2}
    (p/'profile.json').write_text(json.dumps(cfg,indent=2)+'\n')
    main=patch((MASTER/'main.cpp').read_text(),'int main(', '#include "inspect.h"\nint main(')
    main=patch(main,'if(argc==2)', 'if(argc==3){inspectStreet();return 0;}\n if(argc==2)')
    shutil.copyfile(HERE/'inspect.h',p/'inspect.h')
    scene=patch((MASTER/'scene.h').read_text(),'../../lib/v10rc/rain.h','city.h')
    city=(LIB/'rain.h').read_text()
    if 'coachwork' in fix:
        a=city.index('void taxi(')
        b=city.index('void rainCity(')
        city=city[:a]+(HERE/'sedan.h').read_text()+'\n'+city[b:]
    if 'storefront' in fix:
        a=city.index(' box({0,3.28')
        b=city.index(' M fabric=',a)
        city=city[:a]+(HERE/'shop.inc').read_text()+'\n'+city[b:]
        city=patch(city,"if((j+s)%3&&j!=1){","if((j+s)%3&&j!=1&&era>.26){")
        city=patch(city,"w=R(1.48,2.69)","w=R(1.19,2.37)")
        city=patch(city,"M(tint[(choice+2)%4]*.46,LIGHT)","M(mix(tint[(choice+2)%4],V(3.1,2.41,1.8),.41f)*(.16+.26*era),LIGHT)")
        city=patch(city,"M(V(1.66,.067,.017),LIGHT)","M(V(1.16,.058,.013)*(.68+.26*cosf(i*1.453)),LIGHT)")
    if 'coat' in fix:
        optics=patch((LIB/'optics.h').read_text(),' if(h.mat.k==LIGHT)return c;', " if(h.mat.k==LIGHT)return c;\n"+(HERE/'coat.inc').read_text())
        optics=patch(optics,'c=c+base*b.mat.c*.61','c=c+base*b.mat.c*(h.mat.k==CHASSIS?.11f:.61f)')
        cam=patch((LIB/'camera.h').read_text(),'#include "weather.h"', '#include "../../lib/v10rc/weather.h"')
        (p/'optics.h').write_text(optics)
        (p/'camera.h').write_text(cam)
        main=patch(main,'../../lib/v10rc/camera.h','camera.h')
    if 'drainage' in fix:
        material=patch((LIB/'materials.h').read_text(),'if(street)depth=.34+.66*depth;', (HERE/'road.inc').read_text())
        (p/'paving.h').write_text(material)
        main=patch(main,'../../lib/v10rc/materials.h','paving.h')
    (p/'main.cpp').write_text(main)
    (p/'scene.h').write_text(scene)
    (p/'city.h').write_text(city)
    sp.run([sys.executable,'shoot.py','lock'],cwd=p,check=True)

def run(p,cache,full=False):
    env=dict(os.environ,D=str(cache),SITE=str(cache.parent/'internal-only'),W='512',S='3')
    args=['capture'] if full else ['test','rain']
    sp.run([sys.executable,'shoot.py',*args],cwd=p,env=env,check=True)
    wd=cache/'2'
    geo=json.loads(sp.check_output([cache/'lens','2','inspect'],cwd=wd))
    if not full:
        (wd/'hero.ppm').rename(wd/'on.ppm')
        for key,mask,side in [('reflection',1,0),('side',0,1)]:
            sp.run([cache/'lens','2','512','3',key+'.ppm',str(mask),str(side)],cwd=wd,check=True)
    return geo

from checks import problems,response,cast

def measure(cache,geo):
    wd=cache/'2'
    obs=dict(**geo,blue_patch=cast(wd/'on.ppm'),reflection_area=response(wd/'on.ppm',wd/'reflection.ppm'))
    return dict(observations=obs,issues=problems(obs),
        inputs={k:sha(wd/k) for k in ['mesh.bin','volume.bin','volume.cfg','side.ppm','on.ppm','reflection.ppm']})

def save(p,obj):
    p.write_text(json.dumps(obj,sort_keys=True,indent=2)+'\n')

def iterate(dst,full):
    dst.mkdir(parents=True,exist_ok=False)
    used=set()
    rows=[]
    for i in range(3):
        cache=dst/str(i)/'cache'
        with tempfile.TemporaryDirectory(prefix='.street-local-',dir=ROOT/'lab') as t:
            study=Path(t)
            generate(study,used)
            row=measure(cache,run(study,cache))
            row['applied']=sorted(used)
            if i==0:
                ref=read(MASTER/'review/render.json')['sets']['rain']
                for f,h in row['inputs'].items():
                    need(h==ref[f.removesuffix('.ppm')],'different control from negative master '+f)
            rows.append(row)
            save(dst/'attempts.json',rows)
            print(row['observations'],row['issues'],flush=True)
            if not row['issues']:break
            additions=set(row['issues'])-used
            need(additions,'no progress, return to author')
            used.update(additions)
    need(not row['issues'],'repair limit')
    if full:
        # Keep unapproved frames on this machine. Output lives next to its source
        # for the original relative includes and gate to resolve.
        p=Path(tempfile.mkdtemp(prefix='.street-local-',dir=ROOT/'lab'))
        print('Local project',p,flush=True)
        generate(p,used)
        cache=dst/'full/cache'
        final=measure(cache,run(p,cache,True))
        need(not final['issues'] and final['inputs']==row['inputs'],'drift during final capture')
        from studio import check_source
        cfg,rec,proof=check_source(p)
        audit=dict(proof=proof,attempts=rows,full=final)
        save(p/'review/street.json',audit)
        save(dst/'audit.json',audit)
        import screen
        screen.assess(p,cfg,rec,proof)
    print('Internal inspection only. No approval or upload.')

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('output',type=Path)
    ap.add_argument('--full',action='store_true')
    args=ap.parse_args()
    try:iterate(args.output.resolve(),args.full)
    except (ValueError,KeyError,TypeError,OSError,sp.CalledProcessError) as e:
        sys.exit('HOLD '+str(e))
