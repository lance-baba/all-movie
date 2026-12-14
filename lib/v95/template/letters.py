"""Reserve the core's 64 text slots, preserving the 19 existing masks."""
import os
from pathlib import Path
with (Path(os.environ['D'])/'letters').open('r+b') as stream:
    stream.truncate(64*256*1024)
