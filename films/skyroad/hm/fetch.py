"""Rebuild the CC0 subset in a separate working directory. Offline if cached."""
import hashlib, json, subprocess, sys
from pathlib import Path
from urllib.request import urlopen

here = Path(__file__).resolve().parent
manifest = json.loads((here/'source.json').read_text())
base = 'https://raw.githubusercontent.com/makehumancommunity/makehuman/'+manifest['commit']+'/'
for name, sha in manifest['files'].items():
    local = Path(Path(name).name)
    data = local.read_bytes() if local.exists() else urlopen(base+name,timeout=40).read()
    if hashlib.sha256(data).hexdigest() != sha:
        raise ValueError(name)
    if not local.exists():
        local.write_bytes(data)
subprocess.run([sys.executable,str(here/'pack.py')],check=True)
