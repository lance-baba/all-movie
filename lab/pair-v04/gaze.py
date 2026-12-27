"""Aim ahead of the handover. Keep the approved portrait mesh unmodified."""
from pathlib import Path
import os
s=Path('portrait.h').read_text()
start=s.index(' float yaw=')
end=s.index(' float blink=',start)
s=s[:start]+''' float direction=mom?1:-1;
 float follow=frame>=504?mix(.51f,.82f,other):0;
 float yaw=frame>=504?direction*follow:frame<216?.32f:frame<360?-.07f:.025f;
 float pitch=.485*look+.12*nod-.025*other;
'''+s[end:]
s=s.replace('(mom?-1:1)*(.002+.0032*other+.0014*sin(3*t))','direction*(.001+.0032*other+.0006*sin(3*t))')
(Path(os.environ['B'])/'cast.h').write_text(s)
