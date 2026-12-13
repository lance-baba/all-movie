from pathlib import Path
import json,unittest,tempfile,shutil
from gate import check
import stills
class Guards(unittest.TestCase):
 @classmethod
 def setUpClass(cls):
  cls.study=stills.repo/'lab/three'
 def setUp(self):
  tmp=tempfile.TemporaryDirectory()
  self.addCleanup(tmp.cleanup)
  self.root=Path(tmp.name)/'scene'
  shutil.copytree(self.study,self.root)
 def edit(self,path,func):
  p=self.root/path
  r=stills.load(p)
  func(r)
  p.write_text(json.dumps(r))
 def test_static_only(self):
  check(self.root,'setup')
  check(self.root,'stills')
  for mode in ['art','plan','preview','release','library']:
   with self.assertRaises((ValueError,FileNotFoundError,KeyError)):check(self.root,mode)
 def test_wrong_pin(self):
  self.edit('lock.json',lambda a:a.update(core='old'))
  with self.assertRaisesRegex(ValueError,'core hash'):check(self.root,'setup')
 def test_unrecorded_replacement(self):
  (self.root/'shader.h').write_text('// another engine')
  with self.assertRaisesRegex(ValueError,'unlocked'):check(self.root,'setup')
 def test_wrong_shader_even_with_new_proof(self):
  self.edit('review/render.json',lambda a:a.update(tracer='new renderer'))
  self.edit('review/proof.json',lambda a:a.update({'review/render.json':stills.digest(self.root/'review/render.json')}))
  with self.assertRaisesRegex(ValueError,'shader'):check(self.root,'stills')
 def test_changed_image(self):
  shutil.copyfile(self.root/'review/pump-side.webp',self.root/'review/pump-reflection.webp')
  with self.assertRaisesRegex(ValueError,'changed'):check(self.root,'stills')
 def test_veto(self):
  row=dict(passed=True,reviewer='synthetic fixture',feedback='test only',scale=True,surface=True,lighting=True,composition=True,realism=False)
  record=dict(proof=stills.digest(self.root/'review/proof.json'),sets={'pump':row})
  (self.root/'review/approval.json').write_text(json.dumps(record))
  with self.assertRaisesRegex(ValueError,'visual veto'):check(self.root,'art')
 def test_moved_old_project(self):
  self.assertFalse(stills.legacy(self.root))
  self.assertTrue(stills.legacy(stills.repo/'films/passenger73'))
if __name__=='__main__':unittest.main()
