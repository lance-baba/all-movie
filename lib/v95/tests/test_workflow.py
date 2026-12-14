import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from common import ROOT, HERE, read, save, freeze, sha, verify_release
from movie import create
from axis import measure
from accept import BAKE, identity, library, check_study
from rough import assemble

class Workflow(unittest.TestCase):
    def setUp(self):
        tmp=tempfile.TemporaryDirectory(dir=ROOT/'lab')
        self.addCleanup(tmp.cleanup)
        self.d=Path(tmp.name)
        self.project=self.d/'study'
        create(self.project,'校验')

    def test_same_take_cannot_be_overwritten(self):
        with self.assertRaises(ValueError):
            create(self.project,'another')
        (self.project/'review').mkdir()
        with self.assertRaisesRegex(ValueError,'archive'):
            freeze(self.project)

    def test_locked_core(self):
        freeze(self.project)
        check_study(self.project,'setup',verify_release())
        (self.project/'scene.h').write_text('changed')
        with self.assertRaisesRegex(ValueError,'unlocked'):
            check_study(self.project,'setup',verify_release())

    def test_cannot_freeze_substituted_entry(self):
        (self.project/'main.cpp').write_text('int main(){}')
        with self.assertRaisesRegex(ValueError,'driver changed'):
            freeze(self.project)

    def test_include_shadow(self):
        (self.project/'engine.h').write_text('// local')
        with self.assertRaisesRegex(ValueError,'shadows'):
            freeze(self.project)

    def test_experiment_cannot_be_default(self):
        p=self.project/'profile.json'
        save(p,dict(read(p),experiments=["sea"]))
        with self.assertRaisesRegex(ValueError,'research'):
            freeze(self.project)

    def test_motion_mismatch(self):
        for name in BAKE:(self.d/name).write_bytes(name.encode())
        expected={name:sha(self.d/name) for name in BAKE}
        self.assertEqual(identity(self.d,expected),expected)
        (self.d/'mesh.bin').write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError,'geometry'):
            identity(self.d,expected)

    def test_two_names_are_not_two_meshes(self):
        cfg=dict(features={'f':'v'},samples={'f':{'0':'hall','1':'sea'}})
        rec=dict(reuse={'f':'reuse.json'},digest='hash')
        # Deliberately synthetic, temporary test-only records.
        entries={name:dict(mesh=name,speed=1,passed=True,reviewer="fixture",
                           feedback="unit test") for name in ['hall','sea']}
        row=dict(feature='f',digest='hash',sets=entries)
        save(self.d/'reuse.json',row)
        data={k:{'mesh.bin':k} for k in entries}
        library(self.d,cfg,rec,data)
        with self.assertRaisesRegex(ValueError,'distinct'):
            library(self.d,cfg,rec,dict(data,sea=data['hall']))
        entries['sea']['speed']=.5
        save(self.d/'reuse.json',row)
        with self.assertRaisesRegex(ValueError,'1x'):
            library(self.d,cfg,rec,data)
        with self.assertRaisesRegex(ValueError,'empty'):
            library(self.d,dict(features={}),rec,data)

    def test_axis(self):
        pose=[0,1,0,0,0,-1,70,1,1,0,0]
        points=[(450,250),(400,250),(350,250)]
        self.assertEqual(measure(pose,1000,points)['max_abs_px'],0)
        points[1]=(400,260)
        self.assertEqual(measure(pose,1000,points)['max_abs_px'],10)
        pose[8]=-1
        with self.assertRaises(ValueError):measure(pose,1000,points)

    def test_changed_reference_clip(self):
        (self.d/'b.mp4').write_bytes(b'different')
        with self.assertRaisesRegex(ValueError,'changed clip'):
            assemble(HERE/'qingling.json',self.d,self.d/'out')
        self.assertFalse((self.d/'out').exists())
