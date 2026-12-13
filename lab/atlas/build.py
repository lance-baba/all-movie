from pathlib import Path
import json,base64
root=Path(__file__).resolve().parent
out=root.parents[1]/'dist/atlas'
out.mkdir(exist_ok=True,parents=True)
profile=json.loads((root/'profile.json').read_text())
def b64(data):return base64.b64encode(data).decode()
def build(name,width=None):
 assert name in profile['rooms']
 paths=[root.parents[1]/'vendor/three.js',*[root.parent/'rain'/s for s in ('lens.js','shared.js','transport.js','car.js')],*sorted(root.glob('*.js'))]
 enc=lambda s:'data:text/javascript;base64,'+b64(s)
 m={f.stem:enc(f.read_bytes()) for f in paths}
 m['profile']=enc(('export default '+json.dumps(profile)).encode())
 data=dict(maps={p.stem:'data:image/webp;base64,'+b64(p.read_bytes()) for p in sorted((root.parent/'studio/maps').glob('*.webp'))},cache=b64((root/'cache'/f'{name}.bin').read_bytes()))
 if name=='fuel':data['car']=b64((root.parent/'rain/car.gz').read_bytes())
 html=(root/'player.html').read_text().replace('@map',json.dumps({'imports':m})).replace('@name',name).replace('@width',str(width or 0)).replace('@payload',json.dumps(data))
 html+='<!--'+(root.parents[1]/'vendor/LICENSE.txt').read_text()+'-->'
 if not width:(out/(name+'.html')).write_text(html)
 return html
if __name__=='__main__':
 for name in profile['rooms']:build(name)
