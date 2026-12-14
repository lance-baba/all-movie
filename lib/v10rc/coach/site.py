"""Build the local review package via the mandatory gate, then label its two images."""
from pathlib import Path
import subprocess,sys
here=Path(__file__).resolve().parent
study=here.parents[2]/'lab/carriage'
out=Path(sys.argv[1])
subprocess.run([sys.executable,here.parent/'studio.py','submit',study,'--output',out],check=True)
(out/'index.html').write_text((here/'gallery.html').read_text())
