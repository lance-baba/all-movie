from pathlib import Path
import sys
site=Path(sys.argv[1])/'site';site.mkdir(parents=True,exist_ok=True)
home=Path('index.html').read_text()
(site/'index.html').write_text(home)
stage=Path('stage.html').read_text()
code='\n'.join(Path(name+'.js').read_text() for name in ('../../lib/lightfield08/transport','../../lib/lightfield08/atmosphere','city','noise','sky','shots','web','sound'))
(site/'live.html').write_text(home.split('<div class="screen">')[0].replace('城市形象片','实时渲染')+stage.replace('/* ENGINE */',code))
