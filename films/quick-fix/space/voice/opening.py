"""Shared opening. Keep story, subtitle and foley times relative to the first story frame."""
from PIL import Image, ImageDraw, ImageFilter, ImageFont
from functools import lru_cache

def timing(cfg):
    count = round(cfg['opening']['seconds'] * cfg['fps'])
    assert count > 0 and cfg['title'].strip()
    return count, count / cfg['fps']

@lru_cache(None)
def lettering(title, size):
    w,h = size
    for n in range(int(.216*w), 24, -2):
        f = ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc',n,index=2)
        if f.getlength(title) <= .86*w:
            break
    else:
        raise ValueError('请缩短本期片名')
    mask=Image.new('L',size)
    ImageDraw.Draw(mask).text((w//2,int(h*.515)),title,font=f,anchor='mm',fill=255)
    return mask,mask.filter(ImageFilter.GaussianBlur(10))

def opening(cfg,plate,size,u):
    w,h=size
    bg=plate(cfg['opening']['plate'])
    bh=bg.height/(1.07+.046*u)
    bw=bh*w/h
    x=(bg.width-bw)*.92
    bg=bg.resize(size,Image.Resampling.BICUBIC,box=(x,0,x+bw,bh))
    bg=Image.blend(bg,Image.new('RGB',size,(12,7,4)),.29)
    mask,shadow=lettering(cfg['title'],size)
    bg.paste((9,4,1),(0,5,w,h+5),shadow)
    bg.paste((255,235,187),(0,0,w,h),mask)
    return bg
