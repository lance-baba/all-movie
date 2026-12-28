from pathlib import Path as P
import json
import re
sets=[
 ['school','Classroom','Room 203','Backpacks on, pencils down. Someone got the last triangle in just before the bell.','A pencil, an eraser and the last problem'],
 ['depot','Parcels','Parcel Point','Two boxes taped, the next slip half checked. Zhou keeps his scissors in a mug.','Packing tape and an order pad'],
 ['fruit','Fruit shop','Mira’s fruit shop','Some crates are down to a single layer. Mira keeps the paper bags within reach at the end of the stand.','A woven basket of oranges'],
 ['mall','Bookshop','Daylight Books','Someone left a book open beside the bookmarks. Across the aisle, a cartload of books is waiting to go back on the shelves.','The children’s table'],
 ['stop','Bus stop','School Gate','The next bus to the library is on the board. Whose umbrella is still on the bench?','A bicycle outside the shelter'],
 ['sea','Beach','Breeze Bay','The sandals stayed by the towel. The bucket made it all the way to the castle.','A flag on the tallest tower'],
 ['dunes','Dunes','Spring Trail','Left for camp or right for the spring? The poles are down while she checks the map.','The trailhead map'],
 ['snow','Lodge','Pine Lodge','The sled is parked, the mittens are off, and there’s enough wood under the window for another fire.','Mittens on the sled']
]
assert set(json.loads(P('profile.json').read_text())['sets'])==set(row[0] for row in sets)
p=P('index.html')
s=re.sub('const data=/[*]LOCATIONS[*]/.*','const data=/*LOCATIONS*/'+json.dumps(sets,ensure_ascii=False),p.read_text())
p.write_text(s)
url='https://lance-baba.github.io/all-movie/sunny-home/street/details/'
notes=['SUNNY STREET    /    SIGNS OF LIFE','Eight locations, seen a minute after someone was here.','','Open index.html to compare the original and revised views. Select Compare and drag the line. Select any close-up to see the image at full size. The numbered notes below also work as a guide to the views folder.','']
md=['# Sunny Street · Signs of Life',f'[Compare all eight locations]({url}) · [Save all 24 images]({url}street-details.zip) · [Read Free Upgrade](../free-upgrade/README.md)','Eight wide shots from the same camera positions, before and after. A new vertical view tells a little more of each story. Tap any image to open it.']
for i,(key,_,title,txt,note) in enumerate(sets):
 files=[f'views/{key}-{k}.jpg' for k in ['before','hero','detail']]
 notes.extend([f'{i+1:02}  {title}',txt,'Before     '+files[0],'After      '+files[1],'Close-up   '+files[2]+' · '+note,''])
 md+=[f'## {i+1:02} · [{title}]({url}?set={key})',txt,'| Before | After |\n| --- | --- |\n| [![Original '+title+']('+files[0]+')]('+files[0]+') | [![Revised '+title+']('+files[1]+')]('+files[1]+') |',f'<details><summary>Up close · {note}</summary>\n\n<a href="{files[2]}"><img width="320" src="{files[2]}" alt="{note}"></a>\n\n</details>']
P('public.md').write_text('\n\n'.join(md)+'\n')
P('notes.txt').write_text('\n'.join(notes))
for f in ['index.html','notes.txt','public.md']:
 assert not re.search('[一-鿿]',P(f).read_text())
