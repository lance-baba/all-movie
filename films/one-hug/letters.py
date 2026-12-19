from PIL import Image,ImageDraw,ImageFont
import os
im=Image.new('L',(256,256))
ImageDraw.Draw(im).text((128,118),'囍',fill=255,font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc',232,index=2),anchor='mm')
with open(os.environ['D']+'/letters','ab') as f:
 f.write(im.resize((1024,256)).tobytes());f.truncate(64*256*1024)

from mesh import prepare
prepare(os.environ['D'])
