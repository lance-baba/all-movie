"""Run from repository root with python -m unittest lib.hand_motion.test_hand."""
import unittest
import json
import numpy as np
from . import CATALOG, TRACE, reference, sample, lengths
from .__main__ import clip, encode
from .research.fit import links, sdf

class HandTest(unittest.TestCase):
    def test_registry(self):
        self.assertEqual(len(CATALOG),8)
        self.assertEqual(sum(r['accepted'] for r in CATALOG.values()),TRACE['accepted'])
        self.assertEqual(TRACE['accepted']+sum(TRACE['excluded'].values()),TRACE['attempts'])
        self.assertEqual(len(set(r['key'] for r in CATALOG.values())),8)
        for row in CATALOG.values():
            self.assertEqual(row['people'],5)
            self.assertEqual(reference(row['key']).shape,(65,5,4,3))

    def test_variants(self):
        keys=set()
        for code,row in CATALOG.items():
            self.assertEqual(set(row['variants']),{'p1','p2','p3','p4','p5'})
            for pid,v in row['variants'].items():
                self.assertEqual(v['representative'][0],int(pid[1:]))
                keys.add(tuple(v['representative']))
                frames=clip(code,variant=pid,fps=12)['frames']
                joints=np.stack([x['joints'] for x in frames])
                self.assertTrue(np.isfinite(joints).all())
                self.assertLess(np.ptp(np.linalg.norm(np.diff(joints,axis=2),axis=-1),axis=0).max(),1e-7)
                if pid!=row['default']:
                    with self.assertRaises(ValueError):sample(code,.5,variant=pid,contact=True)
        self.assertEqual(len(keys),40)

    def test_mirror_length_and_repeatability(self):
        for action,row in CATALOG.items():
            ref=lengths(reference(row['key']))
            for t in np.linspace(0,1,97):
                a=sample(action,t)['joints']
                b=sample(action,t,side='left',scale=.85)['joints']
                np.testing.assert_allclose(a*[-.85,.85,.85],b,atol=1e-8)
                np.testing.assert_allclose(np.linalg.norm(np.diff(a,axis=1),axis=-1),ref)
            a=sample(action,.5,bones=ref*.9)['joints']
            np.testing.assert_allclose(np.linalg.norm(np.diff(a,axis=1),axis=-1),ref*.9)

    def test_fitted_contacts(self):
        for code in ('HM-008','HM-006','HM-002'):
            for side in ('right','left'):
                gaps=[]
                hold=[]
                for t in np.linspace(0,1,481):
                    a=sample(code,t,side=side,contact=True)
                    q=a['joints']+a['wrist']
                    p,r=links(q)
                    gaps.append((sdf(p,a['prop'])-r).min())
                    if a['prop']['attached']:
                        self.assertTrue(a['prop']['closed'])
                        hold.append(q)
                        pads=sdf(q[:,-1],a['prop'])-a['radii'][:,-1]
                        self.assertLess(abs(pads[:2 if code=='HM-008' else 5]).max(),.03)
                self.assertGreater(min(gaps),-.5,(code,min(gaps)))
                self.assertGreater(len(hold),10)
                self.assertLess(np.ptp(hold,axis=0).max(),1e-7)

    def test_export_and_errors(self):
        a=json.loads(json.dumps(clip('HM-006',side='left',fps=24,seconds=2,contact=True),default=encode))
        self.assertEqual(len(a['frames']),49)
        self.assertEqual([a['frames'][i]['phase'] for i in (0,24,-1)],['reach','hold','release'])
        for kw in (dict(contact=True),dict(side='south'),dict(scale=-1),dict(bones=[1])):
            with self.assertRaises(ValueError):sample('HM-001',.5,**kw)
        for x in (float('nan'),1.001,-1):
            with self.assertRaises(ValueError):sample('HM-008',x)
        with self.assertRaises(ValueError):
            sample('HM-008',.5,contact=True,bones=np.ones((5,3)))

    def test_sensor_slot(self):
        import pandas as pd
        from .research.extract import trial
        data=pd.DataFrame(np.tile(np.linspace(.001,.1,75),(300,1)))
        # Real data use a different position channel than target in blocks 2–4.
        q=reference('disk')
        p=np.zeros((300,5,5,3))
        p[:,:,1:]=q[32]/1000
        data.iloc[:,:75]=p.reshape(300,-1)
        data['trial_success']=1
        data['block']=2
        data['trial_number']=0
        data['glove_timestamps']=np.arange(300)*15
        data['hand_active']=0
        data.loc[50:260,'hand_active']=1
        data['target_object']=7
        data.loc[:30,'target_object']=3
        for i in range(8):data[f'board_data_{i}']=40
        data.loc[100:200,'board_data_0']=260
        self.assertEqual(trial(data)[:2],(7,0))
        data.loc[100:200,'board_data_1']=250
        self.assertEqual(trial(data),'ambiguous')
        data['trial_success']=0
        self.assertEqual(trial(data),'failed')
