"""Build an isolated cache experiment against the pinned key-echo-720 sources."""
from pathlib import Path
from hashlib import sha256
import subprocess,sys

here = Path(__file__).resolve().parent
film = here.parents[1]/'films/key-echo-720'
assets, output = [Path(v).resolve() for v in sys.argv[1:]]
if output == assets or output.is_relative_to(film):
    raise ValueError('Choose a separate build folder')
output.mkdir(exist_ok=True, parents=True)
subprocess.run(['python','../../skills/cinematic/gate.py','.','plan'], cwd=film, check=True)

def pinned(path, digest):
    b = path.read_bytes()
    if sha256(b).hexdigest() != digest:
        raise ValueError(f'Unsupported source {path}')
    return b.decode()

def replace(s, old, new):
    if s.count(old) != 1:
        raise ValueError(old)
    return s.replace(old,new)

tracer = pinned(assets/'tracer.h','3aeb3abab0bd1fb19ec32e6b31e5672414dd35d6216a4297ef069e0eba8b262b')
source = pinned(film/'main.cpp','5d80ddff3ff470cccbcc89310fb3aa337f8230ee304a555b5d02b5ba9b72b7ca')
tracer = tracer[:tracer.index('void commit(){')]+'#include "cache.h"\n'+tracer[tracer.index('RTCRay ray('):]
tracer = replace(tracer,'const int id=r.hit.primID;',
                 'const int id=r.hit.primID+cached_room::offsets[r.hit.geomID];')
tracer = replace(tracer,'auto m=sets[r.hit.geomID].mat[id]', 'auto m=sets[r.hit.geomID>=3?0:r.hit.geomID].mat[id]')
source = replace(source, 'isolateCushion();', '''isolateCushion();
 if(yellow.empty()) return 10;
 cached_room::first=yellow.front().index;
 cached_room::after=yellow.back().index+1;
 cached_room::roomEnd=sets[0].tri.size();
 if(cached_room::after>cached_room::roomEnd) return 10;''')
source = replace(source,'rtcReleaseScene(world);','')
source = source[:source.rindex('}')]+' cached_room::closeScene();\n}\n'
(output/'tracer.h').write_text(tracer)
(output/'cached.cpp').write_text(source)
subprocess.run(['g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-w',
                '-I.', '-I'+str(output), '-I'+str(here), '-I../../lib/cinema','-I../../lab/daylight',
                str(output/'cached.cpp'),'-l:libembree4.so.4','-o',str(output/'cached')],cwd=film,check=True)
