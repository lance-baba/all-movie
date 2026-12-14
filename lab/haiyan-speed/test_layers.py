import tempfile
import unittest
from unittest.mock import patch
import finish as fx

class LayerGuard(unittest.TestCase):
    def setUp(self):
        t=tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.dir=fx.P(t.name)
        self.raw=self.dir/'0.raw'
        self.raw.write_bytes(b'layers')
        self.row=dict(frame=0,layer=fx.sha(self.raw),rgb='old')
    def go(self):
        return fx.finish(self.dir,self.dir,self.row,self.dir/'out.ppm',1,1,135000)
    def test_changed_layer(self):
        self.raw.write_bytes(b'broken')
        with patch.object(fx.sp,'run') as run:
            with self.assertRaisesRegex(RuntimeError,'stale layer'):self.go()
            run.assert_not_called()
    def test_different_render(self):
        (self.dir/'out.ppm').write_bytes(b'bad')
        with patch.object(fx.sp,'run'):
            with self.assertRaisesRegex(RuntimeError,'output mismatch'):self.go()
    def test_changed_input(self):
        (self.dir/'layers.json').write_text('{"binding":{"lock":"old"}}')
        with patch.object(fx,'binding',return_value={'lock':'new'}):
            with self.assertRaisesRegex(RuntimeError,'rebuild'):
                fx.validated_manifest(self.dir,self.dir,self.dir)
    def test_missing_frames(self):
        (self.dir/'layers.json').write_text('{"binding":{},"frames":[]}')
        with patch.object(fx,'binding',return_value={}):
            with self.assertRaisesRegex(RuntimeError,'sequence'):
                fx.validated_manifest(self.dir,self.dir,self.dir)
    def test_out_of_bounds(self):
        for args in ((1,1,-1),(5,1,135000),(1,float('nan'),135000)):
            with self.assertRaisesRegex(RuntimeError,'parameters'):
                fx.execute(*([self.dir]*4),*args,None)
    def test_archived_reference(self):
        review=fx.scene.parent/'haiyan-speed/review'
        baseline=fx.read(fx.scene/'review/audit.json')
        stills=fx.read(review/'same.json')
        first=fx.read(review/'integration.json')
        for group in (stills,first):
            self.assertEqual([r['rgb'] for r in group['frames']],baseline['rawFrameHashes'])
        self.assertEqual(stills['output'],baseline['video'])

if __name__=='__main__':unittest.main()
