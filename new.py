"""Start a new shot as data. Copy no library files or shared assets."""
import argparse, json, re
from build import root
parser=argparse.ArgumentParser()
parser.add_argument('id')
parser.add_argument('title')
parser.add_argument('--base',choices=['return','watch'],default='return')
a=parser.parse_args()
if not re.fullmatch('[a-z][a-z0-9-]{0,39}',a.id) or not a.title.strip():
 parser.error('Use lowercase Latin letters, digits and hyphens for the ID and a nonempty title')
target=root/'shows'/(a.id+'.json')
shot=json.loads((root/'shows'/(a.base+'.json')).read_text())
shot['title']=a.title
with target.open('x') as f:json.dump(shot,f,ensure_ascii=False,indent=2)
print(target)
