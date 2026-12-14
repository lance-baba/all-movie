"""Use the real locked shots and disposable negative controls. No art approvals."""
from copy import deepcopy
from pathlib import Path
import json
import shutil
import tempfile
import unittest
from unittest.mock import patch

import numpy as np
from PIL import Image
import screen
import studio
from quality import guard as g, form, shapes, capture

def write(path, value):
    path.write_text(json.dumps(value))

class Quality(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.assets,cls.receipt=g.library()
        cls.base=g.ROOT/'lab/haiyan'
        cls.cfg=g.read(cls.base/'profile.json')
        cls.rec=g.read(cls.base/'review/render.json')
        cls.proof=g.sha(cls.base/'review/proof.json')

    def setUp(self):
        tmp=tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.temp=Path(tmp.name)

    def test_old_batch_cannot_be_restored_by_changing_notes(self):
        old=g.ROOT/'lab/ferry'
        study=self.temp/'old'
        shutil.copytree(old/'review',study/'review')
        doc=g.read(study/'review/internal.json')
        doc['sets']['ferry'].update(decision='submit',blockers=[])
        write(study/'review/internal.json',doc)
        out=self.temp/'out'
        with self.assertRaisesRegex(ValueError,'否决首版海燕号'):
            screen.package(study,out,g.read(old/'profile.json'),g.read(study/'review/render.json'),
                           g.sha(study/'review/proof.json'),studio.CRITERIA)
        self.assertFalse(out.exists())

    def test_measured_ship_sections(self):
        old,new=[self.assets[name] for name in ('haiyan-v1','haiyan-v2')]
        self.assertEqual(len(set(old['observed']['widths_m'])),1)
        with self.assertRaisesRegex(ValueError,'box-like'):
            shapes.validate(old['observed'],old['spec'])
        shapes.validate(new['observed'],new['spec'])

    def test_control_receipt_covers_both_poses(self):
        report=g.read(g.HERE/'checked.json')
        for name in ('signal-v1','radio-v1'):
            row=report['objects'][name]
            self.assertGreater(row['shared_mae'],2)
            self.assertLess(row['split_mae'],.5)
            self.assertLessEqual(row['delta']['changed_channels'],1)

    def test_material_change_blocks_all(self):
        shadow=self.temp/'quality'
        shutil.copytree(g.HERE,shadow)
        with patch.object(g,'HERE',shadow):
            with (shadow/'fabric.h').open('a') as f:
                f.write('// untested finish')
            with self.assertRaisesRegex(ValueError,'replay required'):
                g.machine(self.base,self.cfg,self.rec,self.proof)

    def test_fixed_shot_drift(self):
        for key in ('side','hero','bounce','surface','mesh.bin'):
            changed=deepcopy(self.rec)
            changed['sets']['haiyan'][key]='0'*64
            with self.assertRaisesRegex(ValueError,'drift|stale shape'):
                g.machine(self.base,self.cfg,changed,self.proof)

    def test_revised_still_exports(self):
        out=self.temp/'export'
        screen.package(self.base,out,self.cfg,self.rec,self.proof,studio.CRITERIA)
        self.assertEqual(g.sha(out/'haiyan.webp'),g.sha(self.base/'review/haiyan-hero.webp'))
        self.assertEqual({p.name for p in out.iterdir()},{'index.html','haiyan.webp'})

    def test_missing_or_stale_crosscheck(self):
        shutil.copytree(self.base/'review',self.temp/'review')
        p=self.temp/'review/objects/recheck.json'
        write(p,dict(proof=self.proof,controls=self.receipt,measurements='old'))
        with self.assertRaisesRegex(ValueError,'repeat all'):
            g.machine(self.temp,self.cfg,self.rec,self.proof)
        p.unlink()
        with self.assertRaises(FileNotFoundError):
            g.machine(self.temp,self.cfg,self.rec,self.proof)

    def test_note_cannot_replace_shape(self):
        shutil.copytree(self.base/'review',self.temp/'review')
        Image.new('L',(1152,240)).save(self.temp/'review/objects/haiyan/ship.png')
        with self.assertRaisesRegex(ValueError,'changed shape'):
            g.machine(self.temp,self.cfg,self.rec,self.proof)

    def test_new_study_requires_inventory(self):
        for subjects in (None,{},dict(haiyan={})):
            with self.assertRaisesRegex(ValueError,'inventory|missing subjects'):
                g.inventory(dict(self.cfg,subjects=subjects),'new',self.assets)

    def test_no_self_approval(self):
        shutil.copytree(self.base/'review',self.temp/'review')
        doc=self.temp/'review/objects/inspection.json'
        obj=g.read(doc)
        obj['sets']['haiyan']['ship']['blockers']=['toy silhouette']
        write(doc,obj)
        with self.assertRaisesRegex(ValueError,'withheld object'):
            screen.ready(self.temp,self.cfg,self.rec,self.proof,studio.CRITERIA)

    def test_crew_region_during_local_repair(self):
        ref=self.assets['signal-v1']
        spec=dict(protect={'hero':[760,210,980,680]})
        out=self.temp/'review'
        out.mkdir()
        master=out/'alternate-hero.webp'
        with Image.open(g.ROOT/'lab/ferry/review/quay-hero.webp') as original:
            im=original.convert('RGB')
        im.putpixel((10,10),(255,255,255))
        im.save(master,lossless=True)
        form.unchanged(self.temp,'alternate',spec,ref)
        im.putpixel((877,446),(255,255,255))
        im.save(master,lossless=True)
        with self.assertRaisesRegex(ValueError,'changed protected pixels'):
            form.unchanged(self.temp,'alternate',spec,ref)

    def test_unseen_subject_and_changed_mesh(self):
        # Tetrahedron, unrelated to either ferry or crew. No set-name whitelist.
        cache=self.temp/'bake'
        (cache/'3').mkdir(parents=True)
        mesh=np.zeros((4,3,10),dtype='<f4')
        mesh[:,:,:3]=np.array([[0,0,0],[1,0,0],[0,1,0],[0,0,1]])[
            [[0,1,2],[0,1,3],[0,2,3],[1,2,3]]]
        path=cache/'3/mesh.bin'
        mesh.tofile(path)
        spec=dict(mode='new',kind='marker',faces=[0,4],size_m=[[.9,1.1]]*3)
        cfg=dict(sets={'garden':3},subjects={'garden':{'marker':spec}})
        write(self.temp/'profile.json',cfg)
        form.prepare(self.temp,cache)
        forms=self.temp/'forms'
        with self.assertRaises(FileNotFoundError):
            form.review(self.temp,cfg)
        note=dict(decision='retain',blockers=[],outline='sloping',scale='one metre',use='marker')
        write(forms/'review.json',dict(reviewer='test',measured=g.sha(forms/'measured.json'),
                                      sets={'garden':{'marker':note}}))
        form.review(self.temp,cfg)
        mesh[:,:,0]*=1.05
        mesh.tofile(path)
        capture.capture(self.temp,cache)
        with self.assertRaisesRegex(ValueError,'geometry changed'):
            form.review(self.temp,cfg,final=True)

if __name__=='__main__':
    unittest.main()
