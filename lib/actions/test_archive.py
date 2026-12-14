"""All approval data is synthetic and exists only inside a temporary directory."""
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch
import archive as ar


def edit(path, data):
    path.write_text(json.dumps(data))


class Archive(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        mock = patch.object(ar, 'HERE',self.root)
        mock.start()
        self.addCleanup(mock.stop)
        ar.write(self.root/'report.json',{'checks':[]})
        self.film = self.root/'short'
        self.cut = self.film/'profile.json'
        ar.write(self.cut,dict(cuts=[[0,35],[36,59]]))
        ar.begin(self.film,'profile.json')
        self.log = self.film/'actions.json'
        self.data = ar.read(self.log)
        self.data['shots'][0]['actions']=[dict(id='toy',status='passed',note='S01')]
        self.data['shots'][1]['reason']='static'
        edit(self.log,self.data)
        self.src = self.film/'action-takes/toy'
        ar.write(self.src/'take.json', dict(title='test', sources=['toy.js'], params={'x':1},
            run='open preview', contacts='centre', curve='linear', note='fixture',preview='test.html'))
        (self.src/'toy.js').write_text('document.body.textContent=42')
        (self.src/'test.html').write_text('<script src="toy.js"></script>')

    def test_capture(self):
        ar.wrap(self.film)
        ar.check(self.film)
        (self.src/'toy.js').write_text('changed')
        with self.assertRaisesRegex(ValueError,'archive mismatch'):
            ar.check(self.film)
        with self.assertRaisesRegex(ValueError,'archive mismatch'):
            ar.wrap(self.film)

    def test_shots(self):
        self.data['shots'][1]['reason']=''
        edit(self.log,self.data)
        with self.assertRaisesRegex(ValueError,'reason'):
            ar.wrap(self.film)
        self.data['shots'].pop()
        edit(self.log,self.data)
        with self.assertRaisesRegex(ValueError,'coverage'):
            ar.wrap(self.film)
        edit(self.cut,dict(cuts=[[0,65]]))
        with self.assertRaisesRegex(ValueError,'changed cut list'):
            ar.wrap(self.film)

    def test_files(self):
        with self.assertRaises(ValueError):
            ar.slug('../bad')
        with self.assertRaises(ValueError):
            ar.file(self.film,'../report.json')
        (self.src/'toy.js').unlink()
        with self.assertRaises(ValueError):
            ar.wrap(self.film)

    def test_admit(self):
        ar.wrap(self.film)
        ar.prepare('toy')
        folder = self.root/'evidence/toy'
        path = folder/'cases.json'
        data = ar.read(path)
        cases = data['cases']
        for i,c in enumerate(cases):
            c.update(prop=f'p{i}', geometry=f'p{i}.json', scene=f's{i%2}', mesh=f's{i%2}.bin',
                     preview=f'p{i}.mp4', params={'x':i}, speed=1, passed=True,
                     reviewer='test',feedback='test only',contact='frame 2')
            edit(folder/c['geometry'], [[0,0,0],[1,0,0],[0,i+1,0],[0,0,1]])
            (folder/c['mesh']).write_bytes(bytes([i%2]))
            subprocess.run(['ffmpeg','-nostdin','-v','error','-f','lavfi','-i',
                'testsrc2=s=160x90:r=12:d=0.5','-vf',f'hue=h={i*65},eq=brightness={i*.1}',
                '-threads','1',folder/c['preview']],check=True)
        edit(path,data)
        with self.assertRaisesRegex(ValueError,'approval.json'):
            ar.admit('toy')
        for field,value,reason in [('speed',.25,'1x'),('passed',False,'1x'),('preview','p0.mp4','footage'),
            ('mesh','s0.bin','different sets'),('prop','p0','repeated prop'),('geometry','p0.json','geometry')]:
            original = cases[1][field]
            cases[1][field]=value
            edit(path,data)
            with self.assertRaisesRegex(ValueError,reason):
                ar.review('toy')
            cases[1][field]=original
        edit(path,data)
        original=ar.read(folder/'p1.json')
        edit(folder/'p1.json',[[2*x+5 for x in row] for row in reversed(ar.read(folder/'p0.json'))])
        with self.assertRaisesRegex(ValueError,'geometry'):
            ar.review('toy')
        edit(folder/'p1.json',original)
        ar.write(folder/'approval.json',dict(digest=ar.review('toy'),approved=True,
            reviewer='test fixture',feedback='test only'))
        ar.admit('toy')
        ar.approved('toy')
        (folder/'s1.bin').write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError,'stale sign-off'):
            ar.approved('toy')


if __name__=='__main__':
    unittest.main()
