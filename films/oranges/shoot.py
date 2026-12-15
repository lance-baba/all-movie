import json,os,subprocess,sys
from pathlib import Path
d=Path(os.environ['D']).resolve()
cfg=json.load(open("profile.json"))
start=cfg["source_in"]
frames=list(map(int,sys.argv[1:])) or list(range(start,start+cfg["frames"]))
subprocess.run([d/'movie',str(cfg["width"]),*map(str,frames)],cwd=d/'stage',check=True)
