"""Verify the historical candidate and/or rerender six reference frames without caches."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
FINAL = json.loads((HERE / 'legacy-3153a30.json').read_text())


def verify(path, expected):
    with path.open('rb') as stream:
        if hashlib.file_digest(stream, 'sha256').hexdigest() != expected:
            raise SystemExit(f'HOLD changed file: {path}')


def render():
    from build import build
    with tempfile.TemporaryDirectory() as temp:
        build(temp)
        frames = sorted(map(int, FINAL['rgb']))
        cmd = [Path(temp) / 'heaven', str(FINAL['width']), str(FINAL['spp']), *map(str, frames)]
        raw = subprocess.run(cmd, capture_output=True, check=True,
                             env=dict(PATH=os.environ['PATH'], OMP_NUM_THREADS='4'))
        n = FINAL['width'] * FINAL['height'] * 3
        if len(raw.stdout) != n * len(frames):
            raise SystemExit('HOLD unexpected frame count')
        for i, frame in enumerate(frames):
            data = raw.stdout[i*n:(i+1)*n]
            if hashlib.sha256(data).hexdigest() != FINAL['rgb'][str(frame)]:
                raise SystemExit(f'HOLD frame {frame}: check source, CPU and build toolchain')
            print('PASS RGB', frame)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--movie', type=Path)
    parser.add_argument('--render', action='store_true')
    args = parser.parse_args()
    for name, digest in FINAL['inputs'].items():
        if name not in ('verify_final.py','index.html','web_export.py'):
            verify(HERE / name, digest)
    print('MATCH historical rendering inputs only; no approval')
    if args.movie:
        verify(args.movie, FINAL['sha256'])
        print('MATCH candidate only', FINAL['sha256'])
    if args.render:
        render()
