"""Export upright WebP from the two reviewed submit packages. Verify each pixel."""
import sys,hashlib,shutil,json
from pathlib import Path
from PIL import Image
here=Path(__file__).resolve().parent
old,new,dest=[Path(x).resolve() for x in sys.argv[1:]]
dest.mkdir()
for package,lab,tag in [(old,'weightless','-old'),(new,'wildflight','')]:
    review=here.parents[2]/'lab'/lab/'review'
    proof=json.loads((review/'proof.json').read_text())
    for name in ('alps','dunes','reef'):
        src=package/(name+'.webp')
        assert hashlib.sha256(src.read_bytes()).hexdigest()==proof['review/'+name+'-hero.webp']
        picture=Image.open(src).transpose(Image.Transpose.ROTATE_270)
        file=dest/(name+tag+'.webp')
        picture.save(file,lossless=True,method=4)
        assert picture.tobytes()==Image.open(file).tobytes()
shutil.copy(here/'compare.html',dest/'index.html')
