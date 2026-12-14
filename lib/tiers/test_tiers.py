import tempfile,unittest
from unittest.mock import patch
from route import choose,plan,pin,estimate,probes,sha,here
from reuse import st,film,cached,Path,pilot
from PIL import Image
import json

class Tests(unittest.TestCase):
    def test_routing(self):
        pin()
        good={'sprintOK':True,'qualityOK':True}
        self.assertEqual(choose('ordinary',[],good),'sprint')
        self.assertEqual(choose('ordinary',['glass'],good),'quality')
        self.assertEqual(choose('ordinary',[],None),'master')
        self.assertEqual(choose('ordinary',[],dict(good,sprintOK=False)),'quality')
        self.assertEqual(choose('key',[],dict(good,qualityOK=False)),'master')
        self.assertEqual(choose('ordinary',['contact'],good),'master')
        self.assertEqual(choose('reference',[],good),'master')
        with self.assertRaises(ValueError):choose('typo',[],good)
    def test_cuts(self):
        self.assertEqual(estimate([[0,7],[8,100]])['pilotWindowFrames'],80)
        with self.assertRaises(ValueError):estimate([[0,12],[14,16]])
    def test_fresh_probes(self):
        with tempfile.TemporaryDirectory() as t:
            tmp=Path(t)
            path=tmp/'profile.json'
            data=dict(shots=[dict(id=0,set='cargo',peak=0,risk='splash')],cuts=[[0,0]],fps=24,frames=1)
            path.write_text(json.dumps(data))
            files={}
            for level,value in [('master',10),('quality',11),('sprint',20)]:
                key=f'0/{level}/0.ppm'
                (tmp/key).parent.mkdir(parents=True)
                Image.new('RGB',(1600,800),(value,)*3).save(tmp/key)
                files[key]=sha(tmp/key)
            entry=dict(box=[100,10,380,300],files=files)
            (tmp/'probes.json').write_text(json.dumps(dict(profile=sha(path),kernel=sha(here/'kernel.json'),
                                                          shots={'0':entry})))
            roles={'0':dict(role='ordinary',hazards=[])}
            self.assertEqual(plan(data,roles,probes(path,tmp))[0]['draft'],'quality')
            self.assertEqual(plan(data,roles,{})[0]['draft'],'master')
            (tmp/key).write_bytes(b'changed')
            with self.assertRaises(ValueError):probes(path,tmp)
    def test_reuse(self):
        with tempfile.TemporaryDirectory() as t:
            tmp=Path(t)
            folder=tmp/'0'
            called=[]
            cfg={'width':16,'controlWidth':8}
            row=dict(id=0,peak=40,set='truck')
            def render(_,config,row,a,b,f,dest,mask=0):
                called.append((f,mask))
                w=config['controlWidth'] if mask else config['width']
                Image.new('RGB',(w,w//2),(f,mask+5,33)).save(dest)
            with patch.object(st,'render',render):
                pilot(None,cfg,row,0,79,folder,'fake')
                record=st.read(folder/'record.json')
                self.assertEqual(len(set(called)),len(called))
                self.assertEqual(len(record['retained']),70)
                (folder/'8.ppm').unlink()
                used=film(None,cfg,row,0,79,range(80),tmp/'out.mp4',folder,record)
                self.assertEqual(len(used),73)
                self.assertNotIn(8,used)
                st.video(tmp/'out.mp4',80,16)
                (folder/'7.ppm').write_bytes(b'drift')
                with self.assertRaises(ValueError):cached(folder,record,7)
                (folder/'40.ppm').unlink()
                with self.assertRaises(OSError):cached(folder,record,40)
if __name__=='__main__':unittest.main()
