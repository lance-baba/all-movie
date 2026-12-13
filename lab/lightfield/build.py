"""Bundle the entire live demo into a single offline HTML document."""
import sys
from pathlib import Path
here=Path(__file__).resolve().parent
dest=Path(sys.argv[1]);dest.mkdir(exist_ok=True,parents=True)
page=(here/'live.html').read_text()
for s in ('world.js','baths.js','transport.js','optics.js','render.js'):
 page=page.replace(f'<script src="{s}"></script>','<script>\n'+(here/s).read_text()+'\n</script>')
assert '<img' not in page and '<video' not in page and 'src=' not in page
(dest/'live.html').write_text(page)
if (here/'index.html').exists():(dest/'index.html').write_bytes((here/'index.html').read_bytes())
