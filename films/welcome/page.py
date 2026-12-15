from pathlib import Path
from base64 import b64encode
import os
b=Path(os.environ['D'])
site=b/'site'
base=Path(__file__).resolve().parent.parent/'weightless'
for src,target,label,href in [(site/'watch.mp4','index.html','无声版','blind.html'),(b/'A.mp4','blind.html','有声版','./')]:
 data=b64encode(src.read_bytes()).decode()
 html=(base/'watch.html').read_text()
 for a,c in [('Weightless','Welcome'),('失重一刻','欢迎光临' if target=='index.html' else '无声试映'),('W E I G H T L E S S　/　00′29″','ALL MOVIE　/　00′22″'),('一片叶子落地的时间，够飞多远？','和记茶餐厅　·　营业中' if target=='index.html' else '请直接播放。'),('#091312','#111b19'),('#f4ce8c','#ffce89'),('@@SCREEN@@','<video preload="auto" playsinline webkit-playsinline controls id="media"></video>'),('@@AUDIO@@',''),('@@LINK@@',href),('@@LABEL@@',label),('flight.mp4','watch.mp4'),('<a href="../">静帧分镜</a>',''),('V10 RC1 动态试拍','三维动态分镜试映'),('纯代码三维　/　原创配乐','纯代码　/　无声' if target=='blind.html' else '纯代码　/　原创配乐与拟音'),('@@LOAD@@',f"player.src=unpack('{data}','video/mp4');")]:
  html=html.replace(a,c)
 assert '@@' not in html
 (site/target).write_text(html)
