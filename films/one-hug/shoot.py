from pathlib import Path
import subprocess as sp,os,sys
d=Path(os.environ['D'])
sp.run([str(d/'movie'),'270',*sys.argv[1:]],cwd=d/'stage',check=True)
