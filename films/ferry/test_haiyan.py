"""Check the new ramp passage and the pin seats against two broken meshes."""
import hashlib
import json
from pathlib import Path
import shutil
import subprocess as sp
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
study = root / 'lab/haiyan'
build = Path(sys.argv[1]).resolve()

def probe(lens):
    return sp.run([lens, '5', 'probe'], capture_output=True, text=True)

def run():
    good = probe(build / 'lens')
    good.check_returncode()
    result = json.loads(good.stdout)
    if result['checked_rivets'] != 168 or result['lane_rays'] != 165 or result['maximum_seat_error_mm'] > 1:
        raise ValueError('unexpected probe coverage')
    result['lens'] = hashlib.sha256((build / 'lens').read_bytes()).hexdigest()
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp)
        for path in [*study.glob('*.h'), study / 'main.cpp']:
            shutil.copy(path, out / path.name)
        bridge = (study / 'bridge.h').read_text()
        for name, before, after, codes in [
            ('displaced', '.23+k*.337,-.4805', '.23+k*.337,-.3995', (20, 21)),
            ('blocked', 'void house(){', 'void house(){box({0,2,-11},{1,.4,.4},jadeSteel);', (23,))
        ]:
            if bridge.count(before) != 1:
                raise ValueError('outdated fixture')
            (out / 'bridge.h').write_text(bridge.replace(before, after))
            sp.run(['g++', '-w', '-O1', '-std=c++17', '-fopenmp', '-ffast-math',
                    '-I'+str(build), '-I'+str(study), '-I'+str(root/'lib/cinema'),
                    '-I'+str(root/'lab/daylight'), out/'main.cpp', '-l:libembree4.so.4',
                    '-o', out/name], check=True)
            code = probe(out/name).returncode
            if code not in codes:
                raise ValueError((name, code))
            result[name] = code
    return result

if __name__ == '__main__':
    print(json.dumps(run(), indent=2))
