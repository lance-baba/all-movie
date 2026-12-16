"""Check a sequential cloth log. Numerical diagnostics do not rate realism."""
import sys
from pathlib import Path
from math import isfinite
from statistics import mean
rows = [list(map(float, s.split(',')[1:])) for s in
        Path(sys.argv[1]).read_text().splitlines() if s.startswith('cloth,')]
assert len(rows) == 4 * 288 and all(isfinite(x) for r in rows for x in r)
for kind, name in [(1,'sleeves'), (0,'coat')]:
    parts = [r for r in rows if r[2] == kind]
    for side in (-1,1):
        timeline = [r for r in parts if r[1] == side]
        assert len(timeline) == 288
        assert all(abs(r[0] - (372+i)/24) < .0001 for i,r in enumerate(timeline))
    print(f'{name}: mean |strain| {mean(r[3] for r in parts):.2%}, '
          f'worst single edge |strain| {max(r[4] for r in parts):.2%}')
