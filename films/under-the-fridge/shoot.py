"""Run selected frames after validating the rehearsal manifest."""
import os,sys,subprocess as sp
from pathlib import Path
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
b=Path(os.environ['B'])
sp.run([b/'film',*sys.argv[1:]],cwd=b,check=True)
