"""Static-scene visibility rays and projected widths are diagnostics, not identity scores."""
import csv, json, os
from pathlib import Path
from itertools import groupby

root = Path(os.environ['D'])
records = (root/'render.log').read_text().splitlines()
rows = list(csv.DictReader(records[records.index(next(r for r in records if r.startswith('frame,'))):]))
assert [int(row['frame']) for row in rows] == list(range(144))
assert all(abs(float(r['scene_time'])-(372+i)/24)<.0001 for i,r in enumerate(rows))
frames = [l.split(',')[-1].strip() for l in (root/'leap.txt').read_text().splitlines() if l.startswith('0,')]
assert len(frames)==len(set(frames))==144
result = {'frames':len(frames),'shots':[]}
for shot, data in groupby(rows,lambda r:int(r['shot'])):
    group = list(data)
    item = {'id':shot,'first':int(group[0]['frame']),'last':int(group[-1]['frame'])}
    for key in ['face_px','chin_px']:
        vals = [float(x[key]) for x in group]
        item[key] = [round(min(vals),1),round(max(vals),1)]
    item['blocked_frames']=[int(x['frame']) for x in group if int(x['visible'])<9]
    result['shots'].append(item)
assert len(result['shots']) == 5
(root/'leap.json').write_text(json.dumps(result,indent=2)+'\n')
print(result)
assert not any(s['blocked_frames'] for s in result['shots'])
