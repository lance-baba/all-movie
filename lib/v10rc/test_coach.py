"""Negative controls use copies. None of the tests can issue a decision."""
import unittest
from copy import deepcopy
from pathlib import Path
from coach.audit import verify
from studio import read,sha

class Study(unittest.TestCase):
    def setUp(self):
        path=Path(__file__).resolve().parents[2]/'lab/carriage'
        self.profile=read(path/'profile.json')
        self.records=read(path/'review/render.json')['sets']
        self.digest=sha(path/'review/proof.json')
        self.report=read(path/'review/reuse.json')
    def check(self):
        verify(self.report,self.profile,self.records,self.digest)
    def test_reference(self):
        self.check()
    def test_layout_copy(self):
        self.records['court']=deepcopy(self.records['harbor'])
        with self.assertRaisesRegex(ValueError,'duplicate layouts'):self.check()
    def test_missing_tire(self):
        self.records['court']['diagnostic']['wheel_floor_mm'].pop()
        with self.assertRaisesRegex(ValueError,'wheel clearance'):self.check()
    def test_float(self):
        self.records['harbor']['diagnostic']['wheel_floor_mm'][1]=5
        with self.assertRaisesRegex(ValueError,'wheel clearance'):self.check()
    def test_obstructed_components(self):
        for row in self.records['court']['diagnostic']['views']:row['use']=0
        with self.assertRaisesRegex(ValueError,'visible asset'):self.check()
    def test_different_pixels(self):
        self.report['sets']['court']['hero.ppm'][1]='test'
        with self.assertRaisesRegex(ValueError,'failed replay'):self.check()
    def test_no_shared_body(self):
        self.report['vehicle']['shared_faces']=0
        with self.assertRaisesRegex(ValueError,'vehicle'):self.check()
    def test_unbound_report(self):
        self.report['proof']='unbound'
        with self.assertRaisesRegex(ValueError,'wrong proof'):self.check()
    def test_bad_scale(self):
        self.report['vehicle']['body_width_m']=2.5
        with self.assertRaisesRegex(ValueError,'scale'):self.check()
    def test_dead_paint(self):
        self.report['optical_checks']['court']['reflection']['enamel']['responding']=0
        with self.assertRaisesRegex(ValueError,'no response'):self.check()
    def test_replaced_diagnostic(self):
        self.report['inspection_sources']['coverage.cpp']='old'
        with self.assertRaisesRegex(ValueError,'changed diagnostic'):self.check()
    def test_two_shots_of_same_set(self):
        del self.records['harbor']
        with self.assertRaisesRegex(ValueError,'both sets'):self.check()

if __name__=='__main__':unittest.main()
