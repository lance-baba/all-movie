"""Independent lossless-cache test on the 72 existing original PPMs. No approval changes."""
from reuse import st,film,Path,sys,json,tempfile
from bench import core,sha
import time
def replay(folder):
    folder=folder.resolve()
    audit=json.loads((core.parent/'haiyan-motion/review/audit.json').read_text())
    record=json.loads((core.parent/'haiyan-motion/review/record.json').read_text())
    record['retained']={f'{i}.ppm':h for i,h in enumerate(audit['rawFrameHashes'])}
    with tempfile.TemporaryDirectory() as tmp:
        dest=Path(tmp)/'replay.mp4'
        start=time.monotonic()
        used=film(None,{},None,0,71,range(72),dest,folder,record)
        elapsed=time.monotonic()-start
        st.video(dest,72,1600)
        st.need(used==list(range(72)) and sha(dest)==record['files']['pilot.mp4'],'different output')
        return dict(reused=len(used),seconds=elapsed,silentMP4=sha(dest),bytes=dest.stat().st_size)
if __name__=='__main__':print(json.dumps(replay(Path(sys.argv[1])),indent=2))
