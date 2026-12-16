"""Prove that the archived lock is reproducible and rejects environment edits."""
import unittest,subprocess,tempfile
from pathlib import Path
import lighting

class LightLock(unittest.TestCase):
    def test_current(self):
        lighting.verify()

    def test_prior_and_mutations(self):
        with tempfile.TemporaryDirectory() as t:
            top=Path(t)
            archive=subprocess.check_output(['git','archive',lighting.BASE,
                      'lab/heaven','lab/daylight','lab/sky-gate','lib/v10/vendor','films/skyroad'],cwd=lighting.ROOT)
            subprocess.run(['tar','-xf','-','-C',t],input=archive,check=True)
            lighting.verify(top)
            for name in ('air.h','stone.h','bounce.h','main.cpp','build','creatures.h'):
                with self.subTest(name):
                    p=top/'lab/heaven'/name
                    data=p.read_bytes()
                    p.write_bytes(data+b'\n// outside the dragon\n')
                    with self.assertRaisesRegex(ValueError,'fixed environment'):
                        lighting.verify(top)
                    p.write_bytes(data)

if __name__=='__main__':
    unittest.main()
