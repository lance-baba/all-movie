"""River V2. Keep geometry, use grey-brown sediment and longer foam trails."""
from pathlib import Path
from types import ModuleType
from cameras import rivers
import os,sys,subprocess
dest=Path(sys.argv[1]).resolve()
os.chdir('../gongga');sys.path.insert(0,str(Path.cwd()))
sys.argv=[sys.argv[0],str(dest),'960']
r=ModuleType('flood')
code=Path('render.py').read_text().replace("Path('world.frag').read_text()","shader")
shader=Path('world.frag').read_text()
i=shader.index('   vec3 surface=')
j=shader.index('  }else if(id==9)',i)
r.shader=shader[:i]+'''   vec2 stream=P.xz*vec2(1.16,.231)-vec2(.0,.52)*clock;
   float eddy=n(stream*.4)*.15;
   float trail=n(stream+vec2(eddy,0.))*.75+n(stream*3.3+vec2(eddy*3.,0.))*.25;
   float curl=smoothstep(.46,.77,trail+.043*b);
   vec3 sediment=mix(vec3(.075,.075,.071),vec3(.165,.152,.131),curl);
   vec3 surface=mix(sediment,air*(.36+b*.46),.17+.59*fres);
   foam=smoothstep(1.65,2.30,data.w+f*.33+b*.25+m*.19+.79*trail+.058*abs(P.x));
   float froth=clamp(foam+.16*curl*curl,0.,1.);
   return mix(surface,vec3(.69,.726,.729)*(.39+.69*m),froth)+.09*pow(b,5.);
'''+shader[j:]
exec(compile(code,'flood-engine','exec'),r.__dict__)
for k,v in rivers.items():r.shots[k-1].update(v)
for i in (16,17,21):
 a,b=[round(r.shots[n]['start']*24)for n in (i,i+1)]
 proc=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','960x480','-r','24','-i','-','-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13','-pix_fmt','yuv420p','-vf','scale=out_color_matrix=bt709','-colorspace','bt709',str(dest/f'river{i}.mp4')],stdin=subprocess.PIPE)
 for j in range(a,b):
  pixels=r.frame(i,(j+.5)/24)
  proc.stdin.write(pixels)
  if j in [a+15,(a+b)//2,b-16]:
   r.Image.frombytes('RGB',r.size,pixels).save(dest/f'riv{j}.jpg',quality=93)
 proc.stdin.close();assert proc.wait()==0
