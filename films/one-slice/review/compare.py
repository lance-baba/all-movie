"""Display the same animation instants from the previous and current renders."""
from pathlib import Path
from subprocess import check_output
import sys
from PIL import Image, ImageDraw, ImageFont

def frame(src, i):
    data = check_output(['ffmpeg', '-nostdin', '-v', 'error', '-threads', '2',
                         '-filter_threads', '1', '-ss', f'{i/24-.000001:.6f}', '-i', str(src),
                         '-frames:v', '1', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'])
    return Image.frombytes('RGB', (640,360), data)

def font(size):
    return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc', size, index=2)

def compare(before, after, output):
    result = Image.new('RGB',(1290,1170),'#111d20')
    ink = ImageDraw.Draw(result)
    for j, (file, title) in enumerate([(before,'上版'),(after,'薄片取放修订版')]):
        x = 650*j
        ink.text((x+22,33),title,font=font(32),fill=['#e4e7e6','#ffcc73'][j],anchor='lm')
        for k,i in enumerate([938,960,991]):
            img = frame(file,i)
            result.paste(img,(x,70+k*370))
    result.save(output,quality=95,subsampling=0)

if __name__ == '__main__':
    compare(Path(sys.argv[1]), Path('film.mp4'), 'review/compare.jpg')
