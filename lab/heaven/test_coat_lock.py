"""Ensure the new optical hooks cannot silently carry scene or shape edits."""
import tempfile, unittest, shutil, subprocess
from pathlib import Path
import lighting

class OpticalLock(unittest.TestCase):
    def test_exact_changes(self):
        def prior(name):
            return subprocess.check_output(['git','show','9866b99feadb90193728bfa595822b64672f708b:lab/heaven/'+name],cwd=lighting.ROOT).decode()
        now=lighting.ROOT/'lab/heaven'
        lines=(now/'creatures.h').read_text().splitlines(keepends=True)
        kept=[line for line in lines if not line.strip().startswith(('Keratin::bind(','Keratin::reset('))]
        self.assertEqual(len(lines)-len(kept),2)
        self.assertEqual(''.join(kept),prior('creatures.h'))
        self.assertEqual((now/'main.cpp').read_text(),prior('main.cpp'))
    def test_mutations(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            for path in ['lab/sky-gate','lab/daylight','films/skyroad','lib/v10/vendor']:
                (root/path).parent.mkdir(parents=True,exist_ok=True)
                (root/path).symlink_to(lighting.ROOT/path)
            lab=root/'lab/heaven'
            lab.mkdir()
            old=lighting.ROOT/'lab/heaven'
            for src in [old/'build',old/'main.cpp',*old.glob('*.h')]:
                shutil.copy(src,lab/src.name)
            lighting.verify(root)
            for file in ['build','keratin.h','stone.h','air.h','creatures.h','main.cpp']:
                p=lab/file
                data=p.read_bytes()
                p.write_bytes(data.replace(b'Keratin::bind(',b'Keratin::bind( ') if file=='creatures.h' else data+b' ')
                with self.assertRaises(ValueError):lighting.verify(root)
                p.write_bytes(data)
if __name__=='__main__':unittest.main()
