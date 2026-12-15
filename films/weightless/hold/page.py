import os,base64
from pathlib import Path
b=Path(os.environ['D'])
site=b/'site'
for src,target,label,href in [('story.mp4','index.html','看无声版','blind.html'),('A.mp4','blind.html','看对白版','./')]:
 data=base64.b64encode((b/src if target=='blind.html' else site/src).read_bytes()).decode()
 html=(Path(__file__).resolve().parent.parent/'watch.html').read_text()
 for a,c in [('Weightless','Hold On'),('失重一刻','不许松手' if target=='index.html' else '无声试映'),('W E I G H T L E S S　/　00′29″','STORYBOARD　/　01′00″'),('一片叶子落地的时间，够飞多远？','「爸爸！快放我下来！」' if target=='index.html' else '看完再试着讲给别人听。'),('@@SCREEN@@','<video preload="auto" playsinline controls id="media"></video>'),('@@AUDIO@@',''),('@@LINK@@',href),('@@LABEL@@',label),('flight.mp4','story.mp4'),('../">静帧分镜','../catch/">旧版对照'),('V10 RC1 动态试拍','叙事试剪'),('纯代码三维　/　原创配乐','代码分镜　/　无声' if target=='blind.html' else '代码分镜　/　合成对白'),('@@LOAD@@',f"player.src=unpack('{data}','video/mp4');")]:
  html=html.replace(a,c)
 assert '@@' not in html
 (site/target).write_text(html)
