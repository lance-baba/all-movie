import os,subprocess,sys
from pathlib import Path
d=Path(os.environ['D']).resolve()
frames=list(map(int,sys.argv[1:])) or list(range(90,156))
subprocess.run([d/'movie','270',*map(str,frames)],cwd=d/'stage',check=True)
