from pack import out
import io,base64,json,sys,time,hashlib
from PIL import Image
from playwright.sync_api import sync_playwright
scenes=['garage','bridge','tunnel']
def capture():
 errors=[]
 with sync_playwright() as pw:
  b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--enable-unsafe-swiftshader','--no-sandbox'])
  p=b.new_page(viewport={'width':1020,'height':850})
  p.on('console',lambda e:errors.append(e.text[:1300]) if e.type=='error' else None)
  p.on('pageerror',lambda e:errors.append(str(e)[:400]))
  p.context.set_offline(True)
  html=(out/'index.html').read_bytes()
  try:
   p.set_content(html.decode())
   p.wait_for_function('!!window.draw',timeout=30000)
   if errors:raise RuntimeError('preview failed')
   p.screenshot(path=str(out/'page.jpg'))
   for scene in scenes:
    def render(tag,t,skip='',**opts):
     stats,url=p.evaluate("""a=>{let s=draw(...a);return [s,document.querySelector('canvas').toDataURL()]}""",[scene,t,skip,opts])
     assert stats['gl']==0,stats
     image=base64.b64decode(url.split(',')[1])
     (out/f'{scene}-{tag}.png').write_bytes(image)
     print(scene,tag,stats['probe'],flush=True)
     return dict(tag=tag,time=t,skip=skip,options=opts,stats=stats,hash=hashlib.sha256(image).hexdigest())
    if '--quick' in sys.argv:
     for tag in ['normal','ledge','rear']:
      render(tag,2.64 if tag!='rear' else 4.75,view=tag)
     render('aov',2.64,view='ledge',channel=1)
     continue
    runs=[]
    for label,skip,dark in [('off','gi',False),('on','',False),('repeat','',False),('dark','',True),('darkOff','gi',True)]:
     runs.append(render(label,2.64,skip,view='ledge',dark=dark))
     runs.append(render(label+'GI',2.64,skip,view='ledge',dark=dark,channel=1))
    runs.append(render('key',2.64,view='ledge',channel=2))
    for tag,t in [('first',3),('moved',3.1)]:
     runs.append(render(tag,t,view='shadow'))
     runs.append(render(tag+'Off',t,'shadow',view='shadow'))
    for tag,t in [('wide',2.64),('normal',2.64),('close',2.64),('rear',4.75),('pre',3.22),('post',3.26)]:
     runs.append(render(tag,t,view=tag))
    runs.append(render('normalOff',2.64,'gi',view='normal'))
    (out/f'{scene}.json').write_text(json.dumps(dict(build=hashlib.sha256(html).hexdigest(),runs=runs,browser=b.version),indent=2))
   assert not errors
  finally:
   print(errors,flush=True)
   b.close()
if __name__=='__main__':capture()
