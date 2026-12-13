from shoot import browser,out,root,shots,sync_playwright
import sys,json,time
def visit(b,width,mobile=True):
 p=b.new_page(viewport={'width':width,'height':830},has_touch=mobile,is_mobile=mobile)
 p.set_default_timeout(180000)
 errors=[]
 p.on('pageerror',lambda e:errors.append(str(e)))
 p.on('console',lambda msg:errors.append(msg.text[:600]) if msg.type=='error' else None)
 def serve(q):
  file=out/(q.request.url.split('echo.test/',1)[1].split('?')[0] or 'index.html')
  if not file.resolve().is_relative_to(out.resolve()) or not file.is_file():
   errors.append(q.request.url);return q.abort()
  q.fulfill(path=file)
 p.route('https://echo.test/**',serve)
 p.goto('https://echo.test/index.html')
 p.wait_for_function('document.getElementById("live").onclick!==null')
 p.problems=errors
 return p
def move(p,t):
 p.evaluate("""v=>{const b=document.querySelector('input');b.value=v;b.dispatchEvent(new Event('input'));b.dispatchEvent(new Event('change'))}""",t)
def grab(p,n):
 p.screenshot(path=str(out.parent/f'{n}.jpg'),quality=93)
def lite(b,width,final):
 p=visit(b,width,width<600)
 p.wait_for_timeout(240)
 assert p.evaluate('document.body.scrollWidth<=innerWidth')
 grab(p,'cover'+str(width))
 p.click('#lite')
 p.wait_for_function('Number(document.querySelector("input").value)>.25')
 p.click('#toggle')
 assert '播放'==p.inner_text('#toggle')
 p.click('#mute');assert p.inner_text('#mute')=='开声'
 p.click('#cc');assert p.locator('#caption').is_hidden()
 p.click('#cc')
 used=set()
 times=[1.9,4,34.9,36.5,38,87.2,87.4,146.3,147.5,149.6,176,182,191.7]
 if final:
  times+=[i['start']+.04 for i in shots]+[i['start']+.7*(i['end']-i['start']) for i in shots]+[.34,1.33,31.5,35.68,98.59]
 for t in times:
  move(p,t)
  p.wait_for_function('document.querySelector("#still").complete && document.querySelector("#still").naturalWidth>0')
  key=p.locator('#still').get_attribute('src').split('/')[-1]
  used.add(key)
  assert key[:3]==next(c['id'] for c in shots if t<c['end']),(key,t)
  if t in (4,38,87.4):grab(p,str(t)+'view'+str(width))
  assert p.evaluate('document.body.scrollWidth<=innerWidth')
 if final:
  assert used=={f.name for f in (out/'frames').glob('*.webp')},({f.name for f in (out/'frames').glob('*.webp')}-used)
  for c in shots:
   for a,d,line in c['lines']:
    move(p,(a+d)/2)
    assert p.locator('#caption').inner_text()==line and p.evaluate('document.querySelector("#caption").clientHeight<document.querySelector("#box").clientHeight*.24')
 move(p,191.76);p.click('#toggle')
 p.wait_for_function('document.querySelector("#toggle").textContent==="重看"')
 p.click('#toggle');p.wait_for_function('Number(document.querySelector("input").value)<2')
 p.click('#toggle')
 p.click('#full');p.wait_for_function('document.querySelector("#full").textContent==="退出"')
 p.click('#full')
 assert not p.problems,p.problems
 print('lite',width,'frames',len(used),'OK',flush=True)
 p.close()
def live(b):
 p=visit(b,390)
 p.tap('#live')
 p.wait_for_function('document.querySelector("#poster").hidden')
 assert not p.locator('canvas').is_hidden(),p.problems
 p.evaluate('document.getElementById("toggle").click()')
 for t in [1.37,88,150,181]:
  move(p,t)
  grab(p,'live'+str(t))
  assert p.evaluate("document.querySelector('canvas').width===640")
 p.tap('#mode')
 p.wait_for_function('!document.querySelector("#still").hidden')
 assert abs(float(p.locator('#bar').input_value())-181)<.1
 p.tap('#mode')
 p.wait_for_function('document.querySelector("#still").hidden')
 assert abs(float(p.locator('#bar').input_value())-181)<.1
 assert not p.problems,p.problems
 print('WebGL live and both mode changes OK',flush=True)
 p.close()
if __name__=='__main__':
 with sync_playwright() as pw:
  b=browser(pw)
  if 'live' in sys.argv:live(b)
  if 'lite' in sys.argv:
   for width in (375,1100):lite(b,width,'final' in sys.argv)
  b.close()
