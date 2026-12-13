"""Delegate synthesis to the original single-speaker utility for each role."""
import json,sys,subprocess,tempfile,shutil
from pathlib import Path
roles={1,2,21,29,33,34,35,38,39,42}
if __name__=='__main__':
 lines=json.load(open('script.json'));out=Path(sys.argv[2]).resolve();out.mkdir(parents=True,exist_ok=True)
 for female,sid in [(True,28),(False,60)]:
  ids=[i for i in range(len(lines)) if (i in roles)==female and (len(sys.argv)==3 or str(i) in sys.argv[3:])]
  if not ids:continue
  with tempfile.TemporaryDirectory() as tmp:
   Path(tmp,'script.json').write_text(json.dumps([lines[i] for i in ids],ensure_ascii=False))
   subprocess.run([sys.executable,Path('../gongga/voice.py').resolve(),Path(sys.argv[1]).resolve(),tmp,str(sid)],cwd=tmp,check=True)
   for k,i in enumerate(ids):shutil.copyfile(Path(tmp,f'{k}.wav'),out/f'{i}.wav')
