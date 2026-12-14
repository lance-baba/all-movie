"""Scene-specific physical limits. Never apply this pavement mask to other shots."""
import math
import numpy as np
from PIL import Image

def response(a,b):
    with Image.open(a) as x,Image.open(b) as y:
        if x.size!=y.size or x.size!=(512,256):
            raise ValueError('uncalibrated pavement mask')
        delta=abs(np.array(x.convert('RGB'),dtype='f')-np.array(y.convert('RGB'),dtype='f'))
    return round(float((delta[180:235,112:400].mean(2)>6).mean()),6)

def problems(m):
    keys=('signs','same_height','poke_mm','ground_mm','crown_mm','reflection_area','blue_patch')
    if not all(type(m[k]) in (int,float) and math.isfinite(m[k]) for k in keys):
        raise ValueError('invalid street observations')
    if m['signs']!=18 or not 1<=m['same_height']<=18:
        raise ValueError('lost fascia coverage')
    fails={}
    if not -45<=m['poke_mm']<=10 or not 0<=m['ground_mm']<=2 or not 14<=m['crown_mm']<=80:
        fails['coachwork']='wheel, contact or roof'
    if m['same_height']>9:
        fails['storefront']='identical fascia heights within 25 mm'
    if not .20<=m['reflection_area']<=.85:
        fails['drainage']='road response outside calibrated range'
    if not 0<=m['blue_patch']<=.32:
        fails['coat']='blue reflection dominates silver rear quarter'
    return fails

def cast(path):
    # Rear quarter just below left tail lamp, for this locked silver car only.
    with Image.open(path) as im:
        if im.size!=(512,256):raise ValueError('uncalibrated rear panel mask')
        r,g,b=np.array(im.convert('RGB'),dtype='f')[129:143,285:306].transpose(2,0,1)
    return round(float(((b-r>50)&(b>120)).mean()),6)
