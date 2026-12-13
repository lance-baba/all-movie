"""Assemble a film-specific fork in memory. Refuse to apply patches to any other look."""
from pathlib import Path
import json,hashlib,shutil
root=Path(__file__).resolve().parent
repo=root.parents[1]
base=repo/'lab/atlas'
out=repo/'dist/echo'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def edit(s,*replacements):
 for a,b in replacements:
  if s.count(a)!=1:raise ValueError(a)
  s=s.replace(a,b)
 return s
def build():
 lock=base/'lock.json'
 assert sha(lock)=='3674c3868e7cef49bc0a824fd6b6b1d1ead74c8dd20f03e56a6bdc7f77859fbf'
 for f,h in json.loads(lock.read_text())['files'].items():assert sha(base/f)==h
 out.mkdir(parents=True,exist_ok=True)
 paths=[repo/'vendor/three.js',repo/'lab/rain/lens.js',repo/'lab/rain/shared.js',*base.glob('*.js'),*root.glob('*.js')]
 mods={p.stem:p.read_text() for p in paths}
 mods["shared"]="import * as T from 'three'\n"+mods["shared"][mods["shared"].index("export function texture"):mods["shared"].index("export const common")]
 mods['profile']='export default '+(base/'profile.json').read_text()
 mods['engine']=edit(mods['engine'],
 ("import {car} from 'car'","import {direct,prepare} from 'direction'"),
 ('create(canvas,id,data,width)','create(canvas,id,data,width,renderer,lite)'),
 (' const renderer=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true})',''),
 ('mirror=target(width,H)','mirror=target(width/2,H/2)'),
 ('if(renderer.capabilities.maxSamples>=4)','if(!lite && renderer.capabilities.maxSamples>=4)'),
 ('target(2048,2048,true)','target(lite?1024:2048,lite?1024:2048,true)'),
 (' for(let p of parts){',' const story=prepare(id,parts,labels,scene,U,geo,mat)\n for(let p of parts){'),

 ('return function draw(t=2.64,skip=\'\',opt={}){','return function draw(t,cut,skip=""){\n  const opt={}'),
 ('  opaque(mirror,virtual)','''  const river=scene.userData.flood,wet=river?.visible
  if(wet)river.visible=false
  opaque(mirror,virtual)
  if(wet)river.visible=true'''))
 s=mods['engine']
 def span(start,end,repl):
  nonlocal s
  a=s.index(start);b=s.index(end,a)
  s=s[:a]+repl+s[b:]
 span(' let vehicle=null',' const shadow=', '')
 span(' if(vehicle){',' const pre=', '')
 span(' const chart=', ' const air=', '')
 span('  let view=', '  virtual.copy', '''  const {focus,aim,pulse}=direct(story,eye,t,cut)
  eye.updateProjectionMatrix();eye.lookAt(focus)
''')
 span('  const aim=focus.', '  const values=',"  lamp.lookAt(aim)\n  const torch=+(id==='works')\n")
 span('pulse:id===','  for(let k of', 'pulse}\n')
 span('  if(opt.meter){','  props.forEach', '')
 span('  let probe=null','  renderer.setRenderTarget(post)', '')
 s=s.replace('focus:focus.toArray(),probe','focus:focus.toArray()')
 mods['engine']=s.replace('gl:renderer.getContext().getError()',"gl:location.search.includes('capture=1')?renderer.getContext().getError():0")
 mods['sets']=edit(mods['sets'],
 ("sign('station','WESTHAVEN','M I D L A N D    L I N E    •    1 9 3 2')","sign('station','西 河 站','X I H E    /    1 9 3 2')"),
 ("'EXIT  ↗'","'出口 ↗'"),("'TICKETS'","'售 票 处'"),
 ("sign('wing','B – 3'","sign('wing','负三层'"),("'EXIT   ↑'","'楼梯间'"),
 ("plate('poster',4.172","plate('tag',4.172"),
 ("plate('panel',3.19","plate(i===1?'bypass':i===2?'inlet':'panel',3.19"),
 ("plate('danger',2.382","plate(i===1?'nine':i===2?'danger':'other',2.382"))
 mods['surface']=edit(mods['surface'],('48./(1.81+dot(ray,ray))','36./(2.45+dot(ray,ray))'),('rho*lit*2.81','rho*lit*1.3'))
 mods['atmosphere']=mods['atmosphere'].replace('samples=42','samples=22').replace('j<14','j<9').replace('sqrt(i/14.)','sqrt(i/9.)')
 for name,s in mods.items():
  for key in mods:s=s.replace("from '"+key+"'","from './"+key+".js'")
  (out/(name+'.js')).write_text(s)
 for p in [repo/'vendor/LICENSE.txt',root/'timeline.json',root/'index.html',*base.glob('cache/*.bin'),*(base.parent/'studio/maps').glob('*.webp')]:
  if p.name!='fuel.bin':shutil.copyfile(p,out/p.name)
if __name__=='__main__': build()
