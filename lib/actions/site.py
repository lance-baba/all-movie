"""Build the standalone technical player into a fresh directory."""
import shutil
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
dest = Path(sys.argv[1])
dest.mkdir(parents=True)
for file in ['index.html', 'player.mjs', 'motion.mjs']:
    shutil.copyfile(here / file, dest / file)
for file in ['three.js', 'LICENSE.txt']:
    shutil.copyfile(here.parents[1] / 'vendor' / file, dest / file)
