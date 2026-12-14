"""Verify the actual candidate, never issue a studio signature."""
from car import *
from gate import verify_attempts
from motion import review,issues_for
files=['profile.json','verify.py','index.html','play.py','refine.py','reflection.inc','build.py','car.py','ship.py','motion.py','sound.py','cut.py','review/build.json',
           '../../lib/c17/gate.py','../../lab/ignition/lock.json','../../lab/haiyan-motion/lock.json','../../lib/tiers/kernel.json']
def validate(d,report):
    profile=json.loads((here/'profile.json').read_text())
    need(report['status']=='technical preview' and set(report['inputs'])==set(files),'scope')
    need(profile['cuts']==[[0,59],[60,119],[120,191],[192,239],[240,311],[312,371]],'cut drift')
    need(len(report['shots'])==5,'shot count')
    for k,record in enumerate(report['shots']):
        a,b=profile['cuts'][k];n=b-a+1
        targets={0,(n-1)//2,n-1,profile['shots'][k]['peak']}
        if k==2:targets.update([29,47])
        if k==4:
            targets.add(55)
            levels=['single','sprint','quality','master']
            limits=[32.9,2,27,6]
        else:
            levels=['1raw','1taa','2taa','2mix','3mix','7raw']
            limits=[28,6,25,8]
        tier=verify_attempts(record,levels,targets,limits,lambda state:issues_for(state,k))
        need(record['shot']==k and record['movie']==f'{k}-{tier}.mp4','wrong file')
        if k==4 and tier=='sprint':need(record['runs']['matches']==72,'unbound exception')
        if k==2:need(record['attempts'][-1]['motion']['flash']==[13,22,39,48],'two flashes')
        if d:
            p=d/record['movie']
            need(sha(p)==record['hash'],'take hash')
            state,errors=review(p,n,k)
            need(not errors and state==record['attempts'][-1]['motion'],'motion drift')
    for name,h in report['inputs'].items():
        need(sha(here/name)==h,'changed '+name)
    if not d:return
    p=d/'three.mp4'
    info=json.loads(sp.check_output(['ffprobe','-v','error','-of','json','-show_streams',p]))['streams']
    v,s=info
    need((v['codec_name'],v['width'],v['height'],v['avg_frame_rate'],int(v['nb_frames']),float(v['duration']))==
         ('h264',1280,640,'24/1',372,15.5),'delivery')
    need(s['codec_name']=='aac' and s['channels']==2 and abs(float(s['duration'])-15.5)<.025,'audio')
    need(sha(p)==report['video'],'master changed')
    raw=sp.check_output(['ffmpeg','-v','error','-xerror','-i',p,'-an','-vf','scale=320:160','-pix_fmt','gray','-f','rawvideo','-'])
    y=np.frombuffer(raw,np.uint8).reshape(372,160,320).astype(np.float32)
    need(min(y[:312].mean((1,2)))>10,'black flash')
    lamp=(y[120:192,30:141,60:280]>215).sum((1,2))
    lit=np.flatnonzero(lamp>1000)
    groups=np.split(lit,np.where(np.diff(lit)>1)[0]+1)
    need(len(groups)==2 and min(map(len,groups))>=7,'lamp count')
    pcm=sp.check_output(['ffmpeg','-v','error','-i',p,'-vn','-ac','1','-ar','48000','-f','f32le','-'])
    x=np.frombuffer(pcm,np.float32)
    def tone(t):
        part=x[int(t*48000):int(t*48000)+7200]
        return float(abs(np.exp(-2j*np.pi*110*np.arange(len(part))/48000)@part)/len(part))
    tones=[tone(t) for t in [10.28,11.20,12.21]]
    gaps=[tone(t) for t in [9.82,10.83,11.74]]
    need(min(tones)>max(gaps)*3,'horn count')
    print('flashes',[(int(g[0]),int(g[-1])) for g in groups], 'horn/gap',round(min(tones)/max(gaps),2))
def package(d):
    records=[json.loads((d/f'{k}.json').read_text()) for k in range(5)]
    report=dict(status='technical preview',video=sha(d/'three.mp4'),bytes=(d/'three.mp4').stat().st_size,
                inputs={name:sha(here/name) for name in files},shots=records)
    validate(d,report)
    save(d/'results.json',report)
if __name__=='__main__':
    if len(sys.argv)==2:package(Path(sys.argv[1]).resolve())
    else:validate(None,json.loads((here/'review/results.json').read_text()))
    print('PASS RC evidence only')
