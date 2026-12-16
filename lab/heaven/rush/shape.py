from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import forms
OBJECTS=[(name,op.replace("9.43","10.32").replace("9.81","10.70"),y,d) for name,op,y,d in forms.OBJECTS]
forms.OBJECTS=OBJECTS
OBJECTS.extend([('crossing','bridge(0,0,-80,80,true)',-14,129),
                ('citadel','palace({},1,4,true)',24,81),
                ('gatehouse','palace({},.58,2,true)',8,52)])
# Use the staged skeleton for all animal inspections.
if __name__=='__main__':
    from patch import patch
    import shutil,tempfile
    out=Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as d:
        source=forms.HERE
        forms.HERE=Path(d)
        for path in [source/'build',*source.glob('*.h')]:shutil.copy(path,d)
        main,code=patch(forms.HERE,(source/'main.cpp').read_text(),(source/'creatures.h').read_text())
        code=code.replace('void beasts(float t){',Path(__file__).with_name('route.cpp.in').read_text()+'\nvoid beasts(float t){')
        (forms.HERE/'creatures.h').write_text(code)
        (forms.HERE/'main.cpp').write_text(main)
        forms.inspect(out)
