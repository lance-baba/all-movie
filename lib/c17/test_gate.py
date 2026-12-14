import unittest,json
from gate import climb,verify_attempts
class Retry(unittest.TestCase):
    def test_retries(self):
        levels=['raw','temporal','multi']
        trace=[]
        def probe(k):
            trace.append(k)
            return {i:[35,3,32,9 if k=='raw' else 4] for i in (0,6,12)}
        def review(k):
            return dict(min=1,median=2,max=3),(['jump'] if k=='temporal' else [])
        log,selected=climb(levels,probe,str,[30,4,26,5],(0,6,12),review)
        self.assertEqual(selected,'multi')
        self.assertEqual(trace,levels)
        doc=json.loads(json.dumps(dict(attempts=log)))
        self.assertEqual(verify_attempts(doc,levels,(0,6,12),[30,4,26,5]),selected)
        doc['attempts'].pop(0)
        with self.assertRaises(ValueError):verify_attempts(doc,levels,(0,6,12),[30,4,26,5])
    def test_hold(self):
        for data in ([[18,7,25,7]]*3,[[35,1,29,1]]*2,[[float('nan'),1,30,1]]*3):
            with self.assertRaises(ValueError):
                climb(['one'],lambda _:dict(enumerate(data)),self.fail,[29,6,24,8],(0,1,2),self.fail)
class FilmEvidence(unittest.TestCase):
    def setUp(self):
        from pathlib import Path
        import sys
        film=Path(__file__).resolve().parents[2]/'films/three-horns'
        sys.path.insert(0,str(film))
        self.addCleanup(sys.path.pop,0)
        from verify import validate
        self.validate=validate
        self.doc=json.loads((film/'review/results.json').read_text())
        validate(None,self.doc)

    def test_missing_risk_frame(self):
        self.doc['shots'][3]['attempts'][-1]['probes'].pop('32')
        with self.assertRaisesRegex(ValueError,'coverage'):self.validate(None,self.doc)

    def test_missed_flash(self):
        self.doc['shots'][2]['attempts'][-1]['motion']['flash'].pop()
        with self.assertRaisesRegex(ValueError,'motion decision'):self.validate(None,self.doc)

    def test_worst_probe(self):
        self.doc['shots'][3]['attempts'][-1]['probes']['32'][1]=6.1
        with self.assertRaisesRegex(ValueError,'score decision'):self.validate(None,self.doc)

    def test_ferry_exception(self):
        self.doc['shots'][4]['runs']['matches']=71
        with self.assertRaisesRegex(ValueError,'unbound exception'):self.validate(None,self.doc)

    def test_freeze(self):
        self.doc['shots'][1]['attempts'][-1]['motion']['min']=0
        with self.assertRaisesRegex(ValueError,'motion decision'):self.validate(None,self.doc)

if __name__=='__main__':unittest.main()
