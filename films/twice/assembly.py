from pathlib import Path
import json,os,subprocess as sp,sys,hashlib
D=Path(os.environ['D'])
root=Path.cwd().parents[1]
cuts=json.loads(Path('profile.json').read_text())['cuts']
order=[(0,0,72,'三声'),(1,14,78,'收队'),(4,45,84,'停机'),(5,37,102,'三声又来'),(8,27,97,'回答条件'),(10,15,101,'改成两声'),(11,0,61,'亮灯')]
edl=dict(sources={},shots=[])
for i,l,r,cue in order:
 path=D/f"{'test' if i in (0,11) else 'rough'}{i}.mp4"
 name=f'guide{i}.mp4'
 sp.run(['ffmpeg','-v','error','-y','-i',path,'-ss',str(cuts[i][0]/24),'-i',D/'sound.wav','-t',str((cuts[i][1]+1-cuts[i][0])/24),'-map','0:v','-map','1:a','-c:v','copy','-c:a','aac','-b:a','160k',D/name],check=True)
 edl['sources'][name]=hashlib.sha256((D/name).read_bytes()).hexdigest()
 edl['shots'].append({'file':name,'in':l,'out':r,'cue':cue})
Path('review/guide.json').write_text(json.dumps(edl,ensure_ascii=False,indent=2)+'\n')
sp.run([sys.executable,root/'lib/v95/movie.py','rough','review/guide.json',D,D/'edit'],check=True)
