import json,unittest,tempfile
from pathlib import Path
import dispatch as d
import studio, sky, sky_screen as s

class Guard(unittest.TestCase):
    def setUp(self):
        tmp=tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.f=Path(tmp.name)
    def test_unregistered(self):
        for obj in ({},{'engine':'skyroad'},{'engine':'cinema-08-09','strata':2,'workflow':'V9.5','media':'motion','fps':24}):
            (self.f/'profile.json').write_text(json.dumps(obj))
            with self.assertRaises(ValueError):d.route(self.f)
    def test_old_profile_cannot_move(self):
        path=d.ROOT/'films/twice'
        self.assertEqual('historical',d.route(path))
        (self.f/'profile.json').write_bytes((path/'profile.json').read_bytes())
        with self.assertRaisesRegex(ValueError,'invalid production profile'):d.route(self.f)
        (self.f/'profile.json').write_bytes((d.ROOT/'lib/v10rc/example.json').read_bytes())
        self.assertEqual('audit-release',d.route(self.f))
    def test_rough_coverage(self):
        args=([{'peak':50},{'peak':101}],[[0,99],[100,150]])
        for used in [{('0',36)},{('0',36),('1',0)}]:
            with self.assertRaises(ValueError):d.risk(*args,used,studio.window)
        d.risk(*args,{('0',36),('1',1)},studio.window)
    def test_unreviewed_mp4(self):
        import deliver
        path=self.f/'master.mp4'
        path.write_bytes(b'fixture')
        sums=self.f/'SHA256SUMS'
        sums.write_text(deliver.sha(path)+'  master.mp4\n')
        (self.f/'review').mkdir()
        h=deliver.sha(sums)
        row={'passed':True,'digest':h}
        (self.f/'review/results.json').write_text(json.dumps(dict(
            digest=h,normal_speed_review=row,art_direction=row)))
        deliver.match(self.f,path)
        path.write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError,'unreviewed'):deliver.match(self.f,path)
    def test_previous_visual_veto_follows_pixels(self):
        import veto_sky
        images=sky.read(sky.LAB/'qa/proof.json')['images']
        self.assertEqual(len(veto_sky.rejected(images)),4)
        item=images['2-hero.png']
        self.assertEqual(veto_sky.rejected({'renamed.png':item}),['2-hero.png'])
        (self.f/'proof.json').write_text(json.dumps({'images':images}))
        with self.assertRaisesRegex(ValueError,'previously rejected RGB'):
            veto_sky.enforce(self.f,'submit')
    def test_stale_render(self):
        (self.f/'proof.json').write_text('{"source":"yesterday"}')
        with self.assertRaisesRegex(ValueError,'source drift'):sky.check(self.f)
    def test_no_self_promotion(self):
        screen={'metrics':{'1':{},'2':{}}}
        review={'screen':s.digest(screen),'scenes':{}}
        with self.assertRaises(ValueError):s.decision(review,screen)
        for i in ['1','2']:
            review['scenes'][i]={'reviewer':'fixture',**{k:{'passed':True,'note':'synthetic'} for k in s.FIELDS}}
        s.decision(review,screen)
        review['scenes']['2']['model_look_absent']['passed']=False
        with self.assertRaisesRegex(ValueError,'veto'):s.decision(review,screen)
        with self.assertRaisesRegex(ValueError,'wrong review'):s.decision(review,{**screen,'batch':2})
if __name__=='__main__':unittest.main()
