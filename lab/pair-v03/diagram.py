"""Orthographic joint diagrams for checking placement against the JSON data."""
import numpy as np
from PIL import Image, ImageDraw, ImageFont
from lib.hand_pair.v03 import pose,CATALOG
from pathlib import Path

out = Path(__file__).parent
im = Image.new('RGB',(1200,950),'#112234')
d = ImageDraw.Draw(im)
def label(x,y,t,n,color='#e2ecf6'):
    font = ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',n)
    d.text((x,y),t,font=font,fill=color)

label(28,12,'双手协同    /    P1    •    V0.3',30)
label(855,19,'左手',20,'#4bdfcd')
label(926,19,'右手',20,'#ffbb60')
label(1000,19,'关节投影示意',20)
rows = [
    [(1.02,'扶稳'),(1.45,'第一刀'),(3.1,'第三刀')],
    [(.2,'接近双柄'),(1.87,'同步下压'),(3.65,'松手')],
    [(1.18,'左手提起'),(2.5,'共同握持'),(3.86,'右手接稳')]]
for i,row in enumerate(rows):
    action = f'BP-00{i+2}'
    y = 64+i*294
    label(28,y,action+'    '+CATALOG[action][0],22)
    for j,(t,title) in enumerate(row):
        x = 22+j*390
        d.rounded_rectangle((x,y+43,x+376,y+283),12,fill='#1a3045')
        scale = [.64,.53,.53][i]
        def point(v):
            a,b,c = v
            return (x+185+scale*(a+[22,0,0][i]),y+241-scale*(b-.19*c))
        def line(a,b,color,width):
            d.line([point(a),point(b)],fill=color,width=width)
        f = pose(t,action)
        line([-176/scale,0,0],[176/scale,0,0],'#496079',2)
        if i==1:
            apple=f['props']['apple']
            for sign in (-1,1):
                u,v=point(apple['center']+[sign*np.linalg.norm(apple['sectorOffsets'][0]),0,0])
                d.ellipse((u-23,v-23,u+23,v+23),fill='#ef7058')
            if t>2.8:
                line([0,0,0],[0,92,0],'#1a3045',4)
        for name,p in f['props'].items():
            center = p['center']
            if name=='apple':
                continue
            elif name.startswith('blade') and i==1:
                line(center-20*p['basis'][:,0],center+20*p['basis'][:,0],'#cfdded',3)
            else:
                size = p.get('size')
                if size is None:
                    size = 2*p['radius']+p['axis']*(p['height']-2*p['radius'])
                a,b = point(center+size*[-.5,.5,0])
                c,e = point(center+size*[.5,-.5,0])
                color = '#aacf76' if name.startswith(('food','slice')) else '#84aaca'
                if name=='blade':color='#ff7756'
                d.rectangle((a,b,max(c,a+2),e),outline=color,fill=color,width=1)
        for side,color in [('left','#4bdfcd'),('right','#ffbb60')]:
            h=f[side]
            wrist=h['arm'].wrist
            for finger in h['joints']:
                for a,b in zip([wrist,*finger],finger):
                    line(a,b,color,3)
                    u,v=point(b)
                    d.ellipse((u-2,v-2,u+2,v+2),fill='#122233',outline=color)
        label(x+13,y+248,f'{t:.2f} s     {title}',17)
im.save(out/'overview.png',optimize=True)
