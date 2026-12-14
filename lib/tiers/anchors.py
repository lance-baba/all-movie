"""Recompute end of each camera move at the original per-pixel 7x7 budget."""
from bench import Path,sys,sets,run,time,sha,json,scene
d=Path(sys.argv[1]).resolve()
for name,i in sets.items():
    t=time.monotonic()
    run([d/'lens',str(i),'1600','7',d/(name+'.ppm'),'0','0','0.15'],d/str(i))
    (d/(name+'.seconds')).write_text(str(time.monotonic()-t))
