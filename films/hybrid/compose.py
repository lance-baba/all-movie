"""Conform selected takes, render stills with the original camera shader and composite diagrams."""
from plan import cuts
from PIL import Image
from pathlib import Path
import moderngl as gl,numpy as np,sys,subprocess
dest=Path(sys.argv[1]).resolve();bank=Path(sys.argv[2]).resolve()
ctx=gl.create_standalone_context(backend='egl')
size=(960,480);fb=ctx.simple_framebuffer(size,components=3);fb.use()
buf=ctx.buffer(np.array([[0,0],[1,0],[0,1],[1,1]],'f'))
vs='#version 330\n'+Path('../twenty/lens.vert').read_text()
def program(frag):
 shader=ctx.program(vertex_shader=vs,fragment_shader='#version 330\n'+frag)
 return shader,ctx.simple_vertex_array(shader,buf,'grid')
p,quad=program(Path('../twenty/lens.frag').read_text().replace('vec2(1.,.9375)','vec2(1.,1.)'))
p['plate']=0;p['vapor']=1;p['words']=2
def texture(path):
 im=Image.open(path).convert('RGB')
 tex=ctx.texture(im.size,3,im.tobytes());tex.repeat_x=tex.repeat_y=False
 return tex
n=texture('../twenty/assets/vapor.png');n.repeat_x=n.repeat_y=True;n.use(1)
words=ctx.texture((1,1),4,bytes(4));words.use(2)
mapfx,graphic=program(Path('route.frag').read_text())
surface=ctx.texture(size,3)
def compose(i,c):
 mode=c['src'][0];k=int(c['src'][1:])
 total=c['frames'];t=c['t']
 output=dest/f'take{i:02d}.mp4'
 enc=['ffmpeg','-loglevel','error','-y']
 fmt=['-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13','-pix_fmt','yuv420p','-colorspace','bt709',str(output)]
 if mode in 'GW':
  path=bank/f'take{k-1:02d}.mp4' if mode=='G' else dest/f'W{k}.mp4'
  if mode=='G' and k in (17,18,22):path=dest/f'river{k-1}.mp4'
  subprocess.run(enc+['-ss',str(c['offset']/24),'-i',str(path),'-frames:v',str(total),'-an']+fmt,check=True)
  return
 enc=subprocess.Popen(enc+['-f','rawvideo','-pix_fmt','rgb24','-s','960x480','-r','24','-i','-','-vf','scale=out_color_matrix=bt709']+fmt,stdin=subprocess.PIPE)
 if mode=='M':
  raw=subprocess.Popen(['ffmpeg','-v','error','-threads','2','-i',str(dest/(c['src']+'.mp4')),'-pix_fmt','rgb24','-f','rawvideo','-'],stdout=subprocess.PIPE)
  surface.use(0);mapfx['part']=k
 else:
  plate=texture(('assets/' if k>=80 else '../twenty/assets/')+str(k)+'.webp');plate.use(0)
  a,b,x,y=c['camera']
  p['id']=k;p['effects']=(*c['fx'],0.,0.)
  p['startCam']=(a,x,y);p['endCam']=(b,x,y)
 for j in range(total):
  u=(j+.5)/total
  if mode=='M':
   surface.write(raw.stdout.read(960*480*3));mapfx['r']=u
   graphic.render(gl.TRIANGLE_STRIP)
  else:
   p['t']=t+u*total/24;p['u']=u
   p['fade']=min(1.,(total-j)/13 if t in [6.25,117.75] else 1.,(j+1)/10 if t in [68,85.5,160] else 1.)
   quad.render(gl.TRIANGLE_STRIP)
  enc.stdin.write(fb.read(components=3,alignment=1))
 enc.stdin.close();assert enc.wait()==0
 if mode=='M':assert raw.wait()==0
 else:plate.release()
for i,c in enumerate(cuts):
 if len(sys.argv)==3 or c['src'] in sys.argv[3:] or c['src'][0] in sys.argv[3:]:
  compose(i,c)
  print(i,c['src'],flush=True)
