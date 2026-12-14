"""Audit registered evidence, without issuing an artistic or release signature."""
from proofs import case,here,save,RATES
from dual import validate,need,sha
from pathlib import Path
import json,tempfile,subprocess as sp,sys

def verify(video=None):
    for scene,stage in [('summit','art'),('qingling','plan')]:
        sp.run([sys.executable,'skills/cinematic/gate.py','lab/'+scene,stage],cwd=here.parents[1],check=True)
    sp.run([sys.executable,'lib/actions/archive.py','check',here],cwd=here.parents[1],check=True)
    def read(name):return json.loads((here/'review'/name).read_text())
    receipt=read('inspection.json')
    for name,digest in receipt['inputs'].items():need(sha(here/name)==digest,name)
    validate(here/'profile.json','preview',12,read('prev.json'))
    with tempfile.TemporaryDirectory() as tmp:
        for fps in RATES:
            path=Path(tmp)/'profile.json'
            save(path,case(fps))
            validate(path,'production',fps,read(f'test{fps}.json'))
    need(read('browser.json')==dict(index=[20,960,480,240,0,None],clock=[2,960,480,48,0,None],frames=[240,True]),'browser')
    need(len(receipt['observations'])==7 and all(receipt['observations']),'coverage')
    if video:
        need(sha(video)==receipt['site']['six.mp4'],'different published cut')
        v,a=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',video]))['streams']
        need([v['width'],v['height'],int(v['nb_frames']),v['avg_frame_rate']]==[960,480,240,'12/1'],'format')
        need(a['channels']==2 and abs(float(a['duration'])-20)<.025,'sound')
        sp.run(['ffmpeg','-xerror','-v','error','-i',video,'-f','null','-'],check=True)
    print('PASS six, preview and camera trials only')
if __name__=='__main__':verify(Path(sys.argv[1]) if len(sys.argv)>1 else None)
