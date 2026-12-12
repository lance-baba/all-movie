"""Exercise every shot in the standalone HTML while disconnected."""
from pathlib import Path
import json,subprocess
from playwright.sync_api import sync_playwright
base=Path(__file__).resolve().parent
out=base/'dist/live'
rows=[r.split() for r in (base/'minute/edit').read_text().splitlines()]
assert len(rows)==40 and rows[-1]==['188','end']
assert len(json.loads((base/'minute/timing.json').read_text())['lines'])==37
duration=float(subprocess.check_output(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',str(out/'sound.m4a')]))
assert abs(duration-188)<.1
errors=[]
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
 p=b.new_page(viewport={'width':1000,'height':800})
 p.on('pageerror',lambda e:errors.append(str(e)[:400]))
 p.on('console',lambda e:errors.append(e.text[:400]) if e.type=='error' else None)
 p.context.set_offline(True)
 try:
  p.set_content((out/'minute.html').read_text(),timeout=90000)
  p.wait_for_function('!!window.inspectFrame',timeout=90000)
  p.click('#begin')
  p.wait_for_function('Number(document.querySelector("input").value)>.1')
  p.click('#toggle')
  for i,(r,n) in enumerate(zip(rows,rows[1:])):
   t=(float(r[0])+float(n[0]))/2
   shot,spread=p.evaluate("""t=>{
     inspectFrame(t)
     const c=document.querySelector('canvas'),a=c.getContext('2d').getImageData(0,0,960,480).data
     let mn=255,mx=0
     for(let j=0;j<a.length;j+=804){mn=Math.min(mn,a[j]);mx=Math.max(mx,a[j])}
     return [+c.dataset.shot,mx-mn]
   }""",t)
   assert shot==i and spread>12,(t,shot,spread)
   if i in [0,1,2,4,5,30,38]:p.screenshot(path=str(out/f'check-{i}.jpg'))
   print(i,r[1],spread,flush=True)
 finally:
  b.close()
  print('browser errors:',errors)
 assert not errors
