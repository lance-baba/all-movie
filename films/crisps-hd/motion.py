import numpy as np, os
from pathlib import Path
from lib.hand_pair import BASE,PEAKS
from lib.hand_motion import sample
with open(Path(os.environ['B'])/'poses.h','w') as f:
    for name,q in [('relax',sample('HM-006',.02)['joints']),('grip',sample('HM-006',.5,contact=True)['joints']),('lid',BASE),('pick',sample('HM-008',.5,contact=True)['joints'])]:
        print('const V '+name+'Q[20]={'+','.join('V(%f,%f,%f)'%tuple(p) for p in q.reshape(-1,3))+'};',file=f)
    print('const float strokes[]={'+','.join(map(str,100.5+PEAKS-PEAKS[0]))+'};',file=f)
