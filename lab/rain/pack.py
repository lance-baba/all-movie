from pathlib import Path
import base64,json
root=Path(__file__).resolve().parent
out=root.parent.parent/'dist/light03'
out.mkdir(parents=True,exist_ok=True)
def enc(p):return base64.b64encode(p.read_bytes()).decode()
imports={p.stem:'data:text/javascript;base64,'+enc(p) for p in [root.parent.parent/'vendor/three.js',*sorted(root.glob('*.js'))]}
html=(root/'view.html').read_text().replace('@map',json.dumps(dict(imports=imports))).replace('@car',enc(root/'car.gz'))
(out/'index.html').write_text(html+'<!--'+(root.parent.parent/'vendor/LICENSE.txt').read_text()+'-->')
