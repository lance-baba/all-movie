"""Prepare the local comparison page after numerical checks. Publication needs visual review."""
from pathlib import Path
import json, sys
from audit import seconds, check, sha
base=Path(__file__).resolve().parent
def read(name):
    return json.loads((base/'review'/name).read_text())
out=Path(sys.argv[1])
quality,fast,video=[read(name+'.json') for name in ('quality','sprint','video')]
check(not quality['warnings'] and quality['originalMatches']==0,'hold')
check(fast['warnings'] and fast['run']['mode']==2 and quality['run']['mode']==5,'check labels')
check(video['reportSha']==sha(base/'review/quality.json') and video['mp4']==sha(out/'cold.mp4'),'stale')
q=quality['run']['total']
s=fast['run']['total']
m,t=divmod(round(q),60)
page=(base/'index.html').read_text()
for key,value in dict(RATIO=f'{seconds/q:.1f}',TIME=f'{m} 分 {t:02d} 秒',FAST=f'{s:.1f}',
                      P1=f'{100*q/seconds:.2f}',P2=f'{100*s/seconds:.2f}',
                      MAE=f"{quality['summary']['mae'][1]:.2f}").items():
    page=page.replace('@'+key+'@',value)
(out/'index.html').write_text(page)
