from panel import vote,read,run
from pathlib import Path
from tempfile import TemporaryDirectory
from shutil import copytree
def reject(fn):
    try:fn()
    except ValueError:return
    raise RuntimeError('unexpected pass')
d=Path(__file__).parent/'run01'
r=read(d,'final')
def tally():return vote(set('XYZ'),r,True)[1]
assert tally()[0]=='Z'
for k in ['ordinary','writer']:
    r[k].update(ok='XY',fatal='Z')
assert 'Z' not in tally()
for k in r:r[k].update(ok='',fatal='')
assert not tally()
r['ordinary']['rank']='ZZZ'
reject(tally)
r.pop('writer')
reject(tally)
with TemporaryDirectory() as tmp:
    copy=copytree(d,Path(tmp)/'run')
    with (copy/'revised.json').open('a') as f:f.write(' ')
    reject(lambda:run(copy,'check'))
print('PASS')
