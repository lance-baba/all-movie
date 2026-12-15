"""Public command for V10 camera trials. Never grants release or library status."""
import argparse,re,platform
from prepare import *
TRIAL=HERE/'trial.json'

def integrity():
    info=read(HERE/'lock.json')
    need(info['status']=='candidate' and info['version']=='10-rc1','version')
    for name,digest in info['sources'].items():
        need(sha(ROOT/name)==digest,'changed source '+name)
    return sha(HERE/'lock.json')

def doctor_info():
    print('Repository:',ROOT,'V10 RC1',platform.machine(),flush=True)
    integrity()
    doctor()
    print('Toolchain:',sp.check_output(['g++','-dumpfullversion'],text=True).strip(),
          sp.check_output(['node','-v'],text=True).strip(),flush=True)
    print('PASS dependencies and source gates. Run demo to test actual rendering.')
def build(cache):
    from compile import adapters
    from shoot import verify_build
    cold(cache)
    adapters(cache)
    verify_build(cache)
    print('PASS fresh build',cache)
def launch(profile,track,fps,cache,out):
    from shoot import batch,receipt,plan
    plan(profile,track,fps)
    need(not out.exists(),'use fresh output')
    calibrating=sha(profile)==sha(TRIAL) and track=='preview'
    if not calibrating:
        from shoot import audit
        probe=read(cache/'calibration-run.json')
        tested=Path(probe['path'])
        need(probe['receipt']==sha(tested/'receipt.json'),'changed calibration')
        audit(TRIAL,'preview',12,tested)
    batch(profile,track,fps,cache,out)
    entry=receipt(profile,track,fps,out)
    if calibrating:
        write(cache/'calibration-run.json',dict(path=str(out),receipt=sha(out/'receipt.json')))
    print('PASS technical only',out/'trial.mp4',entry['rgb'])
def new_study(name):
    # Never import approval, evidence, lock files or a previous project's report.
    need(re.fullmatch('[a-z][a-z0-9-]{1,48}',name),'invalid new study name')
    d=LAB/name
    d.mkdir()
    for f in ['profile.json','letters.py','main.cpp','shoot.py','pack.py','scene.h']:
        shutil.copyfile(LAB/'carriage'/f,d/f)
    prefix='../../lib/v10rc/coach/'
    scene=d/'scene.h'
    scene.write_text(scene.read_text().replace(prefix+'yards.h','yards.h'))
    for f in ('yards.h','facade.h'):shutil.copyfile(ROOT/'lib/v10rc/coach'/f,d/f)
    (d/'WORKSHEET.md').write_text((HERE/'STUDY.md').read_text().replace('@NAME@',name))
    (d/'REVIEW.md').write_text('# 待审\n')
    print('NEW unapproved layout. Edit',d/'WORKSHEET.md')
def layout(name,temp):
    need(re.fullmatch('[a-z][a-z0-9-]{1,48}',name),'study name')
    d=LAB/name
    need((d/'yards.h').is_file() and not (d/'review').exists(),'fresh layout study only')
    need(not temp.exists(),'never overwrite an earlier study')
    need(not (d/'lock.json').exists(),'use a fresh layout to change a locked study')
    python('shoot.py','lock',wd=d)
    python('shoot.py','test','harbor','court',wd=d,D=str(temp),W='640',S='2')
    print('INTERNAL framing tests only, no still or motion approval:',temp)
def main():
    cli=argparse.ArgumentParser(description=__doc__)
    subs=cli.add_subparsers(dest='command',required=True)
    subs.add_parser('doctor')
    subs.add_parser('verify')
    for command in ['prepare','demo']:
        subs.add_parser(command).add_argument('destination',type=Path)
    for command in ['new-study','layout']:
        p=subs.add_parser(command)
        p.add_argument('name')
        if command=='layout':p.add_argument('destination',type=Path)
    for command in ['plan','shoot','check']:
        p=subs.add_parser(command)
        p.add_argument('profile',type=Path)
        p.add_argument('track',choices=['preview','production'])
        p.add_argument('--fps',type=int)
        if command=='shoot':p.add_argument('--cache',required=True,type=Path)
        if command!='plan':p.add_argument('--out',required=True,type=Path)
    a=cli.parse_args()
    if a.command=='doctor':return doctor_info()
    integrity()
    if a.command=='new-study':return new_study(a.name)
    if a.command=='layout':return layout(a.name,a.destination.resolve())
    if a.command=='prepare':return build(a.destination.resolve())
    if a.command=='demo':
        root=a.destination.resolve()
        root.mkdir(parents=True)
        build(root/'cache')
        launch(TRIAL,'preview',12,root/'cache',root/'preview')
        return
    from shoot import plan,audit
    if a.command=='verify':
        from evidence import verify_archive
        return verify_archive()
    if a.command=='plan':
        print(json.dumps(plan(a.profile,a.track,a.fps),indent=2))
    elif a.command=='shoot':
        launch(a.profile,a.track,a.fps,a.cache.resolve(),a.out.resolve())
    elif a.command=='check':
        e=audit(a.profile,a.track,a.fps,a.out.resolve())
        print('PASS technical only',e['rgb'])
if __name__=='__main__':
    try:main()
    except (KeyError,TypeError,IndexError,ValueError,OSError,ImportError,sp.CalledProcessError) as e:
        sys.exit('HOLD V10: '+str(e)+'\nSee lib/v10/README.md. Keep original hashes. Do not switch to a proxy renderer.')
