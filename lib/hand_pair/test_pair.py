from unittest import TestCase
from itertools import groupby
import numpy as np
from . import PEAKS,pose,TRACE,FPS

class Pair(TestCase):
    @classmethod
    def setUpClass(cls):
        cls.frames=[pose(i/FPS) for i in range(216)]
    def test_capture(self):
        self.assertEqual(TRACE.shape,(1151,8))
        self.assertTrue(np.isfinite(TRACE).all())
        self.assertTrue((np.diff(TRACE[:,0])>0).all())
        self.assertEqual(len(PEAKS),5)
        self.assertTrue((np.diff(PEAKS)>.60).all())
    def test_lid(self):
        p=self.frames
        turns=[x for x,_ in groupby(f['phase'] for f in p) if x=='turn']
        self.assertEqual(len(turns),5)
        self.assertTrue((np.diff([f['angle'] for f in p])>=-1e-8).all())
        for f in p:
            if f['phase']=='turn':
                self.assertTrue(f['leftSecure'] and f['rightSecure'])
                self.assertAlmostEqual(f['cap'][1],189+f['angle']*1.5/32,places=5)
            if f['loosen']>.01:self.assertAlmostEqual(f['angle']/32,round(f['angle']/32))
            if f['phase']=='release':self.assertAlmostEqual(f['cap'][1],18.5)
        self.assertAlmostEqual(p[-1]['angle'],169)
        self.assertTrue(np.allclose(np.ptp([f['bottle'] for f in p],axis=0),0))
    def test_arms(self):
        for side in ('left','right'):
            p=[f[side] for f in self.frames]
            lengths=np.linalg.norm(np.diff([s['joints'] for s in p],axis=2),axis=-1)
            self.assertLess(np.ptp(lengths,axis=0).max(),1e-5)
            arms=[s['arm'] for s in p]
            for a in arms:
                self.assertAlmostEqual(np.linalg.norm(a.wrist-a.elbow),265)
                self.assertAlmostEqual(np.linalg.norm(a.shoulder-a.elbow),315)
            self.assertLess(max(a.bend for a in arms),46)
            self.assertLess(np.linalg.norm(np.diff([a.elbow for a in arms],axis=0),axis=1).max(),30)
    def test_time(self):
        for v in [-1,9.01,np.nan]:
            with self.assertRaises(ValueError):pose(v)
