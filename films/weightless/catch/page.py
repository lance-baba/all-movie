"""Build a mobile player plus a 12 Hz image-sequence alternative for embedded browsers."""
from pathlib import Path
import subprocess as sp,base64,sys
from PIL import Image
from io import BytesIO
root=Path(sys.argv[1])
site=root/'site'
film=Path(__file__).resolve().parents[1]
def b64(b):return base64.b64encode(b).decode()
template=(film/'watch.html').read_text()
for a,b in [('失重一刻','不许松手'),('Weightless','Hold On'),('W E I G H T L E S S','H O L D　 O N'),('00′29″','00′27″'),('一片叶子落地的时间，够飞多远？','第一次带女儿飞，我答应了她一件事。'),('V10 RC1 动态试拍','《失重一刻》叙事试拍'),('原创配乐','合成对白与原创配乐'),('../">静帧分镜','../soar/">对照旧版'),('54svh','43svh'),('#091312','#0b121d'),('Uint8Array.from(atob(data),c=>c.charCodeAt(0))','decode(data)'),('function unpack','function decode(data){const a=atob(data),b=new Uint8Array(a.length);for(let i=0;i<a.length;i++)b[i]=a.charCodeAt(i);return b}\nfunction unpack')]:
 template=template.replace(a,b)
def page(file,screen,extra,link,label,script,rate):
 body=template.replace('@@SCREEN@@',screen).replace('@@AUDIO@@',extra).replace('@@LINK@@',link).replace('@@LABEL@@',label).replace('@@LOAD@@',script).replace('12 帧每秒',rate)
 assert '@@' not in body
 (site/file).write_text(body)
page('index.html','<video id="media" controls playsinline webkit-playsinline preload="metadata" poster="cover.jpg"></video>','','frames.html','省流逐帧版',"player.src=unpack('"+b64((site/'flight.mp4').read_bytes())+"','video/mp4');",'24 帧每秒')
stream=sp.check_output(['ffmpeg','-v','error','-i',site/'flight.mp4','-vf','fps=12,scale=270:480:flags=lanczos','-f','rawvideo','-pix_fmt','rgb24','-'])
n=270*480*3
assert len(stream)==324*n
sheets=[]
for a in range(27):
 im=Image.new('RGB',(810,1920))
 for i in range(12):
  k=a*12+i
  im.paste(Image.frombytes('RGB',(270,480),stream[k*n:(k+1)*n]),(i%3*270,i//3*480))
 out=BytesIO();im.save(out,format='WEBP',quality=76,method=4)
 sheets.append(b64(out.getvalue()))
script="""const ctx=document.querySelector('canvas').getContext('2d'),cache=new Map(),files=FILES;
function get(i){if(!cache.has(i)){let img=new Image;img.src="data:image/webp;base64,"+files[i];cache.set(i,img)}return cache.get(i)}
let last=-1;
function frame(){
 const n=Math.min(323,Math.floor(player.currentTime*12)),i=Math.floor(n/12),f=n%12,img=get(i);
 if(i<26)get(i+1);
 for(let k of cache.keys())if(Math.abs(k-i)>1)cache.delete(k);
 if(last!==n&&img.naturalWidth){ctx.drawImage(img,f%3*270,Math.floor(f/3)*480,270,480,0,0,270,480);last=n}
 requestAnimationFrame(frame)
}
frame();""".replace('FILES',str(sheets))+"player.src=unpack('"+b64((root/'sound.m4a').read_bytes())+"','audio/mp4');"
page('frames.html','<canvas width="270" height="480"></canvas>','<audio controls id="media"></audio>','./','标准播放器',script,'12 帧每秒')
