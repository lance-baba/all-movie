"""Package the same profile, lens and Three.js runtime in two standalone players."""
import json,base64
from pathlib import Path
root=Path(__file__).resolve().parent
rain=root.parent/'rain'
out=root.parents[1]/'dist/cinema'
out.mkdir(exist_ok=True,parents=True)
profile=json.loads((root/'profile.json').read_text())
def b64(b):return base64.b64encode(b).decode()
def build(road=False,width=None):
    def js(s):return 'data:text/javascript;base64,'+b64(s.encode())
    files=[root.parents[1]/'vendor/three.js',rain/'lens.js',rain/'shared.js',rain/'transport.js']
    files+=([rain/(k+'.js') for k in ['car','garage','road','engine','sets']] if road else [root/(k+'.js') for k in ['hall','space','materials','illumination']])
    imports={p.stem:js(p.read_text()) for p in files}
    imports['profile']=js('export default '+json.dumps(profile))
    data=b64((rain/'car.gz').read_bytes()) if road else json.dumps({p.stem:'data:image/webp;base64,'+b64(p.read_bytes()) for p in sorted((root/'maps').glob('*.webp'))})
    html=(root/'player.html').read_text().replace('@map',json.dumps(dict(imports=imports))).replace('@engine','engine' if road else 'hall').replace('@payload',json.dumps(data) if road else data).replace('@road',json.dumps(road)).replace('@width',str(width or 0))
    html+='<!--'+(root.parents[1]/'vendor/LICENSE.txt').read_text()+'-->'
    if not width:(out/('roads.html' if road else 'rooms.html')).write_text(html)
    return html
if __name__=='__main__':build();build(True)
