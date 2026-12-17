"""Real SSH signatures and short generated MP4s. No production key is read."""
import json, subprocess as sp, tempfile, unittest
from pathlib import Path
from unittest.mock import patch
import release_gate as g
import deliver

def write(p,o):
    p.write_text(json.dumps(o,sort_keys=True))

class Protocol(unittest.TestCase):
    def setUp(self):
        t=tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.tmp=Path(t.name)
        self.f=self.tmp/'lab/demo'
        self.root=r=self.f/'acceptance'
        r.mkdir(parents=True)
        self.out=self.tmp/'out.mp4'
        self.src=self.f/'master.mp4'
        key=self.tmp/'key'
        sp.run(['ssh-keygen','-q','-t','ed25519','-N','','-f',key],check=True)
        trust=self.tmp/'trusted'
        trust.write_text('v10-stills,v10-rough,v10-release '+key.with_suffix('.pub').read_text())
        for name,value in [('TRUST',trust),('ROOT',self.tmp)]:
            m=patch.object(g,name,value)
            m.start()
            self.addCleanup(m.stop)
        def git(*args):
            return sp.check_output(['git','-C',self.tmp,*args],text=True).strip()
        git('init','-q')
        git('-c','user.email=test@example.org','-c','user.name=Test','commit','-qm','fixture','--allow-empty')
        archive=self._testMethodName=='test_archive_integration'
        width,height=(1600,800) if archive else (1280,720)
        spp=49 if archive else 4
        for target,w,h,fps,audio in [(self.src,width,height,24,True),(r/'rough_audio.mp4',320,180,12,True),(r/'pilot.mp4',640,360,24,True)]:
            sp.run(['ffmpeg','-v','error','-f','lavfi','-i',f'testsrc2=s={w}x{h}:r={fps}',
                '-f','lavfi','-i','sine=sample_rate=48000','-t','0.5','-c:v','libx264','-threads','1',target],check=True)
        sp.run(['ffmpeg','-v','error','-i',r/'rough_audio.mp4','-an','-c:v','copy',r/'rough_muted.mp4'],check=True)
        self.cfg=cfg=dict(engine='sky-v10',workflow='V10',media='motion',width=width,height=height,frames=12,fps=24)
        if archive:cfg.update(engine='cinema-08-09',workflow='V9.5',shots=[{'peak':4}],strata=7)
        write(self.f/'profile.json',cfg)
        movie=g.sha(self.src)
        write(self.f/'scope.json',dict(scope='production',probes='screen'))
        write(self.f/'metrics.json',dict(cfg,sha256=movie,dimensions=[width,height],screen='screen'))
        git('add','.')
        git('-c','user.email=test@example.org','-c','user.name=Test','commit','-qm','inputs')
        plan=dict(cfg,scopeHash=g.sha(self.f/'scope.json'),adapter='audit-release' if archive else 'web-release',scope='production',project='lab/demo',source=git('rev-parse','HEAD'),
          profile=g.sha(self.f/'profile.json'),limits=dict(preview=5,production=2),spp=spp,risks=[4],
          rough=dict(width=320,height=180,frames=6,fps=12),pilot=dict(width=640,height=360,frames=12,fps=24))
        write(r/'plan.json',plan)
        self.plan=plan
        self.log=dict(preview=[dict(spp=1,errors={'4':2})],production=[dict(spp=4,errors={'4':1})])
        if archive:
            self.log['production']=[dict(spp=t,errors={'4':3 if t<49 else 1}) for t in [4,9,16,25,36,49]]
        previous=g.sha(r/'plan.json')
        for stage,fields in g.STAGES.items():
            files={}
            for field in fields:
                if field in ('rough_audio','rough_muted','pilot'):
                    files[field]=g.sha(r/(field+'.mp4'))
                    continue
                record={'sampling':self.log,'risk_review':[4]}.get(field,['fixture'])
                if field=='visual_refs':
                    from PIL import Image
                    board=r/'board.png'
                    Image.new('RGB',(640,360)).save(board)
                    h=g.sha(board)
                    board.rename(r/(h+'.png'))
                    record=[dict(subject='fixture',frames=[4],structure='shape',material='texture',
                        difference='tone',decision='approve',board=h,
                        sources=['https://example.org/a','https://example.org/b'])]
                p=r/(field+'.json')
                write(p,dict(plan=g.sha(r/'plan.json'),stage=field,passed=True,records=record,movie=movie,
                      speed=1,frames=12,spp=spp,screen='screen'))
                files[field]=g.sha(p)
            p=r/(stage+'.json')
            write(p,dict(stage=stage,previous=previous,files=files,decision='approve',movie=movie,name=self.src.name))
            sp.run(['ssh-keygen','-Y','sign','-q','-n','all-movie-v10-'+stage,'-f',key,p],check=True)
            previous=g.sha(p)

    def run_gate(self):
        deliver.deliver(self.f,self.src,self.out)
    def blocked(self):
        with self.assertRaises((ValueError,sp.CalledProcessError,OSError)):self.run_gate()
        self.assertFalse(self.out.exists())
    def test_stage_boundary(self):
        (self.root/'release.json.sig').unlink()
        for phase in ('stills','rough'):
            self.assertEqual(len(g.verify(self.f,None,'web-release',self.cfg,phase)),64)
        self.blocked()
    def test_complete(self):
        self.run_gate()
        self.assertEqual(g.sha(self.src),g.sha(self.out))
        with self.assertRaises(ValueError):self.run_gate()
    def test_attacks(self):
        r=self.root
        for name in ['stills.json.sig','rough.json.sig','release.json.sig','playback.json',
                     'batch.json','sampling.json','rough_muted.mp4','plan.json','pilot.mp4']:
            with self.subTest(name=name):
                p=r/name
                raw=p.read_bytes()
                p.write_bytes(b'{}')
                self.blocked()
                p.write_bytes(raw)
        with patch.object(g,'TRUST',self.tmp/'missing'):self.blocked()
        self.src.write_bytes(b'substitute')
        self.blocked()
    def test_scope_and_sampling(self):
        write(self.f/'scope.json',{'scope':'pilot only'})
        self.blocked()
        self.log['production'][0]['errors']['4']=3
        with self.assertRaises(ValueError):g.sampling(self.plan,self.log)
        self.log['production'].append(dict(spp=9,errors={'4':1}))
        self.plan['spp']=9
        g.sampling(self.plan,self.log)
        self.log['production'][1]['spp']=16
        with self.assertRaises(ValueError):g.sampling(self.plan,self.log)
    def test_wrong_key(self):
        k=self.tmp/'other'
        sp.run(['ssh-keygen','-q','-t','ed25519','-N','','-f',k],check=True)
        g.TRUST.write_text('v10-stills '+k.with_suffix('.pub').read_text())
        self.blocked()
    def test_changed_source(self):
        (self.f/'scope.json').write_text('{"scope":"production","probes":"screen","extra":true}')
        self.blocked()
    def test_wrong_phase(self):
        (self.root/'release.json.sig').write_bytes((self.root/'stills.json.sig').read_bytes())
        self.blocked()
    def test_archive_integration(self):
        # A valid detached approval does not replace the original action archive.
        self.assertEqual(deliver.route(self.f),'audit-release')
        self.assertEqual(g.verify(self.f,self.src,'audit-release',self.cfg),g.sha(self.src))
        g.technical(self.src,self.cfg)
        with self.assertRaises(sp.CalledProcessError) as error:self.run_gate()
        self.assertIn('archive.py',str(error.exception.cmd))
        self.assertFalse(self.out.exists())
    def test_ratio(self):
        for w,h in [(1280,640),(1280,720)]:
            write(self.f/'profile.json',dict(self.cfg,width=w,height=h))
            if h==640:
                with self.assertRaises(ValueError):deliver.route(self.f)
            else:self.assertEqual(deliver.route(self.f),'web-release')
        write(self.f/'profile.json',dict(self.cfg,engine='cinema-08-09',workflow='V9.5',strata=7))
        self.blocked()

class References(unittest.TestCase):
    def test_board_and_coverage(self):
        from PIL import Image
        with tempfile.TemporaryDirectory() as d:
            root=Path(d)
            p=root/'board.png'
            Image.new('RGB',(640,360)).save(p)
            h=g.sha(p)
            p=p.rename(root/(h+'.png'))
            row=dict(subject='wing',structure='wrist',material='barbs',difference='ends',
                     decision='approve',sources=['https://a.org/1','https://b.org/2'],
                     frames=[4],board=h)
            g.visual_refs(root,[row],[4])
            for change in [dict(decision='reject'),dict(sources=row['sources'][:1]),
                           dict(material=''),dict(frames=[3]),dict(board='0'*64)]:
                with self.assertRaises(ValueError):g.visual_refs(root,[dict(row,**change)],[4])
            with self.assertRaises(ValueError):g.visual_refs(root,[row],[4,5])
            p.write_bytes(b'changed')
            with self.assertRaises(ValueError):g.visual_refs(root,[row],[4])
