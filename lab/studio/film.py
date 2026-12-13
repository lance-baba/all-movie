"""Plan, validate and export deterministic chunks under the pinned studio look."""
import argparse,copy,hashlib,json,math
from pathlib import Path
from build import root,profile,out,build

def sha(blob):return hashlib.sha256(blob).hexdigest()
def lock():
    spec=json.loads((root/'lock.json').read_text())
    for path,value in spec['files'].items():
        if sha((root/path).read_bytes())!=value:raise ValueError('look lock mismatch: '+path)
    if spec['profile']!=profile['id']:raise ValueError('profile changed')
    return sha((root/'lock.json').read_bytes())
def validate(plan):
    def check(ok,msg):
        if not ok:raise ValueError(msg)
    def string(x):return isinstance(x,str) and len(x.strip())>=2
    check(plan['profile']==profile['id'] and plan['lock']==lock(),'wrong look')
    check(plan['kind'] in ['study','short'] and string(plan['title']),'invalid film')
    check(type(plan['hookFrame'])==int and 0<=plan['hookFrame']<3*profile['fps'] and string(plan['hook']),'missing hook in first three seconds')
    timeline=[]
    seen=set()
    for cut in plan['shots']:
        scene=cut['scene']
        road=scene in ['garage','bridge','tunnel']
        check(road or scene in profile['rooms'],'unregistered set')
        check(cut['view'] in (['','wide','close'] if road else ['','reverse','close']),'invalid view')
        check(string(cut['id']) and cut['id'] not in seen,'duplicate shot id')
        seen.add(cut['id'])
        check(string(cut['beat']) and string(cut['continuity']),'missing beat or continuity notes')
        start,n=cut['in'],cut['frames']
        check(type(start)==int and type(n)==int and start>=0 and n>0 and start+n<=6*profile['fps'],'source overrun')
        check(set(cut)=={'id','scene','view','in','frames','beat','continuity'},'unapproved shot parameter')
        timeline.extend((road,cut,k) for k in range(start,start+n))
    check(len(timeline)>plan['hookFrame'],'empty timeline')
    if plan['kind']=='short':
        check(180*profile['fps']<=len(timeline)<=240*profile['fps'],'outside 3–4 minute format')
    return timeline

def sample_times(road,cut,k,n):
    rate=profile['fps']
    lo=cut['in']/rate
    hi=(cut['in']+cut['frames'])/rate
    if road and not cut['view']:
        if k/rate<3.25:hi=min(hi,3.25)
        else:lo=max(lo,3.25)
    return [max(lo,min(hi-1e-7,(k+.5+((j+.5)/n-.5)*profile['shutter']/360)/rate)) for j in range(n)]

def export(plan,start,count,width,samples):
    import numpy as np
    from shoot import sync_playwright,launch,load,shot,Image
    timeline=validate(plan)
    if not (0<=start<len(timeline) and count>0 and samples in [1,2,4,8] and width%4==0 and 320<=width<=3840):
        raise ValueError('invalid export range, width or sampling')
    key=sha(json.dumps(plan,ensure_ascii=False,sort_keys=True).encode())[:12]
    dest=out/'masters'/f'{key}-{width}-{samples}'
    dest.mkdir(exist_ok=True,parents=True)
    with sync_playwright() as pw:
        b=launch(pw);pages={}
        for frame in range(start,min(start+count,len(timeline))):
            road,cut,k=timeline[frame]
            if road not in pages:pages[road]=load(b,road,width)
            times=sample_times(road,cut,k,samples)
            frame_sum=np.zeros((width//2,width,3),np.float32)
            for t in times:
                im,_=shot(pages[road],cut['scene'],t,view=cut['view'])
                frame_sum+=(np.asarray(im,dtype=np.float32)/255.)**2.2
            im=Image.fromarray(np.rint((frame_sum/samples)**(1/2.2)*255).astype('uint8'))
            file=dest/f'{frame:06}.png'
            im.save(file)
            file.with_suffix('.json').write_text(json.dumps(dict(shot=cut['id'],look=plan['lock'],browser=b.version,times=times,sha256=sha(file.read_bytes())),indent=2))
            print(file,flush=True)
        b.close()

def test(plan):
    timeline=validate(plan)
    for change in ['timing','style','hook','id','view','lock','duration']:
        bad=copy.deepcopy(plan)
        if change=='timing':bad['shots'][0]['in']=145
        if change=='style':bad['shots'][0]['exposure']=2.
        if change=='hook':bad['hookFrame']=72
        if change=='id':bad['shots'][1]['id']=bad['shots'][0]['id']
        if change=='view':bad['shots'][0]['view']='fake'
        if change=='lock':bad['lock']='wrong'
        if change=='duration':bad['kind']='short'
        try:validate(bad)
        except ValueError:continue
        raise AssertionError(change)
    cut={'view':'','in':0,'frames':144}
    assert max(sample_times(True,cut,77,8))<3.25<=min(sample_times(True,cut,78,8))
    print('7 invalid plans rejected, shutter cut verified')

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('plan',type=Path)
    parser.add_argument('--test',action='store_true')
    parser.add_argument('--start',type=int,default=0)
    parser.add_argument('--count',type=int,default=0)
    parser.add_argument('--width',type=int,default=profile['masterWidth'])
    parser.add_argument('--samples',type=int,default=4)
    args=parser.parse_args()
    plan=json.loads(args.plan.read_text())
    print(len(validate(plan)),'frames at',profile['fps'],'fps')
    if args.test:test(plan)
    if args.count:export(plan,args.start,args.count,args.width,args.samples)
