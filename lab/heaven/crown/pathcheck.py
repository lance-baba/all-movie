from review import check
import numpy as np,hashlib
PATH_LOCK='b04aed59d123ebcd49c696fa907b67b797fe4762af182652ceb982a59d8dd0a5'
def check_path_lock(log):
    lines=[s for s in log.splitlines() if s.startswith(('path,','range,','pov,'))]
    signature=hashlib.sha256(('\n'.join(lines)+'\n').encode()).hexdigest()
    check(signature==PATH_LOCK,'crown path drift')
    return signature
def measure(log):
    rows={}
    for line in log.splitlines():
        name,*args=line.split(',')
        if name in ('path','range','pov'):
            rows.setdefault(name,[]).append([float(v) for v in args])
    p,r=(np.asarray(rows[n]) for n in ('path','range'))
    for a,w in [(p,9),(r,6)]:
        check(a.shape==(721,w) and np.isfinite(a).all() and np.array_equal(a[:,0],np.arange(721)), 'path data')
    pov=np.asarray(rows.get('pov',[]))
    check(pov.shape==(721,4) and np.array_equal(pov[:,0],p[:,0]) and np.isfinite(pov).all(),'pov data')
    head=r[:,3:]+np.array([0,1.48,0])-p[:,1:4]
    distance=np.linalg.norm(head,axis=1)
    gaze=(head*p[:,4:7]).sum(1)/distance
    check(np.allclose(distance,pov[:,2],atol=.001) and np.allclose(gaze,pov[:,1],atol=.001),'view geometry')
    check(gaze[0]>.9 and np.all(gaze[168:]<0) and np.count_nonzero(np.diff(np.signbit(gaze)))==1,'not a single pass')
    check(min(distance)>.8,'camera too close to head')
    def step(x):return np.linalg.norm(np.diff(x,axis=0),axis=1)
    forward=p[:,4:7]
    check(np.allclose(np.linalg.norm(forward,axis=1),1,atol=.0001),'aim')
    stats=dict(head_min_m=float(min(distance)),pass_frame=int(np.where(gaze<0)[0][0]),
               camera_step_m=max(step(p[:,1:4])),rider_step_m=max(step(r[:,3:])),
               max_turn_deg=float(np.degrees(2*np.arcsin(max(step(forward))*.5))),
               near_flock_m=min(r[:,1]),dragon_spine_m=min(r[:,2]),
               climb_m=r[-1,4]-r[0,4],path_m=sum(step(r[:,3:])))
    print(stats,flush=True)
    check(not p[:,7:].any(),'static probe')
    check(stats['camera_step_m']<3.2 and stats['rider_step_m']<3 and stats['max_turn_deg']<3,'camera jump')
    check(stats['near_flock_m']>3 and stats['dragon_spine_m']>20,'animal proximity')
    return stats
