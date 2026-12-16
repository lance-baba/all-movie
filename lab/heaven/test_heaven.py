"""Run with python -B lab/heaven/test_heaven.py. No build or network required."""
import unittest
from review import measure
import contextlib
import io

def fake(fail_frame=None, field=None, value=None, samples=577):
    rows=[]
    for i in range(samples):
        data=[0,1,-i,0,0,-1,0,0,5,45,0,0,-i]
        if i==fail_frame:data[field]=value
        rows+=['path,'+str(i)+','+','.join(map(str,data[:8])),
               'range,'+str(i)+','+','.join(map(str,data[8:]))]
    return '\n'.join(rows)

class TestPath(unittest.TestCase):
    def test_path(self):
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(measure(fake())['path_m'],576)
    def test_missing_endpoint(self):
        with self.assertRaises(ValueError):measure(fake(samples=576))
    def test_one_bad_sample(self):
        for key,col,val in [('cut',0,13),('aim',3,.98),('teleport',12,-138),
                            ('crane',8,1.07),('dragon',9,18),('wall',6,1),('near',7,1)]:
            with self.subTest(key),self.assertRaises(ValueError),contextlib.redirect_stdout(io.StringIO()):
                measure(fake(243,col,val))

if __name__=='__main__':unittest.main()
