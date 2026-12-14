"""Check the archived 1.7 preview evidence. This entry point never clears release."""
from pathlib import Path
import argparse,json,subprocess,sys
from gate import sha,need
repo=Path(__file__).resolve().parents[2]

def check(project,video=None):
    film=project.resolve()
    need(film==repo/'films/three-horns','no registered RC adapter')
    def run(*args):
        subprocess.run([sys.executable,*args],cwd=repo,check=True)
    for scene in ('carriage','haiyan','ignition','haiyan-motion'):
        run('skills/cinematic/gate.py','lab/'+scene,'art' if scene in ('carriage','haiyan') else 'plan')
    run('lib/actions/archive.py','check',film)
    run(film/'verify.py')
    folder=film/'review'
    def read(name):return json.loads((folder/name).read_text())
    inspection=read('inspection.json')
    result=read('results.json')
    need(result['video']==inspection['video'] and inspection['scope']=='technical preview','different cut')
    for name in ('results.json','browser.json'):
        need(sha(folder/name)==inspection['evidence'][name],'stale review '+name)
    for i,shot in enumerate(inspection['shots']):
        need(shot['id']==i and shot['ok'] is True and shot['observation'].strip(),'inspection')
    need(len(inspection['shots'])==6,'review coverage')
    need(read('browser.json')==[[w,15.5,1,1280,640,372,0,None] for w in (390,1280)],'playback')
    if video:
        need(sha(video)==result['video'] and video.stat().st_size==result['bytes'],'changed video')
        subprocess.run(['ffmpeg','-v','error','-xerror','-i',video,'-f','null','-'],check=True)
    print('PASS RC technical preview, '+('file decoded' if video else 'records only')+'; no release')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('project',type=Path)
    p.add_argument('--video',type=Path)
    args=p.parse_args()
    try:check(args.project,args.video)
    except (KeyError,TypeError,ValueError,OSError,subprocess.CalledProcessError) as e:
        sys.exit('HOLD '+str(e))
