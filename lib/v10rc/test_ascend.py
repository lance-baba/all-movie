"""A stills adapter must never inherit motion clearance from the Tianque pilot."""
from pathlib import Path
import subprocess
import sys
import unittest
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]


class StudyScope(unittest.TestCase):
    def blocked(self, command, reason):
        with TemporaryDirectory() as work:
            result = subprocess.run(
                [sys.executable, '-B', 'lib/v10rc/studio.py', command, 'lab/ascend',
                 '--cache', work, '--trials', work, '--shot', '0'],
                cwd=ROOT, capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(reason, result.stdout + result.stderr)
            self.assertFalse(list(Path(work).iterdir()))

    def test_no_pilot(self):
        self.blocked('pilot', 'unapproved study: stills only')

    def test_no_trial_check(self):
        self.blocked('check', 'unapproved study: stills only')

    def test_missing_forms(self):
        self.blocked('submit', 'cottage.png')
