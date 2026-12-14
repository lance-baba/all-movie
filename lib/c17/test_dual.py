import unittest,tempfile,json
from pathlib import Path
from dual import plan,validate,climb,issues,RATES,HERE,save
from unittest.mock import Mock

class DualTrack(unittest.TestCase):
    def setUp(self):
        f=HERE.parents[1]/'films/six'
        self.profile=f/'profile.json'
        self.doc=json.loads(self.profile.read_text())
        self.log=json.loads((f/'review/prev.json').read_text())
    def test_time(self):
        for fps in (12,*RATES):
            p=plan(self.doc,'preview' if fps==12 else 'production',fps)
            self.assertEqual(sum(x['frames'] for x in p['shots']),18*fps)
            self.assertEqual(p['shots'][3]['start'],7*fps)
            self.assertEqual(p['shots'][0]['levels'],[1,4] if fps==12 else [4,9,16,25,36,49])
        self.assertEqual(plan(self.doc,'production')['fps'],24)
    def test_reject(self):
        for mode,rate in [('production',12),('preview',24),('production',120),('production',23),('bad',12)]:
            with self.assertRaises(ValueError):plan(self.doc,mode,rate)
        for risk in ('contact','identity','unknown'):
            self.doc['shots'][0]['risk']=risk
            with self.assertRaises(ValueError):plan(self.doc,'production')
    def test_unchanged(self):
        validate(self.profile,'preview',12,self.log)
        with self.assertRaises(ValueError):validate(self.profile,'production',24,self.log)
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'profile.json'
            self.doc['shots'][1]['peak']=.99
            save(p,self.doc)
            with self.assertRaises(ValueError):validate(p,'preview',12,self.log)
    def test_missing(self):
        self.log['shots'][0]['attempts'][0]['probes'].pop('14')
        with self.assertRaises(ValueError):validate(self.profile,'preview',12,self.log)
    def test_motion(self):
        self.log['shots'][1]['attempts'][0]['motion']['min']=0
        with self.assertRaises(ValueError):validate(self.profile,'preview',12,self.log)
    def test_promote(self):
        p=plan(self.doc,'production')
        row=p['shots'][0]
        def probe(k):return {i:[32,1,30,12 if k==4 and i==0 else 2] for i in row['probes']}
        def inspect(k):
            state=dict(min=1,median=2,max=3,exposure=18 if k==9 else 1)
            return state,issues(state)
        finish=Mock(side_effect=lambda k:k)
        attempts,spp=climb(row['levels'],probe,finish,p['limits'],row['probes'],inspect)
        self.assertEqual([a['tier'] for a in attempts],[4,9,16])
        self.assertEqual(spp,16)
        self.assertEqual(finish.call_count,2)
        with self.assertRaisesRegex(ValueError,'HOLD'):
            climb([1,4],lambda k:probe(4),finish,p['limits'],row['probes'],inspect)

if __name__=='__main__':unittest.main()
