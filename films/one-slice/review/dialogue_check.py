"""Check real voice duration, subtitle windows, rendered mouth clock and stereo master."""
from pathlib import Path
import sys,json
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from dialogue import lines,b,R,np,wavfile
mouth=np.fromfile(b/'mouth',dtype='<f4').reshape(4320,4)
rate,master=wavfile.read(b/'mix.wav')
assert rate==R and master.shape==(180*R,2)
rate,dry=wavfile.read(b/'speech.wav')
assert rate==R and dry.shape==(180*R,)
def sec(s):
 h,m,t=s.replace(',','.').split(':')
 return 3600*int(h)+60*int(m)+float(t)
subs=Path('zh.srt').read_text().strip().split('\n\n')
assert len(subs)==len(lines)==62
record=[]
for i,start,end,who,text,x in lines:
 first=round(start*R)
 assert np.allclose(dry[first:first+len(x)]/32767,x,atol=.000034)
 assert start<end<(lines[i+1][1] if i+1<len(lines) else 180)
 number,window,words=subs[i].splitlines()
 a,z=map(sec,window.split(' --> '))
 assert words==text.rstrip('。') and int(number)==i+1 and abs(a-start)<.0006 and z>=end
 begin=round(24*start);finish=round(24*end)
 active=mouth[begin:finish,:2].sum(axis=0)
 assert active[int(who=='W')]>active[int(who=='M')]
 record.append(dict(line=i+1,speaker=who,start=start,end=round(end,4),subtitle_end=z,spoken_frames=finish-begin))
Path('review/dialogue.json').write_text(json.dumps(dict(voice_clock_hz=R,output_seconds=len(master)/R,lines=record),indent=2)+'\n')
print('Dialogue clock, captions and lip tracks match',len(record),'cues')
