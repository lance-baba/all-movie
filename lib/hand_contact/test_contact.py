import unittest
import numpy as np
from . import solve, place,press
from .__main__ import export,ACTIONS
from lib.hand_motion import sample

class Contact(unittest.TestCase):
    def test_reach(self):
        for k in ACTIONS:
            r=export(k)
            l=export(k,side='left')
            self.assertEqual(len(r['frames']),97)
            last=None
            for p,q in zip(r['frames'],l['frames']):
                self.assertAlmostEqual(np.linalg.norm(p['shoulder']-p['elbow']),315.)
                self.assertAlmostEqual(np.linalg.norm(p['elbow']-p['wrist']),265.)
                self.assertLess(p['wristAngle'],25.)
                if last is not None:
                    self.assertLess(np.linalg.norm(last-p['elbow']),30.)
                last=p['elbow']
                for key in ('elbow','wrist','joints','shoulder'):
                    np.testing.assert_allclose(p[key]*[-1,1,1],q[key],atol=1e-7)
                np.testing.assert_allclose(p['drive'],q['drive'])
    def test_pads(self):
        for action in ACTIONS:
            for t in [0,1]:
                p=sample(action,t,contact=True)
                self.assertEqual(press(p,1).max(),0)
            p=sample(action,.5,contact=True)
            self.assertTrue((press(p,1)[:2]>press(p,0)[:2]).all())
            pads=2 if action=='HM-008' else 5
            self.assertEqual((press(p,.8)>0).sum(),pads)
            self.assertLessEqual(press(p,1).max(),1.37)
            self.assertFalse(press(sample(action,.5)).any())
            np.testing.assert_allclose(press(p,.4)*.75,press(sample(action,.5,scale=.75,contact=True),.4),rtol=1e-6)
    def test_failure(self):
        for s in ([0,0,0],[0,0,2000],[np.nan,0,0]):
            with self.assertRaises(ValueError):solve(s,[0,0,0],[0,0,1])
        with self.assertRaises(ValueError):solve([0,0,400],[0,0,0],[0,0,1],pole=[0,0,0])
        with self.assertRaises(ValueError):place('HM-008',.5,[0,0,0],-np.eye(3),[392,388,-135])
        with self.assertRaises(ValueError):press(sample('HM-008',.5),1.1)
