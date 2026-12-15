"""Verify trajectory evidence, retained actors, and measured still tiers. No approval."""
from pathlib import Path
import json, re
from meter import regions, ladder, sha, check, study, here
def read(path):return json.loads(path.read_text())
old=study.parent/'weightless'
for name in ('main.cpp','walker.h'):
    check(sha(study/name)==sha(old/name),'changed camera or character '+name)
data=read(here/'static-report.json')
check(data['proof']==sha(study/'review/proof.json'),'wrong study')
check(sha(here/'meter.py')==data['meter'],'changed meter')
for name in regions:
    previous,current=[read(p/'forms/measured.json')['sets'][name]['objects']['flier'] for p in (old,study)]
    for k in ['mask','extent_m']:
        check(previous[k]==current[k],'outline or extent drift '+name)
    check(current==read(study/'review/objects/measured.json')['sets'][name]['objects']['flier'],'post-capture change')
    row=data['sets'][name]
    tiers=ladder[:ladder.index(row['selected'])+1]
    check(list(map(int,row['measurements']))==tiers,'skipped a tier')
    for spp in tiers:
        stats=row['measurements'][str(spp)]
        check(set(stats)=={'full',*regions[name]},'missing measurement')
        passed=all(0<=x<=1.55 and 0<=y<=11 and f==0 for x,y,f in stats.values())
        check(passed==(spp==row['selected']),'wrong selection')
        if spp<49:
            check(re.fullmatch('[0-9a-f]{64}',row['candidates'][str(spp)]),'missing candidate')
    print(name,row['selected'],'spp at this time only')
lines=(here/'preflight.txt').read_text().splitlines()
check(len(lines)==3,'path coverage')
for i,line in enumerate(lines,3):
    check(line.startswith('S%02d  samples=121 '%i) and line.endswith('sight_hits=0  swept_hits=0'),'trajectory failure')
    check(float(re.search(r'margin=([0-9.]+)%',line)[1])>=3,'cropped')
print('PASS stored measurements. Render motion only after fresh approval.')
