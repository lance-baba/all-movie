from pathlib import Path
import os,time,tempfile,shutil,http.server,threading,base64,json
from playwright.sync_api import sync_playwright
base=Path(__file__).resolve().parent
src=base.parent/'identity';hair=base.parent/'groom'
out=(base.parent/'dist/frames');out.mkdir(exist_ok=True)
class S(http.server.SimpleHTTPRequestHandler):
 def log_message(self,*a):pass
with tempfile.TemporaryDirectory() as tmp,sync_playwright() as pw:
 os.chdir(tmp)
 for f in ['assets','index.html','loaders','curves','libs','geometries','three.module.min.js','look.json']:Path(f).symlink_to(src/f)
 shutil.copy(base/'table.js','movie.js')
 server=http.server.ThreadingHTTPServer(('127.0.0.1',0),S);threading.Thread(target=server.serve_forever,daemon=True).start()
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
 p=b.new_page();p.on('pageerror',lambda e:print(e,flush=True));p.on('console',lambda e:print(e.text[:500],flush=True) if e.type=='error' else None)
 p.goto(f'http://127.0.0.1:{server.server_port}/?movie')
 p.wait_for_function('!!window.draw',timeout=50000)
 start=time.time()
 shots=[s.split() for s in (base/'edit').read_text().splitlines()]
 for j,(row,nxt) in enumerate(zip(shots,shots[1:])):
  if row[1] in ['F','D','sea','deck']:continue
  lo,hi=[round(float(x[0])*12) for x in [row,nxt]]
  for i in range(lo,hi,2):
   f=out/f'{i}.jpg'
   if f.exists():continue
   pic=p.evaluate('v=>draw(...v)',[row[1],i/12,(i-lo)/(hi-lo)])
   f.write_bytes(base64.b64decode(pic))
  print(j,hi,round(time.time()-start,1),flush=True)
 b.close()
