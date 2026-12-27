import sys,os
from pathlib import Path
import numpy as np
sys.path.insert(0,'../..')
from lib.hand_pair.v03 import ry,grip,pose,CATALOG,ease
from lib.hand_contact import solve
from lib.hand_pair.test_v03 import clearance

# Hold natural lead-in/out around the unmodified 24 Hz action clocks.
starts=[0,216,360,504,672]
cuts=[0,39,163,216,246,333,360,399,468,504,569,613,672]

def sample_frame(i):
    k=next(n for n in range(4) if i<starts[n+1])
    a='BP-%03d'%(k+1)
    t=(i-starts[k])/24-[0,.75,1,1][k]
    f=pose(np.clip(t,0,CATALOG[a][1]),a)
    p=f.get('props',{})
    if k==0:
        anchors=[f['bottle'],f['cap']]
        ctrl=[f['angle'],0,0]
    elif k==1:
        anchors=[p[n]['center'] for n in ('food','handle')]
        ctrl=[p['slice'+str(n)]['center'][0] for n in range(1,4)]
    elif k==2:
        anchors=[p[n+'Handle']['center'] for n in ('left','right')]
        ctrl=[np.linalg.norm(p['apple']['sectorOffsets'][0]),0,0]
    else:
        anchors=[p['flask']['center']]*2
        ctrl=[0,0,0]
    tracks=[]
    bends=[]
    for j,s in enumerate(('left','right')):
        h=f[s]
        arm=h['arm']
        sign=2*j-1
        # Two performers, each uses the arm nearest the other person.
        if k==1:
            shoulder=np.array([sign*190,375,457])
            turn=ry(-24)
            shoulder=turn.T@shoulder
            pole=[-.28,0,-.5] if not j else [.6,-.3,-.1]
            arm=solve(shoulder,arm.wrist,h["basis"][:,2],pole=turn.T@pole)
        elif k==0:
            shoulder=np.array([sign*197+8*j,405-5*j,222+148*j])
            pole=[-.4,-.15,.05] if not j else [1,-.6,-.5]
            arm=solve(shoulder,arm.wrist,h["basis"][:,2],pole=pole)
        elif k==3:
            mass=ease(t,.94,1.9)-ease(t,3.1,4.02)
            share=ease(t,2.28,2.72)
            load=mass*(share if j else 1-share)
            anchor=anchors[j]+np.array([0,sign*56,0])
            idle=ease(t,3.62,4.12) if not j else 1-ease(t,.94,1.39)
            anchor[0]+=-idle*anchors[j][0]
            anchor[1]+=idle*(195-anchors[j][1])
            anchor[2]+=idle*(-39-anchors[j][2])
            h=grip(-sign,anchor,t,2.24 if j else .88,4.14 if j else 2.76,load,145)
            arm=h['arm']
            free=(1-ease(t,-.78,.09) if j==0 else 1-ease(t,.32,1.36))+(ease(t,3.64,4.78) if not j else ease(t,5.,5.95))
            offset=np.array([sign*65,-31,17])*free
            h["joints"]+=offset
            arm.wrist[:]+=offset
            shoulder=np.array([sign*150,410-30*j-11*load,392-17*mass])
            arm=solve(shoulder,arm.wrist,h['basis'][:,2],pole=[sign*.32,-.18,-.55])
        elif k==2:
            lean=ease(t,.71,2.41)-ease(t,2.82,3.95)
            shoulder=np.array([sign*192,423-63*lean,244-63*lean])
            arm=solve(shoulder,arm.wrist,h['basis'][:,2])
        bends.append(arm.bend)
        tracks.extend([*h['basis'].T,arm.wrist,*h['joints'].reshape(20,3),anchors[j],
                       [1,0,0] if k==1 and not j else [0,1,0],arm.elbow,arm.shoulder,
                       *np.r_[h['drive'],0].reshape(2,3)])
    return np.array(tracks+[ctrl,[k,t,0]],'<f4'),bends

if __name__=='__main__':
    rows,bends=zip(*(sample_frame(i) for i in range(672)))
    tracks=np.array(rows)
    assert tracks.shape==(672,62,3) and np.isfinite(tracks).all()
    for a,b in zip(starts,starts[1:]):
        print(a,np.max(bends[a:b],0),np.min(tracks[a:b,[26,56],1],0),np.max(np.linalg.norm(np.diff(tracks[a:b,[26,56]],axis=0),axis=-1),0))
    tracks.tofile(Path(os.environ['B'])/'track.bin')
