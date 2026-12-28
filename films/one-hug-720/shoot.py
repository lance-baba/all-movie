from pathlib import Path
import subprocess as sp,os,sys
d=Path(os.environ['B'])
sp.run([str(d/'movie'),'720',*sys.argv[1:]],cwd=d/'stage',check=True)
