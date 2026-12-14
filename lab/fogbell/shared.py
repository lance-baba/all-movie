"""Use only the verified scene definitions, not the still CLI entry point."""
from pathlib import Path
import json,hashlib
def prepare(d):
    source=Path('../sunbreak/main.cpp')
    data=source.read_bytes()
    lock=json.loads(Path('lock.json').read_text())
    if hashlib.sha256(data).hexdigest()!=lock['files'][str(source)]:
        raise ValueError('different scene source')
    before,marker,_=data.partition(b'\nint main(int argc,char**argv){')
    if not marker or not before.endswith(b'#include "shutter.h"'):
        raise ValueError('set entry changed')
    (d/'set.inc').write_bytes(before+b'\n')

def mesh_inputs(d):
    """Pass a checked bake to one driver, using RAM if the optional file is absent."""
    import os, tempfile, subprocess as sp
    root=Path(json.loads(Path('profile.json').read_text())['study'])
    expected=json.loads((root/'review/render.json').read_text())['sets']['headland']['mesh.bin']
    path=(d/'7/mesh.bin').resolve()
    kwargs={}
    if not path.is_file():
        fd=os.memfd_create('fogbell',flags=0)
        path=Path('/proc/self/fd')/str(fd)
        kwargs['pass_fds']=(fd,)
        with tempfile.TemporaryDirectory(dir=d) as tmp:
            (Path(tmp)/'mesh.bin').symlink_to(path)
            sp.run([d/'lens'],cwd=tmp,check=True,**kwargs)
    with path.open('rb') as f:
        if hashlib.file_digest(f,'sha256').hexdigest()!=expected:raise ValueError('different exported mesh')
    return dict(env=dict(os.environ,FOGBELL_MESH=str(path)),**kwargs)
