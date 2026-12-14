"""The project runner uses the pinned version from the same repository."""
from pathlib import Path
import subprocess,sys
root=Path(__file__).resolve().parent
repo=next(p for p in root.parents if (p/'lib/v95/movie.py').is_file())
subprocess.run([sys.executable,repo/'lib/v95/movie.py','stills',root],check=True)
