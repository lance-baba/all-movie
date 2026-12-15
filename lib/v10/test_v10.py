import unittest,tempfile,copy
from shoot import *
from movie import integrity

TRIAL=HERE/'trial.json'
def report(track='production'):
    return read(HERE/'review'/(track+'-report.json'))

class TestV10(unittest.TestCase):
    def test_plan(self):
        self.assertTrue(integrity())
        for fps in (24,30,48,60):
            p=plan(TRIAL,'production',fps)
            self.assertEqual(p['frames'],fps*4.5)
            self.assertTrue(all(s['levels']==[4,9,16,25,36,49] for s in p['shots']))
            self.assertEqual(p['shots'][0]['origin'],.3125)
            self.assertEqual(p['shots'][1]['clock'],26.5)
            self.assertEqual(p['shots'][2]['origin'],.03125)
        self.assertEqual(plan(TRIAL,'preview')['frames'],54)
    def test_rate(self):
        for track,f in [('production',0),('production',12),('preview',24),('production',120)]:
            self.assertRaises(ValueError,plan,TRIAL,track,f)
    def test_fake_shot(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'fake.json'
            for change in [dict(set='new'),dict(camera=5),dict(at=6.1),dict(peak=1.5),
                           dict(seconds=.7),dict(box=[0,0,.09,.09]),dict(spp=1),dict(approved=True)]:
                doc=read(TRIAL)
                doc['shots'][0].update(change)
                write(p,doc)
                self.assertRaises(ValueError,plan,p,'production')
    def test_cross_track(self):
        self.assertRaises(ValueError,verify,TRIAL,'production',None,report('preview'))
    def test_no_skipping(self):
        d=report()
        d['shots'][0]['attempts'][0]['tier']=9
        self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_camera_drift(self):
        d=report()
        d['plan']['shots'][1]['clock']=26
        self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_bad_probe(self):
        for key in ['base','recover']:
            d=report()
            del d['shots'][1]['pairs']['4'][key]['0']
            self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_auto_fallback(self):
        d=report()
        self.assertEqual([s['pairs']['4']['choice'] for s in d['shots']],['base','base','recover'])
        d['shots'][0]['pairs']['4']['choice']='recover'
        self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_worst_frame_matters(self):
        first={k:[32,4,30,5] for k in range(3)}
        better=copy.deepcopy(first)
        better[0]=[33,3,31,3]
        self.assertEqual(choose(4,first,better,LIMITS['court'][1]),'recover')
        better[1][-1]=5.1
        self.assertEqual(choose(4,first,better,LIMITS['court'][1]),'base')
    def test_release_shortcut(self):
        d=report()
        d['shots'][0]['file']='2/4-recover.mp4'
        self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_flash(self):
        d=report()
        d['shots'][0]['attempts'][0]['motion']['exposure']=12
        self.assertRaises(ValueError,verify,TRIAL,'production',None,d)
    def test_bad_calibration(self):
        self.assertRaises(ValueError,calibration,plan(TRIAL,'preview'),dict(rgb='x'))

if __name__=='__main__':unittest.main()
