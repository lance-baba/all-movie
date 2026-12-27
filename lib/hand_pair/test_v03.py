"""Regression tests for the fitted skeleton, not a triangle-mesh safety certificate."""
from unittest import TestCase
from itertools import groupby
import json
import numpy as np
from scipy.spatial.distance import cdist
from lib.hand_motion import RADII
from lib.hand_motion.research.fit import links, sdf
from lib.hand_motion.__main__ import encode
from .v03 import CATALOG, FPS, pose, export


def gap(points, prop):
    if 'size' not in prop:
        return sdf(points,prop)
    d = points-prop['center']
    if 'basis' in prop:
        d = d @ prop['basis']
    q = abs(d)-prop['size']/2
    return np.linalg.norm(np.maximum(q,0),axis=-1)+np.minimum(q.max(axis=1),0)


def clearance(f):
    hands = []
    for side in ('left','right'):
        hand = f[side]
        p,r = links(hand['joints'])
        p,r = p.reshape(-1,3),r.ravel()
        hands.append((p,r))
        yield side+' floor', min(p[:,1]-r)
        for name,prop in f['props'].items():
            yield side+' '+name, min(gap(p,prop)-r)
    (a,ra),(b,rb) = hands
    yield 'hands', (cdist(a,b)-ra[:,None]-rb).min()


class Coordination(TestCase):
    @classmethod
    def setUpClass(cls):
        cls.clips = {a:[pose(i/FPS,a) for i in range(round(d*FPS)+1)]
                     for a,(_,d) in CATALOG.items() if a!='BP-001'}

    def test_geometry(self):
        targets = {'BP-002':('food','handle'), 'BP-003':('leftHandle','rightHandle'),
                   'BP-004':('flask','flask')}
        for action,frames in self.clips.items():
            for f in frames:
                for key,d in clearance(f):
                    self.assertGreater(d,-.1,(action,f['time'],key,d))
                for side,name in zip(('left','right'),targets[action]):
                    if f[side+'Secure']:
                        tips = f[side]['joints'][:,3]
                        distances = gap(tips,f['props'][name])-RADII[:,3]
                        self.assertLess(abs(distances).max(),.1,(action,f['time'],side))
            for side in ('left','right'):
                arms = [f[side]['arm'] for f in frames]
                self.assertLess(max(a.bend for a in arms),46)
                self.assertGreater(min(a.elbow[1] for a in arms),65)
                for a in arms:
                    self.assertAlmostEqual(np.linalg.norm(a.wrist-a.elbow),265)
                    self.assertAlmostEqual(np.linalg.norm(a.elbow-a.shoulder),315)
                for part in ('elbow','wrist'):
                    delta = np.diff([getattr(a,part) for a in arms],axis=0)
                    self.assertLess(np.linalg.norm(delta,axis=1).max(),30)
                lengths = np.linalg.norm(np.diff([f[side]['joints'] for f in frames],axis=2),axis=-1)
                self.assertLess(np.ptp(lengths,axis=0).max(),1e-5)

    def test_chop(self):
        fs = self.clips['BP-002']
        self.assertEqual(sum(k=='cut' for k,_ in groupby(f['phase'] for f in fs)),3)
        x,y,_ = np.array([f['props']['blade']['center'] for f in fs]).T
        self.assertGreaterEqual(min(y),50)
        self.assertTrue((y[1:][abs(np.diff(x))>.001]>126).all())
        np.testing.assert_allclose(np.unique(x[y==50]),[0,15,30])
        for f in fs:
            if f['props']['blade']['center'][1]<=126:
                self.assertTrue(f['leftSecure'] and f['rightSecure'])
            self.assertGreater(dict(clearance(f))['left blade'],15)

    def test_divider(self):
        fs = self.clips['BP-003']
        heights = [f['props']['ring']['center'][1] for f in fs]
        self.assertTrue((np.diff(heights)<=0).all())
        self.assertEqual((heights[0],heights[-1]),(102,10))
        for f,y in zip(fs,heights):
            if 10<y<102:
                self.assertTrue(f['leftSecure'] and f['rightSecure'])
            for side in ('left','right'):
                self.assertEqual(f['props'][side+'Handle']['center'][1],y+74)

        last = fs[-1]['props']
        self.assertEqual(len([k for k in last if k.startswith('blade')]),8)
        offsets = last['apple']['sectorOffsets']
        np.testing.assert_allclose(np.linalg.norm(offsets,axis=1),[11]*8)
        np.testing.assert_allclose(np.sum(offsets,axis=0),0,atol=1e-8)

    def test_transfer(self):
        fs = self.clips['BP-004']
        states = [(f['leftSecure'],f['rightSecure']) for f in fs]
        self.assertEqual([s for s,_ in groupby(states)],[(0,0),(1,0),(1,1),(0,1),(0,0)])
        for f,held in zip(fs,states):
            y = f['props']['flask']['center'][1]
            self.assertGreaterEqual(y,122)
            if y>122:
                self.assertTrue(any(held))
            if all(held):
                self.assertEqual(y,195)

    def test_export(self):
        for action in CATALOG:
            clip = json.loads(json.dumps(export(action),default=encode,allow_nan=False))
            self.assertEqual(len(clip['frames']),int(CATALOG[action][1]*FPS))
            self.assertIn('CC BY 4.0',clip['credits'])
            for t in (-.01,np.nan,CATALOG[action][1]+.01):
                with self.assertRaises(ValueError):
                    pose(t,action)
        with self.assertRaises(ValueError):
            pose(0,'BP-005')
