"""Bind subtitles, lip input, voices and the text copy to the same performances."""
import re,json
from pathlib import Path
src=Path('script.tsv').read_text().splitlines()
cues=Path('zh.srt').read_text().strip().split('\n\n')
rows=json.loads(Path('review/dialog.json').read_text())
assert len(src)==len(rows)==61 and len(cues)==67
def parse(t):
    h,m,s,ms=map(int,re.split('[:,]',t))
    return h*3600+m*60+s+.001*ms
chapters=[(float(x)/1000,n) for x,n in re.findall(r'START=(\d+)\nEND=\d+\ntitle=(.+)',Path('mix/chapters.txt').read_text())]
assert len(chapters)==8
last=0
i=0
notes=0
q=['先别费劲　第二集　录音为准','三分钟审片版　／　对白及声音提示']
for j,cue in enumerate(cues):
    num,span,title=cue.strip().splitlines()
    a,e=map(parse,span.split(' --> '))
    assert last<=a<e<=180 and int(num)==j+1
    if i<len(src) and abs(float(src[i].split()[0])-a)<.001:
        start,who,word=src[i].split()
        assert who in ('M','F') and title==('〔录音〕' if 55<=i<=58 else '')+word.rstrip('。')
        assert Path('audio/%03d.txt'%i).read_text()==word
        assert Path('audio/%03d.wav'%i).stat().st_size>5000
        assert rows[i]['speech']==word and a<rows[i]['last_sample']<=e+.001
        tag='男' if who=='M' else '女'
        i+=1
    else:
        notes+=1
        tag='声音'
    while chapters and chapters[0][0]<=a+.2:
        q+=['',chapters.pop(0)[1],'']
    q.append('%02d:%02d　%s　%s'%(a//60,a%60,tag,title))
    last=e
assert not chapters and i==61 and notes==6
Path('review/lines.txt').write_text('\n'.join(q)+'\n')
print('PASS',i,'voice clips,',notes,'sound captions, last exit',last)
