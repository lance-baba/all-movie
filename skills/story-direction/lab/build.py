from pathlib import Path
import json,sys
base=Path(__file__).resolve().parent
data=json.loads((base/'cases.json').read_text())
html=(base/'reader.html').read_text()
Path(sys.argv[1]).write_text(html.replace('/*DATA*/',json.dumps(data,ensure_ascii=False).replace('</','<\\/')))
