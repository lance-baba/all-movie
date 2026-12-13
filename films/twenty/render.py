"""Render with EGL/Mesa via Python. All maps and titles use top-left UV."""
from pathlib import Path
import moderngl as gl, numpy as np, json,sys,subprocess
from PIL import Image,ImageDraw,ImageFont,ImageFilter
from functools import lru_cache
from time import monotonic
W,H=1024,480
size=(W,H)
cut=json.load(open('cut.json'))
shots=cut['shots']
ctx=gl.create_standalone_context(backend='egl')
def program(k):
 def src(ext):return '#version 330\n'+Path(k+'.'+ext).read_text()
 return ctx.program(vertex_shader=src('vert'),fragment_shader=src('frag'))
terr,lens=map(program,['land','lens'])
quad=ctx.simple_vertex_array(lens,ctx.buffer(np.array([[0,0],[1,0],[0,1],[1,1]],'f')),'grid')
a=np.linspace(0,1,340,dtype='f')
g=np.stack(np.meshgrid(a,a),-1)
idx=np.arange(len(a)**2,dtype='i').reshape(len(a),-1)[:-1,:-1,None]+np.array([0,1,len(a),1,len(a)+1,len(a)],'i')
mesh=ctx.simple_vertex_array(terr,ctx.buffer(g), 'grid',index_buffer=ctx.buffer(np.ascontiguousarray(idx)))
dem=ctx.texture((512,512),1,np.fromfile('assets/gongga.bin','<u2').astype('f'),dtype='f4')
dem.repeat_x=dem.repeat_y=False
fb=ctx.simple_framebuffer(size,components=4)
base=ctx.texture(size,4)
world=ctx.framebuffer([base],ctx.depth_renderbuffer(size))
vapor=ctx.texture((512,512),1,Image.open('assets/vapor.png').tobytes())
for i,k in enumerate(['plate','vapor','words']):lens[k]=i
@lru_cache(32)
def plate(k):
 img=Image.open('assets/%d.webp'%k).convert('RGB')
 tex=ctx.texture(img.size,3,img.tobytes())
 tex.repeat_x=tex.repeat_y=False
 return tex
@lru_cache(32)
def title(ss,alpha,style):
 im=Image.new('RGBA',size)
 d=ImageDraw.Draw(im)
 def put(x,y,text,s=25,tone=(251,248,239),serif=False,anchor='mm',tracking=0):
  font=ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto%sCJK-%s.ttc'%('Serif'if serif else 'Sans','Bold'if serif else 'Regular'),s,index=2)
  if tracking:
   l=sum(font.getlength(c)+tracking for c in text)-tracking
   if anchor=='mm':x-=l/2
   for c in text:
    d.text((round(x),y),c,font=font,fill=(*tone,255),anchor='lm')
    x+=font.getlength(c)+tracking
  else:d.text((x,y),text,font=font,fill=(*tone,255),anchor=anchor)
 dim=(204,206,208);warm=(239,197,141)
 if style=='title':
  put(80,177,'小贡嘎    /    2024',16,warm,False,'lm',3)
  put(74,237,ss,57,serif=True,anchor='lm',tracking=10)
  put(80,300,'SEE YOU IN TWENTY DAYS',13,dim,False,'lm',4)
  put(850,437,'情景重构  ·  非现场影像',16,dim)
 elif style=='place':
  put(52,56,ss,19,anchor='lm',tracking=1)
  d.line((53,80,87,80),(*warm,255),2)
 elif style=='end':
  put(512,137,ss,29,serif=True,tracking=4)
  put(512,207,'原片记述的搜寻未能找到松客，失踪原因尚不明确。',21)
  put(512,272,'取材于神秘园《松客小贡嘎失踪事件》',17,dim)
  put(512,304,'AI 场景重构   /   三维地形示意   /   非现场影像',16,dim)
  put(512,380,'ALL MOVIE     ·     2026',13,warm,tracking=3)
 elif style=='quote':put(740,250,ss,31,serif=True)
 else:put(W/2,421,ss,28)
 mask=im.getchannel('A')
 shadow=Image.new('RGBA',size,'black')
 shadow.putalpha(mask.filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(4)).point(lambda a:int(.8*a)))
 im=Image.alpha_composite(shadow,im)
 if alpha<8:im.putalpha(im.getchannel('A').point(lambda a:int(a*alpha/8)))
 return im
@lru_cache(8)
def tags(seq):
 im=Image.new('RGBA',size)
 for line in seq:im=Image.alpha_composite(im,title(*line))
 return ctx.texture(size,4,im.tobytes())
def frame(t):
 i=max(j for j,s in enumerate(shots) if s[0]<=t)
 a,k,z,Z,x,y,X,Y,fog,wet,fi,fo=shots[i]
 b=shots[i+1][0] if i<len(shots)-1 else 180.
 u=(t-a)/(b-a)
 labels=[]
 for beg,end,text,*style in cut['lines']:
  if beg<t<end:
   amp=min(1,min(t-beg,end-t)/(.64 if style and style[0]!='place' else .18))
   labels.append((text,round(amp*8),style[0]if style else 'text'))
 if 0<k<10:
  world.use();world.clear(.26,.33,.4);ctx.enable(gl.DEPTH_TEST)
  terr['id']=k;terr['u']=u;dem.use(0);mesh.render();ctx.disable(gl.DEPTH_TEST)
  base.use(0)
 else:plate(k or 10).use(0)
 fb.use()
 lens['startCam']=(z,x,y);lens['endCam']=(Z,X,Y)
 lens['effects']=(fog,wet,float(any(l[2]=='text'for l in labels)),0)
 lens['t']=t;lens['u']=u;lens['id']=k
 lens['fade']=min(1,(t-a)/fi if fi else 1,(b-t)/fo if fo else 1)
 vapor.use(1);tags(tuple(labels)).use(2);quad.render(gl.TRIANGLE_STRIP)
 return fb.read(components=3,alignment=1)
if __name__=='__main__':
 folder=Path(sys.argv[1]);folder.mkdir(exist_ok=True)
 if len(sys.argv)<3:
  for i,(a,*_) in enumerate(shots):
   end=shots[i+1][0]if i+1<len(shots)else 180
   Image.frombytes('RGB',size,frame((a+end)/2)).save(folder/('%02d.jpg'%i),quality=93)
 else:
  fps=24;start=monotonic()
  a,b=map(float,sys.argv[2:4])
  p=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1024x480','-r',str(fps),'-i','-','-c:v','libx264','-preset','veryfast','-crf','19','-maxrate','2250k','-bufsize','3700k','-threads','3','-pix_fmt','yuv420p','-g','48','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-vf','scale=out_color_matrix=bt709',str(folder/('part'+sys.argv[2]+'.mp4'))],stdin=subprocess.PIPE)
  for f in range(round(a*fps),round(b*fps)):
   p.stdin.write(frame(f/fps))
   if f%120==0:print(f/fps,round(monotonic()-start,2),flush=True)
  p.stdin.close();assert p.wait()==0
