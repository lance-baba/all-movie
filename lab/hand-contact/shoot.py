"""Preserve v0.1 prop paths and timing, add a constrained arm and a soft-grip envelope."""
import sys,os,math,json
from pathlib import Path
import numpy as np
sys.path.insert(0,'../..')
from lib.hand_motion import CATALOG,phase_index,smooth
from lib.hand_contact import place

def key(i):
    shot,f=divmod(i,96)
    action=('HM-008','HM-006','HM-002')[shot]
    row=CATALOG[action]
    t=row['selected_seconds']
    u=np.interp(f/24,[0,t[0],4-t[2],4],np.cumsum([0]+t)/sum(t))
    k=phase_index(row['key'],u)
    up=smooth((k-25)/4.5)*smooth((39-k)/4.5)
    angle=(-.28,.05,-.18)[shot]+(.20,.21,.17)[shot]*up
    c,s=math.cos(angle),math.sin(angle)
    basis=np.array([[0,s,-c],[-1,0,0],[0,c,s]])
    center=np.array([-45.,(89.,56.,66.)[shot],0.])+np.array([-21.,79.,26.])*up
    load=smooth((k-22)/4)*smooth((42-k)/4)*(.59,1.,.82)[shot]
    return place(action,u,center,basis,[392,388,-135],load=load)

def record(p):
    a=p['arm']
    return np.vstack([p['basis'].T,a.wrist,p['joints'].reshape(20,3),p['prop']['center'],
                      p['prop'].get('axis',[-0.,-1.,0.]), a.elbow, a.shoulder, np.r_[p['drive'],0].reshape(2,3)])

if __name__=='__main__':
    frames=[key(i) for i in range(288)]
    track=np.array([record(p) for p in frames],'<f4')
    assert track.shape==(288,30,3) and np.isfinite(track).all()
    measures=[]
    for start in (0,96,192):
        poses=frames[start:start+96]
        arm=[p['arm'] for p in poses]
        speed=np.linalg.norm(np.diff([a.elbow for a in arm],axis=0),axis=1)
        errors=[abs(np.linalg.norm(a.shoulder-a.elbow)-315) for a in arm]
        errors+=[abs(np.linalg.norm(a.elbow-a.wrist)-265) for a in arm]
        res=dict(boneError=max(errors),wristAngleMax=max(a.bend for a in arm),
                 elbowMoveMax=speed.max(),minHeight=min(a.elbow[1] for a in arm),
                 fingertipDriveMax=max(p['drive'].max() for p in poses))
        print(start,res)
        if res['boneError']>1e-6 or res['wristAngleMax']>23 or res['elbowMoveMax']>27 or res['minHeight']<58:
            raise RuntimeError('arm outside study limits')
        measures.append(res)
    track.tofile(Path(os.environ['B'])/'track.bin')
    Path('review/arms.json').write_text(json.dumps(measures,indent=2)+'\n')
    Path('monitor.json').write_text(json.dumps([[round(p['arm'].bend,1),round(p['arm'].flexion,1),
        *p['drive'].round(2), ('reach','hold','release').index(p['phase'])] for p in frames],separators=(',',':'))+'\n')
