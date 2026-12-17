import unittest,tempfile
from types import SimpleNamespace
from pathlib import Path
from unittest.mock import patch
import numpy as np
import bench,json,hashlib,gzip

class Safety(unittest.TestCase):
    def test_packs(self):
        root=bench.HERE/'packs'
        locks=json.loads((root/'lock.json').read_text())
        for scene in bench.SCENES:
            data=gzip.open(root/(scene+'.gz')).read()
            self.assertEqual(hashlib.sha256(data).hexdigest(),locks[scene])
            self.assertEqual((len(data)-72)%52,0)
    def test_metric(self):
        a=np.zeros((360,640,3))
        b=a.copy()
        self.assertTrue(bench.compare(a,b)[0]['numeric_match'])
        b[:40,:40]=.1
        self.assertFalse(bench.compare(a,b)[0]['numeric_match'])
        b[0]=np.nan
        with self.assertRaises(ValueError):bench.compare(a,b)
    def test_missing_gpu(self):
        with patch.object(bench,'gpu',return_value=None),tempfile.TemporaryDirectory() as folder:
            with self.assertRaises(RuntimeError):
                bench.run(SimpleNamespace(mode='compare'),Path(folder))
            self.assertEqual(json.loads((Path(folder)/'summary.json').read_text())['status'],'HOLD')
