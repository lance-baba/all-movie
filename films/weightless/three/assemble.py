"""Build an adapter against the shipped renderer without touching the previous page."""
from pathlib import Path
import sys,shutil,json,hashlib
here=Path(__file__).resolve().parent
old=here.parent/'webgpu'
vendor=Path(sys.argv[1]).resolve()
dest=Path(sys.argv[2]).resolve();dest.mkdir(exist_ok=True,parents=True)
if json.loads((vendor/'package.json').read_text())['version']!='0.170.0':raise ValueError('need three@0.170.0')
def edit(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)
def section(s,first,last,repl):
    i=s.index(first);return s[:i]+repl+s[s.index(last,i):]
for src,name in [(vendor/'build/three.module.min.js','three.module.min.js'),(vendor/'LICENSE','THREE-LICENSE.txt'),(here/'director.js','director.js')]:
    shutil.copyfile(src,dest/name)
for name in ('index.html','review.js'):
    if (here/name).exists():shutil.copyfile(here/name,dest/name)
s=(old/'gpu.js').read_text()
s="import {direct} from './director.js';\n"+s
s=edit(s,"fetch('./'+name+'.dat')","fetch('../webgpu/'+name+'.dat')")
s=edit(s,'const personIx=next','const actorIndex=new Uint32Array(data,offset,ai).slice();\n  const personIx=next')
s=section(s,'  function terrain(pass,c)','  const terrainIx=',"""  const director=direct({poses,step,ai,av,ti,cells,actorIndex});
""")
s=section(s,'  const redraw=','   const enc=',"""  const redraw=(frame,options={})=>{
   const {c,vertices:body}=director.seek(frame,options);
   q.writeBuffer(uniform,0,c);
   q.writeBuffer(person,0,body);
""")
s=section(s,'   set(actor);','   const post=',"""   director.render({
    flier(m){set(actor);r.setVertexBuffer(0,person);r.setIndexBuffer(personIx,'uint32');r.drawIndexed(m.geometry.index.count)},
    land(){set(land);r.setVertexBuffer(0,vertices);r.setIndexBuffer(terrainIx,'uint32');director.terrain(r)},
    trees(){set(trees);r.setVertexBuffer(0,forest);r.setIndexBuffer(forestIx,'uint32');r.drawIndexed(ti)},
    water(){set(water);r.draw(4)},sky(){set(sky);r.draw(3)}
   });r.end();
""")
s=edit(s,'async function load(name)','async function load(name,initial=30,opt={})')
s=edit(s,'const first=await draw(30);','const first=await draw(initial,opt);')
s=edit(s,'dispose(){for(let','dispose(){director.dispose();for(let')
s=edit(s,'draw(frame,shift=0)','draw(frame,options={})').replace('redraw(frame,shift)','redraw(frame,options)')
(dest/'gpu.js').write_text(s)
w=(old/'flight.wgsl').read_text()
w=edit(w,'cam.sun.w*(1.-','abs(cam.sun.w)*(1.-')
w=edit(w,' let n=a.n;let x=p.x;', ''' // Lighting stays baked. Only bypass terrain microstructure and specular.
 if(cam.sun.w<0.){return vec4f(fog(c,p),1.);}
 let n=a.n;let x=p.x;''')
w=edit(w,' let phase=p.xz+', ''' if(cam.sun.w<0.){return vec4f(fog(vec3f(.005,.13,.19),p),1.);}
 let phase=p.xz+''')
(dest/'flight.wgsl').write_text(w)
