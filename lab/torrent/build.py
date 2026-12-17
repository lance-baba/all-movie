"""Build the water study by reusing Wake's isolated build and unmodified world."""
import sys, tempfile, shutil, hashlib, importlib.util
from pathlib import Path
here=Path(__file__).resolve().parent
wake=here.parent/'wake'
spec=importlib.util.spec_from_file_location('wake_base',wake/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
def build(dest):
    if hashlib.sha256((here/'FastNoiseLite.h').read_bytes()).hexdigest()!='47a29750dfe13d15651febd235f3c26b1cc57af7c6e26583b838fd7ab5215dc2':raise ValueError('FastNoiseLite drift')
    with tempfile.TemporaryDirectory() as tmp:
        w=Path(tmp)
        previous=base.here
        def read(name):return (here/name).read_text()
        shutil.copy(wake/'contact.in',w)
        gust=(wake/'gust.in').read_text()
        (w/'gust.in').write_text(read('FastNoiseLite.h')+'\n'+gust+read('field.h'))
        (w/'skin.in').write_text(read('material.h')+(wake/'skin.in').read_text())
        world=(wake/'world.in').read_text().replace('void tides(float t){','void oldTides(float t){')
        world=world.replace('void animate(float t,bool warm){',read('liquid.h')+'\nvoid animate(float t,bool warm){')
        world=world.replace('int main(int argc,char**argv){',read('gorge.h')+'\nint main(int argc,char**argv){\n if(getenv("GORGE"))return gorge(argc,argv);')
        world=world.replace('leviathan();terraces();','aqua::baseline=getenv("ORIGINAL");leviathan();terraces();')
        (w/'world.in').write_text(world)
        old=base.h;h=w/"heaven";h.mkdir()
        for p in old.iterdir():
            if p.is_file() and p.name not in ("air.h","build"):(h/p.name).symlink_to(p)
        (h/"build").write_text((old/"build").read_text().replace("g++ -DJADE","g++ -DJADE -fwrapv"))
        air=(old/"air.h").read_text().replace("float cloud(V p){","float cloud(V p){if(aqua::valley)return 0;").replace("float sunlit=1;","if(aqua::valley){ airD=.009f;water=aqua::spray(p);b=water; } float sunlit=1;")
        (h/'air.h').write_text(air)
        for hook in ('void oldTides(', 'void tides(', 'aqua::baseline=getenv', 'return gorge('):
            if world.count(hook)!=1: raise ValueError(f'Wake integration drift: {hook}')
        if air.count('aqua::spray')!=1:raise ValueError('air integration drift')
        try:
            base.here,base.h=w,h
            base.build(dest)
        finally:
            base.here,base.h=previous,old
if __name__=='__main__':build(sys.argv[1])
