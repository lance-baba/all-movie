"""Compile a film-specific copy of V08 into the output directory. No engine checkout mutation."""
from pathlib import Path
import sys
here=Path(__file__).resolve().parent
base=here.parent.parent/'lab/lightfield'
dest=Path(sys.argv[1]);dest.mkdir(parents=True,exist_ok=True)
def adapt(file,*edits):
 s=(base/file).read_text()
 for before,after in edits:
  assert before in s,before
  s=s.replace(before,after)
 (dest/file).write_text(s)
adapt('world.js',(' return raw.slice',' if(id===2)cast({tri,quad})\n return raw.slice'))
adapt('baths.js',('box([-.37,-.29,0]','box([-.37,-1.69,0]'),('box([x+w*.5*side,.635,0],w,1.99','box([x+w*.5*side,.035,0],w,3.19'),('box([-.37,.635,side*12],9.001,1.99','box([-.37,.035,side*12],9.001,3.19'),('hose([5.32,y,2.41]','hose([6.52,y,3.41]'),('   debris(x,y+.015','   if(x>4.1&&z> -5.98&&z<3.37)x+=1.55\n   debris(x,y+.015'),('   debris(x,y+.014','   if(z> -5.63&&z<3.4)x=4.64\n   debris(x,y+.014'))
adapt('transport.js',('if(mat===6','if(mat>=20||mat===6'),('if([1,5,6,8]','if(mesh[i+9]>=20||[1,5,6,8]'))
adapt('optics.js',('vec3 train(', '${props}\nvec3 train('),(' P=xyz;B=n;C=c;K=m;',' P=xyz;B=n;C=c;K=m;\n${moving}'),(' vec2 uv=a.y>', '${hero}\n vec2 uv=a.y>'),(' float lit=vis(q)', ' float lit=vis(q)'),(' vec3 skylight=',' lit*=1.-projected(P);\n vec3 skylight='),(' color=air(color,-v,r);','${shadows}\n color=air(color,-v,r);'),(' vec3 n=normalize(vec3(-ripple.x','${waves}\n vec3 n=normalize(vec3(-ripple.x'),(' outColor=enc(air(color,rd,r*.53));',''' color+=vec3(.58,.59,.51)*crest*.21;
 color*=1.-.68*exp(-19.*dot(q-ball.xz,q-ball.xz))*exp(-6.*abs(ball.y));
 outColor=enc(air(color,rd,r*.53));'''),('color+=vec3(.091,.027,.009)*smoothstep(.031,.1,ripple.y)','color+=vec3(.016,.018,.014)*smoothstep(.031,.1,ripple.y)'),('float coc=clamp(defocus','float coc=clamp(defocus*.52'))
adapt('render.js',("'setId','detail'","'setId','ball','spin','detail'"),('detail,shafts,aspect:2','detail,shafts,ball:prop(t)[0],spin:prop(t)[1],aspect:2'),('   if(id!==3){begin(shadows);occlude(params);gl.drawArrays(gl.TRIANGLES,0,n-(id===1?798:0))}', '   if(id!==3){begin(shadows);occlude(params);gl.drawArrays(gl.TRIANGLES,0,n-3*(5760+3*(396*8+312)))}'))
modules=['world.js','baths.js','transport.js','story.js','insert.js','optics.js','render.js']
for f in ['story.js','insert.js']:(dest/f).write_bytes((here/f).read_bytes())
adapt('export.mjs',("'transport.js','optics.js'","'transport.js','story.js','insert.js','optics.js'"),(' save("noise"',' save("action.json",JSON.stringify(Array.from({length:648},(_,j)=>take((j+.5)/24))))\n save("noise"'))
adapt('offline.py',('draw(occ,n-(798 if i==1 else 0))','draw(occ,n-3*(5760+3*(396*8+312)))'),(' a,b,c,fov=s', ' a,b,c,fov=s'),(' params.update(time=t,',''' shot=action[int(t*24)]
 e=np.array(shot['eye']);cam=basis(np.array(shot['dir']));fov=shot['fov']
 params.update(ball=shot['ball'],spin=shot['spin'],time=t,'''))
s=(dest/'offline.py').read_text().split('if mode==')[0]
(dest/'offline.py').write_text(s+'''action=json.loads((tmp/'action.json').read_text())
load(2)
if mode=='look':
 for j in map(int,sys.argv[4:]):image(frame(2,0,(j+.5)/24)).save(dest/f'f{j:03}.jpg',quality=95)
else:
 start=time.monotonic()
 a,b=map(int,sys.argv[4:6])
 for j in range(a,b):
  p=dest/f'f{j:03}.png'
  if not p.exists():image(frame(2,0,(j+.5)/24)).save(p,compress_level=1)
  if j%24==23:print(j,round(time.monotonic()-start,1),flush=True)
''')
site=dest.parent/'site';site.mkdir(exist_ok=True)
page=(here/'index.html').read_text()
stage=page.split('<div class="screen">')[0]+(here/'stage.html').read_text()
stage=stage.replace('/* ENGINE */','\n'.join((dest/f).read_text() for f in modules)+'\n'+(here/'sound.js').read_text()).replace('/* CUES */',(here/'captions.json').read_text())
assert '<video' not in stage and '<img' not in stage and 'src=' not in stage
(site/'live.html').write_text(stage)
(site/'index.html').write_text(page)
