"""Synthetic fixtures stay inside TemporaryDirectory, never approve real material."""
import tempfile,unittest,json,copy
from unittest.mock import patch
from pathlib import Path
from PIL import Image
import studio as st
from regression import old_failure

class Tests(unittest.TestCase):
    def setUp(self):
        t=tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.root=Path(t.name)
        self.d=self.root/'0'
        self.d.mkdir()
        self.row=dict(id=0,set='mill',start=0,stop=.8,risk='occlusion',peak=28)
        self.data=dict(sets={'mill':3},shots=[self.row],cuts=[[0,71]],frames=72,width=16,strata=7,fps=24)
        self.cfg=dict(width=16,controlWidth=8,strata=7,sets={'mill':3})
        self.doc=dict(key='example',shot=0,files={})
        for i,f in enumerate(st.evidence(self.row,0,71)[0]):
            if f.endswith('ppm'):
                w=8 if f.startswith('control') else 16
                Image.new('RGB',(w,w//2),(i,20,33)).save(self.d/f)
            else:(self.d/f).write_text('synthetic stub')
            self.doc['files'][f]=st.sha(self.d/f)
        self.note=dict(passed=True,reviewer='fixture',feedback='fixture',source='unit test',speed=1,notes={})
        for k in (*st.CRITERIA,'movement','continuity'):
            self.note[k]=True
            self.note['notes'][k]='synthetic test'
        self.save()
    def save(self):
        (self.d/'record.json').write_text(json.dumps(self.doc))
        self.note['record']=st.sha(self.d/'record.json')
        (self.d/'review.json').write_text(json.dumps(self.note))
    def check(self):
        with patch.object(st,'video'):
            st.validate(self.d,self.row,0,71,'example',self.cfg)
    def test_positive_structure(self):
        st.shotlist(self.data,self.cfg)
        self.check()
    def test_set_change(self):
        self.data['sets']['mill']=2
        with self.assertRaises(ValueError):st.shotlist(self.data,self.cfg)
    def test_rough_with_actual_encoder(self):
        # Exercise the real V9.5 editor with a temporary synthetic test pattern.
        clip='0/pilot.mp4'
        st.sp.run(['ffmpeg','-v','error','-y','-f','lavfi','-i','testsrc2=s=16x8:r=24:d=3',
                   '-c:v','libx264',self.root/clip],check=True)
        self.doc['files']['pilot.mp4']=st.sha(self.root/clip)
        self.save()
        edl=dict(sources={clip:st.sha(self.root/clip)},shots=[{'file':clip,'in':0,'out':72,'cue':'test'}])
        (self.root/'edl.json').write_text(json.dumps(edl))
        st.sp.run([st.sys.executable,st.ROOT/'lib/v95/movie.py','rough',self.root/'edl.json',
                   self.root,self.root/'edit'],check=True)
        path=self.root/'edit/rough.json'
        doc=st.read(path)
        doc.update(key='example',records=[self.note['record']],reviewer='fixture',observations='test',speed=1)
        path.write_text(json.dumps(doc))
        st.clearance(self.root,[self.row],self.data,'example',self.cfg)
        (self.root/'1').mkdir()
        with self.assertRaises(ValueError):st.clearance(self.root,[self.row],self.data,'example',self.cfg)
    def test_25_samples(self):
        self.data['strata']=5
        with self.assertRaises(ValueError):st.shotlist(self.data,self.cfg)
    def test_missing_shot(self):
        self.data['cuts'].append([72,167])
        with self.assertRaises(ValueError):st.shotlist(self.data,self.cfg)
    def test_new_view(self):
        with self.assertRaises(ValueError):st.validate(self.d,self.row,0,71,'different camera',self.cfg)
    def test_missing_review(self):
        (self.d/'review.json').unlink()
        with self.assertRaises(OSError):self.check()
    def test_silence_is_not_consent(self):
        self.note['notes']['scale']=''
        self.save()
        with self.assertRaises(ValueError):self.check()
    def test_changed_trial(self):
        (self.d/'pilot.mp4').write_text('different')
        with self.assertRaises(ValueError):self.check()
    def test_zero_response(self):
        (self.d/'control1.ppm').write_bytes((self.d/'control-1.ppm').read_bytes())
        self.doc['files']['control1.ppm']=st.sha(self.d/'control1.ppm')
        self.save()
        with self.assertRaises(ValueError):self.check()
    def test_wrong_speed(self):
        self.note['speed']=.25
        self.save()
        with self.assertRaises(ValueError):self.check()
    def test_realism_veto(self):
        self.note['realism']=False
        self.save()
        with self.assertRaises(ValueError):self.check()
    def test_missing_rough(self):
        with patch.object(st,'video'):
            with self.assertRaises(OSError):st.clearance(self.root,[self.row],self.data,'example',self.cfg)
    def test_real_archive(self):
        self.assertEqual(old_failure()['missing_both'],[2,3,6,7,9])
    def test_short_shot(self):
        self.assertEqual(list(st.window(25,30,27)),list(range(25,31)))
        self.assertIn(294,st.window(181,294,294))

    def test_moving_rig_requires_same_rest_pose_and_binary(self):
        study=self.root/'study'
        plan=self.root/'profile.json'
        cfg=dict(self.data,study='study',motionRenderer='procedural-v1')
        exe=self.root/'motion'
        exe.write_bytes(b'binary')
        lock=self.root/'lock.json'
        lock.write_text(json.dumps(dict(renderer=st.sha(exe))))
        for d in ('rest','3'):
            (self.root/d).mkdir()
            for name in ('mesh.bin','volume.cfg'):
                (self.root/d/name).write_bytes(name.encode())
        def bind():
            return st.bind_motion(study,plan,cfg,self.cfg,'base',self.root)
        with patch.object(st.sp,'run') as cmd:
            key,rig=bind()
            cmd.assert_called_once()
            self.assertEqual(rig['moving'],st.sha(exe))
            self.assertEqual(key,st.bind_motion(study,plan,cfg,self.cfg,'base')[0])
            self.assertNotEqual(key,'base')
            (self.root/'rest/mesh.bin').write_bytes(b'drift')
            with self.assertRaisesRegex(ValueError,'rest pose'):bind()
            exe.write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError,'binary'):bind()
    def test_weather_control_outside_rain_scene(self):
        self.assertNotIn(128,st.evidence(self.row,0,71)[1])
        self.assertIn(128,st.evidence(dict(self.row,weather=True),0,71)[1])
    def test_changed_program_during_shoot(self):
        (self.root/'motion').write_bytes(b'new build')
        with self.assertRaisesRegex(ValueError,'renderer changed'):
            st.render(self.root,dict(self.cfg,moving='old'),self.row,0,71,17,self.d/'17.ppm')

if __name__=='__main__':unittest.main()
