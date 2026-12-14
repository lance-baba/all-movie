"""Use only the verified scene definitions, not the still CLI entry point."""
from pathlib import Path
import json,hashlib
def prepare(d):
    source=Path('../headland/main.cpp')
    data=source.read_bytes()
    lock=json.loads(Path('lock.json').read_text())
    if hashlib.sha256(data).hexdigest()!=lock['files'][str(source)]:
        raise ValueError('different scene source')
    before,marker,_=data.partition(b'\nint main(int argc,char**argv){')
    if not marker or not before.endswith(b'#include "shutter.h"'):
        raise ValueError('set entry changed')
    (d/'set.inc').write_bytes(before+b'\n')
