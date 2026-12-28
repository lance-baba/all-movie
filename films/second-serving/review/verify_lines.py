from pathlib import Path
import re,json
src=Path('script.tsv').read_text().splitlines()
cues=Path('zh.srt').read_text().strip().split('\n\n')
assert len(src)==len(cues)==165
def parse(t):
    h,m,s,ms=map(int,re.split('[:,]',t))
    return h*3600+m*60+s+.001*ms
last=0
for i,(line,cue) in enumerate(zip(src,cues)):
    a,role,text=line.split()
    num,span,title=cue.strip().splitlines()
    start,end=map(parse,span.split(' --> '))
    assert last<=start<end<=540 and abs(float(a)-start)<.001 and title==text.rstrip('。')
    assert int(num)==i+1 and role in ('M','F')
    assert Path(f'audio/{i:03}.txt').read_text()==text
    assert Path(f'audio/{i:03}.wav').stat().st_size>5000
    last=end
print('PASS',len(cues),'voice clips, subs and timings, last exit',last)
