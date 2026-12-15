"""Master the locked 20-second edit. No interpolation or reuse of preview pixels."""
import json, os, subprocess as sp, time
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageEnhance

d = Path(os.environ['D'])
cfg = json.load(open('profile.json'))
start, fps, w = (cfg[key] for key in ('source_in','fps','width'))
h = w * 16 // 9
lines = json.load(open('lines.json'))
font = ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',64,index=2)
assert all(font.getlength(text) < w*.81 for _,_,_,text in lines)
def read_frame(i,wait=False):
    rgb = d/'frames'/f'{i:03}.ppm'
    depth = rgb.with_suffix('.pgm')
    if wait:
        deadline = time.monotonic()+150
        while not depth.exists() or depth.stat().st_size < w*h+len(f'P5\n{w} {h}\n255\n'):
            if time.monotonic()>deadline:
                raise TimeoutError(depth)
            time.sleep(.18)
    with Image.open(rgb) as f, Image.open(depth) as z:
        assert f.size == z.size == (w,h)
        # Smooth ray noise, with a separate far-field blur confined by depth.
        im = f.filter(ImageFilter.GaussianBlur(1.1))
        small = (w//4,h//4)
        mask = z.resize(small, Image.Resampling.BOX).filter(ImageFilter.MinFilter(5))
        mask = mask.filter(ImageFilter.GaussianBlur(2)).resize(im.size, Image.Resampling.BILINEAR)
        far = im.resize(small,Image.Resampling.BOX).filter(ImageFilter.GaussianBlur(2.8))
        im = Image.composite(far.resize(im.size,Image.Resampling.BILINEAR),im,mask)
        return ImageEnhance.Color(im).enhance(.77)

def render(i,wait=False):
    im = read_frame(i,wait)
    if i == start+32:
        im.save('cover.jpg',quality=95,subsampling=0)
    t = (i-start)/fps
    for a,b,speaker,text in lines:
        if a<=t<b:
            draw = ImageDraw.Draw(im)
            draw.text((w//2,1492),text,font=font,anchor='mm',stroke_width=5,
                      stroke_fill='#1c120f',fill='#fff6da' if speaker=='son' else '#ffffff')
    return im

def output(path,width,crf):
    return ['-map','0:v:0','-map','1:a:0','-vf',f'scale={width}:-2:flags=lanczos:out_color_matrix=bt709,format=yuv420p',
            '-c:v','libx264','-preset','fast','-crf',str(crf),'-threads','3','-g',str(2*fps),
            '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',
            '-metadata','title=妈，真拿不下了','-movflags','+faststart','-c:a','copy',path]

if __name__ == '__main__':
    # Copy just the approved AAC packets. The retained draft never supplies video.
    command = ['ffmpeg','-hide_banner','-loglevel','error','-y','-filter_threads','1',
               '-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{h}','-r',str(fps),'-i','-','-i','draft.mp4']
    command += output('film.mp4',w,16)+output('phone.mp4',540,20)
    with sp.Popen(command,stdin=sp.PIPE) as enc:
        for i in range(start,start+cfg['frames']):
            enc.stdin.write(render(i,os.getenv('WAIT_FRAMES')=='1').tobytes())
            if (i-start)%24==23:
                print((i-start+1)//fps,'seconds encoded',flush=True)
        enc.stdin.close()
        if enc.wait():raise RuntimeError('encode failed')
