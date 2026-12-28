"""Create a repeatable UTF-8 download from the five media / editorial files and credits."""
from pathlib import Path
import io,sys,zipfile
root=Path(__file__).resolve().parent.parent
items={'sofa-zh-720p.mp4':'film.mp4','cover.jpg':'watch/cover.jpg','发布文案.txt':'watch/post.txt','zh.srt':'zh.srt','剧本和发布说明.md':'PUBLISH.md','CREDITS.md':'CREDITS.md'}
def build():
    out=io.BytesIO()
    with zipfile.ZipFile(out,'w') as z:
        for dest,name in items.items():
            p=zipfile.ZipInfo(dest,(2026,12,27,12,0,0))
            p.external_attr=0o100644<<16
            p.compress_type=zipfile.ZIP_STORED
            z.writestr(p,(root/name).read_bytes())
    return out.getvalue()
if __name__=='__main__':sys.stdout.buffer.write(build())
