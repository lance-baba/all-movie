from pathlib import Path
import sys, json
log=Path(sys.argv[1]).read_text().splitlines()
y=[round(float(r.split(',')[5]),1) for r in log if r.startswith('range,')]
assert len(y)==577
print(Path(__file__).with_name('index.html').read_text().replace('HEIGHT_SERIES',json.dumps(y)))
