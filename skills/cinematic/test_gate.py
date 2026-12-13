from unittest.mock import patch
import tempfile,unittest,hashlib,json
from pathlib import Path
from gate import check

class Gate(unittest.TestCase):
 def setUp(self):
  stub=patch("stills.legacy",return_value=True)
  stub.start()
  self.addCleanup(stub.stop)
  temp=tempfile.TemporaryDirectory()
  self.addCleanup(temp.cleanup)
  self.root=r=Path(temp.name)
  (r/'review').mkdir()
  def write(name,s):
   data=s if isinstance(s,str) else json.dumps(s)
   (r/name).write_text(data)
   return hashlib.sha256(data.encode()).hexdigest()
  self.write=write
  files={'WORKSHEET.md':write('WORKSHEET.md','test'),'profile.json':write('profile.json',dict(engine='test',fps=24,frames=3,cuts=[[0,2]],features={'f':'011'},samples={'f':{'0':'a','1':'b'}}))}
  lock=write('lock.json',dict(engine='test',files=files))
  write('REVIEW.md','test')
  for i in [0,1]:write(f'review/00{i}-011.webp','fixture')
  write('review/switches.json',{'0':{'011':[1,.2]},'1':{'011':[1,.4]}})
  rec=dict(lock=lock,digest=write('SHA256SUMS','test'),technical_pass=True,technical=dict.fromkeys(['decode','cuts','audio','frames','playback'],'REVIEW.md'),normal_speed_review={'passed':False})
  write('review/results.json',rec)
 def test_preview_only(self):
  check(self.root,'preview')
  with self.assertRaises(ValueError):check(self.root,'release')
 def test_changed(self):
  self.write('WORKSHEET.md','edited')
  with self.assertRaises(ValueError):check(self.root,'plan')
 def test_zero(self):
  self.write('review/switches.json',{'0':{'011':[0,0]}})
  with self.assertRaises(ValueError):check(self.root,'preview')
 def test_missing(self):
  (self.root/'REVIEW.md').unlink()
  with self.assertRaises(ValueError):check(self.root,'preview')
if __name__=='__main__':unittest.main()
