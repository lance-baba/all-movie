import json,os,subprocess,sys
from pathlib import Path
d=Path(os.environ['D']).resolve()
frames=list(map(int,sys.argv[1:])) or list(range(json.load(open("profile.json"))["source_in"],252))
subprocess.run([d/'movie','270',*map(str,frames)],cwd=d/'stage',check=True)
