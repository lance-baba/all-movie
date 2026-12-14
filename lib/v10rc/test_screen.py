"""Temporary synthetic approval records never leave the test directory."""
import tempfile,unittest,json,shutil
from pathlib import Path
from PIL import Image
import studio as st
import screen
from street.checks import problems,response
class Screen(unittest.TestCase):
    def setUp(self):
        t=tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.temp=Path(t.name)
        self.base=st.ROOT/'lab/triad'
        self.rev=self.temp/'review'
        self.rev.mkdir()
        self.out=self.temp/'bundle'
        self.cfg={'sets':{'mill':3}}
        self.raw={'sets':{'mill':st.read(self.base/'review/render.json')['sets']['mill']}}
        for name in ('hero','side','phone'):
            f='mill-'+name+'.webp'
            shutil.copyfile(self.base/'review'/f,self.rev/f)
        (self.rev/'proof.json').write_text(json.dumps({'review/mill-hero.webp':st.sha(self.rev/'mill-hero.webp')}))
        self.proof=st.sha(self.rev/'proof.json')
        self.entry=dict(decision='submit',blockers=[],reviewer='fixture',
            notes={k:'test '+k for k in (*st.CRITERIA,'hero','side','phone')})
        self.data=dict(signs=18,same_height=4,poke_mm=-12,ground_mm=0,crown_mm=30,reflection_area=.52,blue_patch=.1)
    def submit(self,proof=None):
        doc=dict(proof=proof or self.proof,sets={'mill':self.entry})
        (self.rev/'internal.json').write_text(json.dumps(doc))
        self.package()
    def package(self):
        screen.package(self.temp,self.out,self.cfg,self.raw,self.proof,st.CRITERIA)
    def test_export_only_reviewed(self):
        (self.rev/'other.png').write_bytes(b'unreviewed')
        self.submit()
        self.assertEqual({f.name for f in self.out.iterdir()},{'index.html','mill.webp'})
    def test_missing_notes(self):
        self.entry['notes']['side']=''
        with self.assertRaises(ValueError):self.submit()
        self.assertFalse(self.out.exists())
    def test_missing_verdict(self):
        with self.assertRaisesRegex(ValueError,'editorial'):self.package()
    def test_stale(self):
        with self.assertRaises(ValueError):self.submit('previous')
    def test_veto(self):
        self.entry['blockers']=['game-like']
        with self.assertRaises(ValueError):self.submit()
        self.assertFalse(self.out.exists())
    def test_second_view(self):
        shutil.copyfile(self.rev/'mill-hero.webp',self.rev/'mill-side.webp')
        with self.assertRaisesRegex(ValueError,'side view'):self.submit()
    def test_different_thumbnail(self):
        shutil.copyfile(self.rev/'mill-side.webp',self.rev/'mill-phone.webp')
        with self.assertRaisesRegex(ValueError,'phone'):self.submit()
    def test_lossy_rejection(self):
        f=self.base/'review/rain-hero.webp'
        with Image.open(f) as im:im.save(self.rev/'mill-hero.webp',quality=90)
        with self.assertRaisesRegex(ValueError,'near duplicate'):self.submit()
    def test_no_measurement(self):
        with self.assertRaises(ValueError):problems(dict(self.data,signs=0))
    def test_diagnostics(self):
        self.assertEqual(problems(self.data),{})
        for key,value,repair in [('poke_mm',160,'coachwork'),('ground_mm',5,'coachwork'),
            ('crown_mm',0,'coachwork'),('same_height',18,'storefront'),
            ('reflection_area',.98,'drainage'),('reflection_area',0,'drainage'),('blue_patch',.7,'coat')]:
            self.assertEqual(list(problems(dict(self.data,**{key:value}))),[repair])
    def test_master(self):
        r=self.base/'review'
        self.assertGreater(response(r/'rain-on.webp',r/'rain-reflection.webp'),.95)
        with self.assertRaisesRegex(ValueError,'near duplicate'):
            screen.assess(self.base,st.read(self.base/'profile.json'),st.read(r/'render.json'),st.sha(r/'proof.json'))
    def test_repair_archive(self):
        rows=st.read(st.HERE/'street/results.json')['attempts']
        self.assertGreaterEqual(len(rows),3)
        self.assertEqual(rows[0]['applied'],[])
        for a,b in zip(rows,rows[1:]):
            self.assertEqual(problems(a['observations']),a['issues'])
            self.assertEqual(set(b['applied']),set(a['applied'])|set(a['issues']))
        self.assertFalse(problems(rows[-1]['observations']))

if __name__=='__main__':unittest.main()
